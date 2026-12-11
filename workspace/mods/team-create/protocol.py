import json
import struct

OP_FULL_SYNC = "full_sync"
OP_SNAPSHOT = "snapshot"
OP_CREATE = "create"
OP_SET_PROP = "set_prop"
OP_REPARENT = "reparent"
OP_DELETE = "delete"
OP_CAMERA = "camera"
OP_SELECT = "select"
OP_JOIN = "join"
OP_LEAVE = "leave"
OP_PLAYER_LIST = "player_list"
OP_CHAT = "chat"
OP_NAME = "name"

# Only these classes are copied into the shared place.
WHITELIST_CLASSES = {
    "Part", "Model", "Script", "LocalScript", "SpawnLocation",
    "Decal", "Texture", "IntValue", "NumberValue", "StringValue",
    "BoolValue", "Vector3Value", "CFrameValue", "Color3Value",
}

# Only these properties are copied. Values are tagged by the Lua snapshotter.
WHITELIST_PROPS = (
    "Name", "CFrame", "Size", "BrickColor", "Transparency",
    "Reflectance", "Anchored", "CanCollide", "Shape",
    "TopSurface", "BottomSurface", "FrontSurface", "BackSurface",
    "LeftSurface", "RightSurface", "Source", "Value",
)


def encode(op, **kw):
    return json.dumps({"op": op, **kw})


def decode(raw):
    return json.loads(raw)


def frame(msg):
    if isinstance(msg, dict):
        msg = json.dumps(msg)
    b = msg.encode("utf-8")
    return struct.pack(">I", len(b)) + b


def unframe(buf):
    if len(buf) < 4:
        return None, buf
    n = struct.unpack(">I", buf[:4])[0]
    if n > 16 * 1024 * 1024 or len(buf) < 4 + n:
        return None, buf
    msg = buf[4:4 + n].decode("utf-8")
    return msg, buf[4 + n:]
