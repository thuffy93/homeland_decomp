#!/usr/bin/env python3
# Experimental Homeland world host ("PS", port 9003): the game server a
# client connects to after joining a world through the master server.
#
# A skeleton of the session layer described in docs/PROTOCOL_PS.md, for
# probing the real client: it completes the transport handshake, answers the
# session messages it knows (enter/login/keepalive) and logs everything else
# in full, so each run shows what the client expects next.
#
# Transport: the same mps framing and Blowfish handshake as the master
# server (tools/msserver.py, reused here), with one difference documented in
# NETWORK.md: the world-host session has a 2-byte per-session header before
# the outer ID. Whether the client sends it on the handshake frames too is not
# known, so the header is detected from the client's first frame and mirrored.
# In-game messages with registered IDs travel unencrypted (outer ID = the
# header value, then the game ID); 0x30-wrapped data is also accepted.
#
# Game payload (CSocketPS::OnMessage): u16 value, u16 id, then the fields.
#
# Run with msserver.py --local-world so the master server offers a world
# that points at this machine:
#   python3 tools/msserver.py --dns --local-world Test
#   python3 tools/psserver.py
import argparse, asyncio, importlib.util, os, struct, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
_spec = importlib.util.spec_from_file_location('msserver', os.path.join(HERE, 'msserver.py'))
ms = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ms)

PORT = ms.WORLD_PORT
HANDSHAKE_IDS = (0x30, 0x31, 0x34, 0x35, 0x36)

# Session message IDs (docs/PROTOCOL_PS.md, "Session sequence (host side)")
NAMES = {
    0x103: 'create character (enter world)', 0x104: 'create finished',
    0x105: 'login (existing character)', 0x106: 'logout', 0x107: 'large message',
    0x108: 'keepalive', 0x109: 'continue login / player', 0x10A: 'player',
    0x10B: 'world mode', 0x10C: 'world mode', 0x123: 'talk',
    0x138: 'move (type != 0)', 0x13A: 'move (type 0)', 0x139: 'move with group',
    0x13B: 'move with group',
}


class Out(ms.Writer):
    """A game message: u16 value, u16 id, fields."""

    def __init__(self, mid, value=0):
        super().__init__(mid)
        self.b = bytearray(struct.pack('>HH', value, mid))


def fixed(s, n):
    b = s.encode('shift_jis', 'replace')[:n - 1]
    return b + b'\0' * (n - len(b))


class Host:
    def __init__(self, name):
        self.name = name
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
        body = (self.header or b'') + body
        self.writer.write(struct.pack('>H', len(body)) + body)

    def send_game(self, payload):
        """Unencrypted game message: the payload already starts with the
        u16 value (which takes the header's place) and the id."""
        payload = bytes(payload)
        self.log(f'send 0x{struct.unpack(">H", payload[2:4])[0]:04X} {payload.hex()}')
        self.writer.write(struct.pack('>H', len(payload)) + payload)

    def strip_header(self, body):
        if self.header is None:
            if len(body) >= 2 and struct.unpack('>H', body[:2])[0] in HANDSHAKE_IDS:
                self.header = b''
            elif len(body) >= 4 and struct.unpack('>H', body[2:4])[0] in HANDSHAKE_IDS:
                self.header = body[:2]
            else:
                self.header = b''
            self.log(f'per-session header: {self.header.hex() or "none"}')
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
                elif len(raw) >= 4 and struct.unpack('>H', raw[2:4])[0] == 0x30 and self.header:
                    for payload in self.session.on_frame(raw[2:]):
                        self.log(f'0x30 payload {payload.hex()}')
                        self.on_payload(payload)
                elif len(raw) >= 2 and struct.unpack('>H', raw[:2])[0] == 0x30 and not self.header:
                    for payload in self.session.on_frame(raw):
                        self.log(f'0x30 payload {payload.hex()}')
                        self.on_payload(payload)
                else:
                    self.on_payload(raw)
                await self.writer.drain()
        except asyncio.IncompleteReadError:
            pass
        except Exception as e:
            self.log(f'error: {e!r}')
        finally:
            self.writer.close()
            self.log('closed')

    def on_payload(self, p):
        if len(p) < 4:
            self.log(f'short payload {p.hex()}')
            return
        value, mid = struct.unpack('>HH', p[:4])
        r = ms.Reader(p[4:])
        self.log(f'recv 0x{mid:04X} value={value} {NAMES.get(mid, "")}: {p[4:].hex()}')
        if mid == 0x40:
            # library ping: answer 0x41 with the value (CSocketPS::SendPong)
            self.send_game(Out(0x41).u16(value).b)
        elif mid == 0x103:
            direct, account, name = r.u8(), r.s32(), r.data(13)
            a, extra, b, password = r.u16(), r.data(4), r.s32(), r.data(17)
            self.log(f'  create: direct={direct} account={account} '
                     f'name={name.split(b"\0")[0].decode("shift_jis", "replace")!r} '
                     f'a={a} {extra.hex()} b={b} password={password.split(b"\0")[0]!r}')
            # 0x16F: s32 result 0, s32 host account, host name[13], s8 flag
            self.send_game(Out(0x16F).s32(0).s32(self.host.account)
                           .data(fixed(self.host.name, 13)).s8(0).b)
        elif mid == 0x105:
            direct, account, name, b, c = r.u8(), r.s32(), r.data(13), r.s32(), r.u8()
            self.log(f'  login: account={account} '
                     f'name={name.split(b"\0")[0].decode("shift_jis", "replace")!r} b={b} c={c}')
            # 0x170 (reader: u16, s32, u16, s32); all zero = success, unverified
            self.send_game(Out(0x170).u16(0).s32(0).u16(0).s32(0).b)
        elif mid == 0x108:
            self.send_game(Out(0x16E).b)


def selftest():
    host = Host('PCHost')
    sent = []

    class W:
        def write(self, b): sent.append(b)
        def get_extra_info(self, k): return ('127.0.0.1', 1)
    c = Conn(host, None, W())
    c.log = lambda m: print('  ', m)
    # header detection
    assert c.strip_header(b'\x00\x00\x00\x34rest') == b'\x00\x34rest' and c.header == b'\x00\x00'
    c2 = Conn(host, None, W())
    c2.log = lambda m: None
    assert c2.strip_header(b'\x00\x34rest') == b'\x00\x34rest' and c2.header == b''
    # session replies
    name = fixed('Tester', 13)
    req = struct.pack('>HH', 0, 0x103) + bytes([0]) + struct.pack('>i', 7) + name \
        + struct.pack('>H', 1) + b'\0' * 4 + struct.pack('>i', 0) + fixed('', 17)
    c.on_payload(req)
    reply = sent.pop()
    n = struct.unpack('>H', reply[:2])[0]
    assert struct.unpack('>HH', reply[2:6]) == (0, 0x16F) and n == len(reply) - 2
    c.on_payload(struct.pack('>HH', 0, 0x108))
    assert struct.unpack('>HH', sent.pop()[2:6]) == (0, 0x16E)
    c.on_payload(struct.pack('>HH', 9, 0x40))
    assert struct.unpack('>HHH', sent.pop()[2:8]) == (0, 0x41, 9)
    print('selftest ok')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--host', default='0.0.0.0')
    ap.add_argument('--port', type=int, default=PORT)
    ap.add_argument('--name', default='PCHost', help='host player name sent in 0x16F')
    ap.add_argument('--selftest', action='store_true')
    args = ap.parse_args()
    if args.selftest:
        selftest()
        return
    host = Host(args.name)

    async def serve():
        server = await asyncio.start_server(lambda r, w: Conn(host, r, w).run(), args.host, args.port)
        print(f'world host listening on {args.host}:{args.port}', flush=True)
        async with server:
            await server.serve_forever()
    asyncio.run(serve())


if __name__ == '__main__':
    main()
