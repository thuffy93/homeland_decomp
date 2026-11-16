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
- **Cipher mode.** ECB. The plaintext is zero-padded to a multiple of 8
  bytes, and each 32-bit half of a block is byte-swapped before and after the
  block cipher (the little-endian convention common in PC Blowfish code). The
  key schedule looks standard; byte order inside it is not yet verified.
- **Key storage.** `mtCipherModule` keeps its key XOR 0x17 in memory.
  `SetKey` (vtable 0x10) stores it that way and `GetKey` (0x14) returns the
  plain bytes.
- **Modules** (from `mpsCipherManager`'s init):

  | Field | `mpsClientCipherManager` member | Key |
  |---|---|---|
  | +0x4 handshake | +0x34 | "abcdefgh" |
  | +0x8 client key | +0x5C | 16 bytes chosen by the client (RNG seeded from `OSGetTime`) |
  | +0xC session key | +0x48 | 16 bytes received from the server |

## Packets

All multi-byte fields are big-endian. Every packet starts with a 16-bit
**checksum**: XOR all 32-bit big-endian words of the bytes after the
checksum (a trailing partial word is XORed bytewise into the top bytes),
fold to 16 bits (`hi ^ lo`), then byte-swap.

- **Client hello** (`mpsCipherManager` vtable 0xC, `fn_3_A6894`), encrypted
  with the handshake key:
  `u16 checksum | u16 n | n bytes client key | u32 sequence` (the sequence
  starts at 1).
- **Server reply** (handled by vtable 0x14, `fn_3_A5DC4`), decrypted with the
  handshake key:
  `u16 checksum | u16 n1 | n1 bytes (must equal the client key) | u16 n2 |
  n2 bytes session key | u32 sequence`. The session key is set on the
  session-key module.
- **Data packet out** (vtable 0x1C, `fn_3_A588C`), encrypted with the
  **client key**:
  `u16 checksum | u32 sequence | u16 length | length bytes payload`. The
  sequence increments per packet; past 0x80000000 a wrap flag is set.
- **Data packet in** (vtable 0x20, `fn_3_A55DC`), decrypted with the
  **session key**, same layout. Packets whose sequence is not greater than
  the last accepted one are dropped (replay protection), as are bad
  checksums and lengths.

The payload is a message as written by `NetMsg` (see above): `u16 id`, then
the fields.

- **Message-ID registry.** The init config also carries a table of 486
  message IDs (client .rodata 0x4A7A0): 0x100-0x102, 0x104, 0x106-0x16E,
  0x171-0x179 and 0x17B-0x2EA. It becomes a bitmap over [min, max]. The
  table includes both senders' large-message IDs, so it lists the valid
  game message IDs; whether the bitmap selects encryption or validity is
  still open.

## Endpoints

| What | Address | Used by |
|---|---|---|
| Master server (Chunsoft lobby) | `njzbnpup.chunsoft.co.jp`, port **12417** (main.dol 0x800E2D10 / 0x804D9530) | client `unk_089E14.cpp`; server `SModeStateConnectTest.cpp`, `unk_0E1864.cpp` |
| World host (a player's GameCube running `server.rel`) | its IP address, port **9003** (main.dol 0x804D9532) | client `CModeStateLoginServer`, `CModeStateWorldIn`; server `SNetStartupTask` |

The socket class names fit this: `CSocketMS`/`SSocketMS` (Master Server)
and `CSocketPS` (presumably Play Server, the world host). The TCP/IP stack
is ACCESS's AVE-TCP from Nintendo's GameCube Network SDK ("avetcp.a
Ver.1.27"), linked into main.dol, with PPP (modem) support alongside
Ethernet. Its functions are not named yet, so the transport (TCP or UDP)
is still unconfirmed.

## Master-server messages (client side)

From `client/CSocketMS.cpp` (not decompiled yet; field types come from the
NetMessage calls, so names and meanings are still open). IDs 0x2000-0x2012
are separate from the in-game range. A reply carries the same ID as its
request; `CSocketMS` keeps the outstanding request ID at +0x150 and clears it
when the reply arrives.

| ID | Client sends (`fn_3_...`) | Client receives (handler) |
|---|---|---|
| 0x0040 | - | `7EF04` |
| 0x2000 | `7E8D8`: s32, data, u8 (0), s8 | `7EF4C`: s8, u32, data, s8, s8, u32, string, u32, string |
| 0x2002 | `7EDF0`: s16, s8, string, s8 x5 | `7F288`: s8, s8, u32 |
| 0x2003 | - | `7F350`: u32, u32, u32, string, string, u16, s16, u32, u32, string, u32, string, s8, s8, u32, s8, u16; formats an IPv4 address (probably one world-list entry) |
| 0x2005 | `7EBF8`: s8 | `7F13C`: s8 |
| 0x2006 | `7EA90`: s32, u16 | `7F568`: s8, u32, u32; formats an IPv4 address |
| 0x2007 | `7EB3C`: s32, s32, u16 | `7F0E0`: s8 |
| 0x2009 | `7E9DC`: (empty) | `7F058`: s8, u32, u16 |
| 0x2011 | `7EC94`: s32, u8, s32, u8, u8 | `7F1A0`: s8 |
| 0x2012 | `7ED60`: (empty) | `7F1C8`: s8, u8, u32, u8, u8 |
| 0x7001, 0x701D | - | ignored |

`u32` here also covers floats: the read function is the same 4-byte copy.
The leading `s8` in most replies looks like a result code.

## Client network objects

`client/CNetStartupTask.cpp` owns the client's network globals in one static
block (`.bss` 0x54B80). Its `__sinit` constructs, in order:

| Offset | Object | Notes |
|---|---|---|
| +0x60 | `gSocketPS` (`CSocketPS`, 0x11B0 bytes) | `CSocket` base (vptr +0x14); a `CManualMsgRecver` base at +0x150 that embeds a 4 KiB reassembly buffer, a stream object (+0x1150) and its vptr (+0x1164) |
| +0x1210 | network config (0x44 bytes) | copied from the saved network settings (main.dol 0x8017C848, 0x428 bytes) by `fn_3_746F8`; addressing mode 1-3 picks what is copied |
| +0x1260 | `CNetStartupTask` (vptr +0x1C) | derives from `NetStartupTask`; its virtuals forward to the mps library with the config above |
| +0x1280 | connect task | `fn_3_88DC8` ctor; started by `fn_3_74820(ctx, callback)` |
| +0x12A8 | `gSocketMS` (`CSocketMS`, 0x2100 bytes) | `CSocket` base; an `ISocketMS` interface at +0x150 whose methods are the master-server requests |

At startup (`fn_3_74380`) it fills the mps init config (buffer sizes from
main.dol globals, the "abcdefgh" key, the message-ID table) and brings up
the stack. `fn_3_74310` then initialises `gSocketPS` and `gSocketMS`, and
each frame `fn_3_74918` updates the connect task, the startup task and both
sockets.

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

- Framing below the encrypted packets (`mpsSendBuffer`, `mpsReceiveBuffer`,
  `mtNetStream*`): transport (TCP or UDP), length prefixes, and whether
  several messages share one packet.
- Byte order inside the Blowfish key schedule (verify against a capture or
  by emulation).
- The message ID table and handlers (`CSocketPS.cpp`, `SSocketMS*.cpp`).
- The master-server protocol: how a host registers its world and how a
  client gets the world list (client `unk_089E14.cpp`, `CSocketMS*.cpp`;
  server `SSocketMS*.cpp`). With direct-IP mode, a client can skip the
  master server and connect straight to a host on port 9003.
