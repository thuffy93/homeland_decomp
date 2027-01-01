#!/usr/bin/env python3
# Experimental Homeland world host ("PS", port 9003): the game server a
# client connects to after joining a world through the master server.
#
# A skeleton of the session layer described in docs/game/protocol_ps.md, for
# probing the real client: it completes the transport handshake, answers the
# session messages it knows (enter/login/keepalive) and logs everything else
# in full, so each run shows what the client expects next.
#
# Transport (seen with the real client, 2026-11-17): the same mps framing and
# Blowfish handshake as the master server (tools/net/msserver.py, reused here).
# Client -> host frames carry no header: registered game IDs arrive as the bare
# u16 id + fields, others (0x103, 0x105: they hold the password) in 0x30
# packets whose payload is u16 id + fields. Host -> client frames start with a
# 2-byte per-session header that the client's library skips to find the outer
# ID and that CSocketPS::OnMessage then reads as the u16 'value'
# (client fn_3_A06F4).
#
# Run with msserver.py --local-world so the master server offers a world
# that points at this machine:
#   python3 tools/net/msserver.py --dns --local-world Test
#   python3 tools/net/psserver.py
import argparse, asyncio, importlib.util, os, struct, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
_spec = importlib.util.spec_from_file_location('msserver', os.path.join(HERE, 'msserver.py'))
ms = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ms)

PORT = ms.WORLD_PORT
HANDSHAKE_IDS = (0x30, 0x31, 0x34, 0x35, 0x36)

# Session message IDs (docs/game/protocol_ps.md, "Session sequence (host side)")
NAMES = {
    0x103: 'create character (enter world)', 0x104: 'create finished',
    0x105: 'login (existing character)', 0x106: 'logout', 0x107: 'large message',
    0x108: 'keepalive', 0x109: 'continue login / player', 0x10A: 'player',
    0x10B: 'world mode', 0x10C: 'world mode', 0x123: 'talk',
    0x138: 'move (type != 0)', 0x13A: 'move (type 0)', 0x139: 'move with group',
    0x13B: 'move with group',
}


class Out(ms.Writer):
    """A game message payload: u16 id, fields."""


# IDs the world session sends unencrypted (client .rodata 0x4A7A0, network.md);
# all others go in 0x30 packets.
REGISTERED = (set(range(0x100, 0x103)) | {0x104} | set(range(0x106, 0x16F))
              | set(range(0x171, 0x17A)) | set(range(0x17B, 0x2EB)))


def own_player(oid, name):
    """0x17C, the local player's own state (kind 1: no ID header). Field
    order from the host's writer (SAccountPlayer fn_4_2FDBC) and the client's
    reader; the client creates its player object from it (CMyPlayer
    fn_3_29804 -> fn_3_28858, which hangs if that fails). Values are guesses:
    the semantics of most fields are not known yet."""
    m = Out(0x17C)
    m.u16(oid)                          # object ID (creature +0x0)
    m.b += struct.pack('>fff', 0.0, 0.0, 0.0)   # x, y (+0x28/+0x2C), angle (+0x50)
    m.u16(0)                            # +0x2
    m.u32(0)                            # 3 bytes from +0x21 (+ pad)
    m.u8(0)                             # +0x44
    m.s8(-1).s8(0)                      # +0x161 (client tests -1), +0x162
    m.b += struct.pack('>ff', 0.0, 0.0)          # +0x58, +0x5C
    m.s16(100).s16(100)                 # +0xE, +0x1A (likely HP, max HP)
    m.u8(0)                             # +0x14
    m.s32(0).u32(0)                     # +0x10, +0x1C
    m.data(fixed(name, 46))             # character record (+0x490), name first (guess)
    m.data(b'\0' * 4)                   # 4 bytes (virtual 0x154)
    m.u32(0)                            # fn_4_C6A0(+0x16C)
    m.data(b'\0' * 16)                  # 8 x u16 (fn_4_C77C)
    m.data(b'\0' * 3)
    m.s8(0).u8(0)                       # +0x4A, +0x40
    m.s32(0).s16(0)                     # +0x5C0, +0x5C4
    m.u16(0)                            # +0x24
    m.u8(0)                             # +0x160
    m.s8(0)                             # in state 3
    m.s8(0).u8(0).s8(0)                 # +0x49, +0x5C6, +0x20
    m.s32(0)                            # virtual 0x3C -> value
    return m.b


def fixed(s, n):
    b = s.encode('shift_jis', 'replace')[:n - 1]
    return b + b'\0' * (n - len(b))


class Host:
    def __init__(self, name, flag=0):
        self.name = name
        self.flag = flag
        self.player_id = 1
        self.zone = 0
        self.account = 1
        self.next_id = 0x100


class Conn:
    def __init__(self, host, reader, writer):
        self.host, self.reader, self.writer = host, reader, writer
        peer = writer.get_extra_info('peername') or ('?', 0)
        self.tag = f'{peer[0]}:{peer[1]}'
        self.session = ms.Session(self.send_frame, self.log)
        self.header = None          # bytes of the per-session header, once known

    def log(self, m):
        print(f'[{time.strftime("%H:%M:%S")} {self.tag}] {m}', flush=True)

    def send_frame(self, body):
        # handshake frames (msserver.Session): the client accepted these
        # without a per-session header
        self.writer.write(struct.pack('>H', len(body)) + body)

    def send_msg(self, payload, value=0):
        """Host -> client game message. The client's receive (mps cipher
        manager, client fn_3_A06F4) skips a 2-byte per-session header before
        the outer ID and hands CSocketPS::OnMessage the frame from its start,
        which reads that header as the u16 'value' and then the ID. Registered
        IDs go in plain text; others in a 0x30 packet whose decrypted payload
        is again u16 value, u16 id, fields."""
        payload = bytes(payload)
        mid = struct.unpack('>H', payload[:2])[0]
        hdr = struct.pack('>H', value)
        if mid in REGISTERED:
            body = hdr + payload
            self.log(f'send 0x{mid:04X} plain {body.hex()}')
            self.writer.write(struct.pack('>H', len(body)) + body)
        else:
            # The client decrypts into a buffer and reads the ID at the same
            # header offset (fn_3_A06F4: lhzx id, buf, hdrlen), so the
            # encrypted payload carries the value too: u16 value, u16 id, fields.
            payload = hdr + payload
            self.log(f'send 0x{mid:04X} encrypted {payload.hex()}')
            inner = struct.pack('>IH', self.session.out_seq, len(payload)) + payload
            self.session.out_seq += 1
            body = hdr + struct.pack('>H', 0x30) + self.session.server.encrypt(ms.seal(inner))
            self.writer.write(struct.pack('>H', len(body)) + body)

    def strip_header(self, body):
        if self.header is None:
            if len(body) >= 2 and struct.unpack('>H', body[:2])[0] in HANDSHAKE_IDS:
                self.header = b''
            elif len(body) >= 4 and struct.unpack('>H', body[2:4])[0] in HANDSHAKE_IDS:
                self.header = body[:2]
            else:
                self.header = b''
            self.log(f'client header on handshake: {self.header.hex() or "none"}')
        if self.header and body[:len(self.header)] == self.header:
            return body[len(self.header):]
        return body

    async def run(self):
        self.log('connected')
        try:
            while True:
                n = struct.unpack('>H', await self.reader.readexactly(2))[0]
                raw = await self.reader.readexactly(n)
                if not self.session.ready:
                    body = self.strip_header(raw)
                    self.log(f'handshake frame {body[:2].hex()} ({len(body)} bytes)')
                    for payload in self.session.on_frame(body):
                        self.on_payload(payload)
                else:
                    # client -> host: no header; 0x30 packets carry u16 id +
                    # fields, registered IDs come as the bare u16 id + fields
                    body = self.strip_header(raw)
                    if len(body) >= 2 and struct.unpack('>H', body[:2])[0] == 0x30:
                        for payload in self.session.on_frame(body):
                            self.on_payload(payload, encrypted=True)
                    else:
                        self.on_payload(body)
                await self.writer.drain()
        except asyncio.IncompleteReadError:
            pass
        except Exception as e:
            self.log(f'error: {e!r}')
        finally:
            self.writer.close()
            self.log('closed')

    def on_payload(self, p, encrypted=False):
        if len(p) < 2:
            self.log(f'short payload {p.hex()}')
            return
        mid = struct.unpack('>H', p[:2])[0]
        r = ms.Reader(p[2:])
        self.log(f'recv 0x{mid:04X}{" (encrypted)" if encrypted else ""} {NAMES.get(mid, "")}: {p[2:].hex()}')
        if mid == 0x41:
            self.log('  pong')
        elif mid == 0x103:
            direct, account, name = r.u8(), r.s32(), r.data(13)
            a, extra, b, password = r.u16(), r.data(4), r.s32(), r.data(17)
            self.log(f'  create: direct={direct} account={account} '
                     f'name={name.split(b"\0")[0].decode("shift_jis", "replace")!r} '
                     f'a={a} {extra.hex()} b={b} password={password.split(b"\0")[0]!r}')
            # 0x16F: s32 result 0, s32 host account, host name[13], s8 flag.
            # Client (CModeStateWorldIn OnWorldEnterReply): flag 0 -> save the game to
            # the memory card, then send 0x104 (OnWorldEntrySaved) and go on (state
            # 0xB); flag != 0 -> no save, no 0x104, straight to state 0xB.
            self.send_msg(Out(0x16F).s32(0).s32(self.host.account)
                           .data(fixed(self.host.name, 13)).s8(self.host.flag).b)
        elif mid == 0x105:
            direct, account, name, b, c = r.u8(), r.s32(), r.data(13), r.s32(), r.u8()
            self.log(f'  login: account={account} '
                     f'name={name.split(b"\0")[0].decode("shift_jis", "replace")!r} b={b} c={c}')
            # 0x170 (reader: u16, s32, u16, s32). Client (CModeStateLoginServer
            # fn_3_60E80): s32 @+4 == 0 -> success, s32 @+0xC = zone to load
            # (SerLoaderLinear fn_3_576F4); when loaded it sends 0x109. The
            # u16 @0 is not used there; send our object ID in case.
            self.name = name.split(b"\0")[0].decode("shift_jis", "replace")
            self.send_msg(Out(0x170).u16(self.host.player_id).s32(0).u16(0).s32(self.host.zone).b)
        elif mid == 0x104:
            self.log('  creation finished (client saved): next it should load the world')
        elif mid == 0x109:
            # Host StateClientLogin fn_4_727B4 (login state 2, once the client is
            # ready): tells the others 0x1FC, attaches the player to the zone,
            # then sends this client 0x2C2 (CZone fn_3_8260C: finish the login
            # state -> game mode) and 0x2C3 u8 0 (fn_3_82644: asserts the game
            # mode (id 11) is current, else the client hangs; 0 = fade in).
            if not getattr(self, 'entered', False):
                self.entered = True
                # the local player object first: without it the game mode
                # reads a null player (crash at 0x414, OnWindDestinationCancel)
                self.send_msg(own_player(self.host.player_id, getattr(self, 'name', 'player')))
                self.send_msg(Out(0x2C2).b)
                self.send_msg(Out(0x2C3).u8(0).b)
        elif mid == 0x108:
            self.send_msg(Out(0x16E).b)


def selftest():
    host = Host('PCHost')
    sent = []

    class W:
        def write(self, b): sent.append(b)
        def get_extra_info(self, k): return ('127.0.0.1', 1)
    c = Conn(host, None, W())
    c.log = lambda m: print('  ', m)
    c.session.server = ms.Blowfish(b'0123456789abcdef')
    # 0x103 as the real client sent it (decrypted 0x30 payload, 2026-11-17)
    c.on_payload(bytes.fromhex('010300ffffffff825882520000000000000000000001ffffffff00000001'
                               '0000000000000000000000000000000000'), encrypted=True)
    f = sent.pop()
    n, hdr, oid = struct.unpack('>HHH', f[:6])
    assert n == len(f) - 2 and hdr == 0 and oid == 0x30      # 0x16F is not registered
    p = c.session.server.decrypt(f[6:])
    seq, ln = struct.unpack('>IH', p[2:8])
    payload = ms.unseal(p, 6 + ln)[6:6 + ln]
    assert payload[:4] == b'\x00\x00\x01\x6f' and len(payload) == 4 + 4 + 4 + 13 + 1, payload.hex()
    # 0x108 keepalive (bare 2-byte frame from the client) -> plain 0x16E
    c.on_payload(bytes.fromhex('0108'))
    assert sent.pop() == bytes.fromhex('0004' '0000' '016e')
    print('selftest ok')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--host', default='0.0.0.0')
    ap.add_argument('--port', type=int, default=PORT)
    ap.add_argument('--name', default='PCHost', help='host player name sent in 0x16F')
    ap.add_argument('--flag', type=int, default=0,
                    help='last byte of the 0x16F reply: 0 = client saves to the memory card '
                         'and then sends 0x104; 1 = client skips both')
    ap.add_argument('--zone', type=int, default=0, help='zone number sent in 0x170')
    ap.add_argument('--selftest', action='store_true')
    args = ap.parse_args()
    if args.selftest:
        selftest()
        return
    host = Host(args.name, args.flag)
    host.zone = args.zone

    async def serve():
        server = await asyncio.start_server(lambda r, w: Conn(host, r, w).run(), args.host, args.port)
        print(f'world host listening on {args.host}:{args.port}', flush=True)
        async with server:
            await server.serve_forever()
    asyncio.run(serve())


if __name__ == '__main__':
    main()
