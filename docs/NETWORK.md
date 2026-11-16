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

1. **Stream and cipher, main.dol and `mps*` classes.** `mpsStream`
   (main.dol) writes typed values into a message buffer.
   `mpsClientCipherManager` (client) owns the outgoing message and the cipher
   that received bytes are fed through. *Not decompiled yet.*
2. **`SocketBase`** (`src/shared/SocketBase.inc`, all three modules). Base of
   the sockets. It formats IPv4 addresses as dotted strings before calling the
   transport's `Connect`. It shows the error dialog (`NetErrorFrame`) after an
   optional delay (`gSocketErrorDelay` = 60 frames; `gSocketRetryWait` = 30
   frames is used by the subclasses), and manages the "please wait" frame. When
   the error dialog is dismissed, the socket's `OnError(0x3EE)` runs.
3. **Client socket `CSocketPS`** and **server sockets `SSocketMS*`.** *Not
   decompiled yet*; `CSocketPS.cpp` is about 32 KB and is expected to hold the
   per-message handlers.
4. **Outgoing message API, *`NetMsg`*** (`src/shared/NetMsg.inc`, alone and
   client):

   ```c
   if (NetMsgBegin(id)) {          // fails if not connected or closing
       NetMsgWriteU32(x); ...      // S8 U8 S16 U16 S32 U32 Float Vec2 Data U16Array
       NetMsgEnd();                // sends
   }
   ```

   `NetMsgBegin` writes the 16-bit message ID as the first field. Raw data
   lengths are 16-bit (`NetMsgWriteData` truncates the size to `u16`).
5. **Large messages, `ManualMsgSender`** (`src/alone/ManualMsgSender.cpp`,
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
6. **Receiving, `ManualMsgRecver`** (`src/shared/CManualMsgRecver.inc`,
   `src/{alone,server}/SManualMsgRecver.cpp`): `Begin(arg)`, `End(arg)` and
   `Receive(data, size)`, which feeds every byte to the cipher manager (client)
   or the stream object (server).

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

- Byte order and field encoding inside `mpsStream` (main.dol).
- What the cipher does, and its key exchange (`mpsClientCipherManager`).
- The message ID table and handlers (`CSocketPS.cpp`, `SSocketMS*.cpp`).
- How the world list was obtained before the official service shut down.
