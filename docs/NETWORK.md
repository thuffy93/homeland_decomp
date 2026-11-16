# Network layer notes

What the decompilation has established so far about Homeland's networking.
Each claim cites the source that shows it; anything not yet decompiled is
marked as such. Names in *italics* are placeholders (no RTTI).

## Modules

| Module | Role |
|---|---|
| `client.rel` | Joins a world hosted elsewhere. |
| `server.rel` | Hosts a world on this console (the GameCube is the server). |
| `alone.rel` | Offline play. Links much of the client code with the network parts stubbed. |

## Layers (bottom to top)

1. **Middleware library ("mt"/"mps").** In client it is one unsplit 42 KB
   block (`client/mtStreamOutputBuffer.cpp`, 0xA1D68-0xAC32C), with no static
   initializers to split on. Its RTTI names the classes:
   `mtDynamicMemoryManager`, `mtStaticMemoryManager`, `mtStreamInputBuffer`,
   `mtStreamOutputBuffer`, `mtNetStreamInputBuffer`,
   `mtNetStreamOutputBuffer`, `mtCipherModule`, `mtBlowfishCipherModule`,
   `mpsCipherManager`, `mpsCommunicationModule`, `mpsSendBuffer`,
   `mpsReceiveBuffer` and `mpsPingManager`, plus a DHCP client and MSL
   `basic_string`. The game-side wrapper is `mpsClientCipherManager`
   (`client/mpsClientCipherManager.cpp`). *Neither is decompiled yet; the
   facts below come from reading the assembly.*
2. **Messages (`NetMessage`, placeholder name).** A byte buffer with a
   cursor. Values are big-endian (client writes native order; main.dol's
   `mpsStream` writes byte by byte, high byte first). Strings are
   NUL-terminated. The session API takes 1-based session handles:
   `mpsBeginSend(session)` returns the outgoing message, and
   `mpsEndSend(session)` queues it.
3. **`SocketBase`** (`src/shared/SocketBase.inc`, all three modules). Base of
   the sockets. It formats IPv4 addresses as dotted strings before calling the
   transport's `Connect`. It shows the error dialog (`NetErrorFrame`) after an
   optional delay (`gSocketErrorDelay` = 60 frames; `gSocketRetryWait` = 30
   frames is used by the subclasses), and manages the "please wait" frame. When
   the error dialog is dismissed, the socket's `OnError(0x3EE)` runs.
4. **Client socket `CSocketPS`** and **server sockets `SSocketMS*`.** *Not
   decompiled yet*; `CSocketPS.cpp` is about 32 KB and is expected to hold the
   per-message handlers.
5. **Outgoing message API, *`NetMsg`*** (`src/shared/NetMsg.inc`, alone and
   client):

   ```c
   if (NetMsgBegin(id)) {          // fails if not connected or closing
       NetMsgWriteU32(x); ...      // S8 U8 S16 U16 S32 U32 Float Vec2 Data U16Array
       NetMsgEnd();                // sends
   }
   ```

   `NetMsgBegin` writes the 16-bit message ID as the first field. Raw data
   lengths are 16-bit (`NetMsgWriteData` truncates the size to `u16`).
6. **Large messages, `ManualMsgSender`** (`src/alone/ManualMsgSender.cpp`,
   draft; `src/shared/CManualMsgSender.inc`; `src/{alone,server}/SManualMsgSender.cpp`).
   A message is built in a 4 KiB buffer and then sent:
   - if `size + 4 <= 0x1EC`: one message with the real ID, holding `u32 size` then the data;
   - otherwise: a **head** message containing `u16 realId`, then **chunk**
     messages each holding `u32 len` and up to 0x1E8 bytes, then an empty
     **tail** message.

   | Sender | head | chunk | tail |
   |---|---|---|---|
   | `CManualMsgSender` (client) | 0x100 | 0x101 | 0x102 |
   | `SManualMsgSender` (server) | 0x16B | 0x16C | 0x16D |

   The client's global instance is `gManualMsgSender` (in `NetMsg.cpp`).
7. **Reading large messages, `ManualMsgRecver`** (`src/shared/CManualMsgRecver.inc`,
   `src/{alone,server}/SManualMsgRecver.cpp`): `ReadU16(&out)`,
   `ReadU32(&out)` and `ReadData(out, size)` read fields of the current
   incoming message, from the client's message buffer or the server's stream
   object.

## Encryption

- The cipher is **Blowfish with modified constants**. The P-array and
  S-boxes are stored XOR 0xB2 and decoded on first use. The decoded tables
  are the standard Blowfish constants with **every byte incremented by 1**
  (P[0] = 0x25406B89 instead of 0x243F6A88). A stock Blowfish
  implementation will not interoperate.
- `mpsClientCipherManager` holds an `mpsCipherManager` (+0x4) and three
  `mtBlowfishCipherModule`s (+0x34, +0x48, +0x5C).
- **Handshake key.** `CNetStartupTask` passes `mpsClientCipherManager`'s init
  a config whose key is the main.dol string **"abcdefgh"** (0x800E2E10, 8
  bytes; a second copy at 0x800E2E1C is also passed). It is set on module
  +0x34.
- **Key exchange (receive side, `mpsCipherManager` vtable slot 3).** The
  packet is decrypted with the handshake cipher, then parsed as: `u16
  checksum`; `u16 n1` and `n1` bytes, which must equal a value this side
  produced (an echo); `u16 n2` and `n2` bytes, the **session key**, passed to
  `SetKey` on the session cipher; then a `u32` sequence seed. The checksum is
  the XOR of the payload's 32-bit words, folded to 16 bits and byte-swapped.
  The RNG is seeded from `OSGetTime`.
- **Message-ID registry.** The init config also carries a table of 486
  message IDs (client .rodata 0x4A7A0): 0x100-0x102, 0x104, 0x106-0x16E,
  0x171-0x179 and 0x17B-0x2EA. It becomes a bitmap over [min, max]. The
  table includes both senders' large-message IDs, so it lists the valid
  game message IDs; whether the bitmap selects encryption or validity is
  still open.

## Connecting

- `CModeGameInit` (client) starts the network startup task, then shows either
  the world list (`CModeStateSelectWorld`) or a server-IP entry screen
  (`CModeStateInputServerIP`). Which one depends on a main.dol flag
  (`lbl_804D6DCC`, wrapped as `IsDirectIPMode()` in
  `src/client/CModeGameInit.cpp`). Joining a world then goes through
  `CModeStateWorldIn`.
- `CModeStateInit` waits for the connect sequence (*`NetConnectTask`*) to
  report success or failure.

## Open questions

- The send side of the key exchange (what the client sends first) and the
  packet framing below the message layer (`mpsSendBuffer`,
  `mpsReceiveBuffer`, `mtNetStream*`).
- The message ID table and handlers (`CSocketPS.cpp`, `SSocketMS*.cpp`).
- How the world list was obtained before the official service shut down.
