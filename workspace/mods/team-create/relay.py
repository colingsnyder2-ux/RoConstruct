import asyncio
import json
import uuid
import protocol as P

HOST = "0.0.0.0"
PORT = 7777
TOKEN = "changeme"


class Relay:
    def __init__(self, token=TOKEN):
        self.token = token
        self.clients = {}          # cid -> (reader, writer, name)
        self.seq = 0
        self.host_id = None
        self.last_state = None

    def _players(self):
        return [{"id": cid, "name": info[2]} for cid, info in self.clients.items()]

    async def broadcast(self, data, exclude=None):
        for cid, (_, writer, _) in list(self.clients.items()):
            if cid == exclude:
                continue
            try:
                writer.write(data)
                await writer.drain()
            except Exception:
                pass

    async def broadcast_player_list(self):
        await self.broadcast(P.frame(P.encode(P.OP_PLAYER_LIST, players=self._players())))

    async def handle(self, reader, writer):
        try:
            auth = json.loads(await reader.readline())
        except Exception:
            writer.close()
            return
        if auth.get("token") != self.token:
            writer.write(b'{"error":"bad token"}\n')
            await writer.drain()
            writer.close()
            return

        cid = str(uuid.uuid4())[:8]
        name = auth.get("name", cid)
        self.clients[cid] = (reader, writer, name)
        if self.host_id is None:
            self.host_id = cid
            print(f"[relay] host is {name} ({cid})", flush=True)
        print(f"[relay] {name} ({cid}) joined", flush=True)

        await self.broadcast_player_list()
        if self.last_state is not None:
            writer.write(P.frame(P.encode(P.OP_FULL_SYNC, state=self.last_state)))
            await writer.drain()

        buf = b""
        try:
            while True:
                data = await reader.read(4096)
                if not data:
                    break
                buf += data
                while True:
                    msg, buf = P.unframe(buf)
                    if msg is None:
                        break
                    op = P.decode(msg)
                    kind = op.get("op")
                    if kind == P.OP_SNAPSHOT and cid == self.host_id:
                        self.last_state = op.get("state")
                    elif kind == P.OP_NAME:
                        self.clients[cid] = (reader, writer, str(op.get("name", name))[:64])
                        name = self.clients[cid][2]
                        await self.broadcast_player_list()
                        continue
                    self.seq += 1
                    op["_seq"] = self.seq
                    op["_from"] = cid
                    await self.broadcast(P.frame(json.dumps(op)), exclude=cid)
        except Exception as exc:
            print(f"[relay] {name} ({cid}) error: {exc}", flush=True)
        finally:
            self.clients.pop(cid, None)
            if self.host_id == cid:
                self.host_id = next(iter(self.clients), None)
                print(f"[relay] host is now {self.host_id}", flush=True)
            print(f"[relay] {name} ({cid}) left", flush=True)
            await self.broadcast_player_list()

    async def run(self, host=HOST, port=PORT):
        server = await asyncio.start_server(self.handle, host, port)
        print(f"[relay] listening on {host}:{port}", flush=True)
        async with server:
            await server.serve_forever()


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("--host", default=HOST)
    ap.add_argument("--port", type=int, default=PORT)
    ap.add_argument("--token", default=TOKEN)
    args = ap.parse_args()
    asyncio.run(Relay(token=args.token).run(host=args.host, port=args.port))


if __name__ == "__main__":
    main()
