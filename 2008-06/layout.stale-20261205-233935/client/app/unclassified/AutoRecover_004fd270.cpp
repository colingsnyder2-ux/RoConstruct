// =============================================================================
// AutoRecover_004fd270.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004fd270.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no headers were supplied, so the types below are minimal local stand-ins.
// INFERRED: the call shapes (Vector3 by value, ctor tail args, buildFace args) are read off the disassembly.
#include <new>

extern "C" int fn_006a0920(int a1);

struct Vector3 { float x, y, z; };
struct Vector2 { float x, y; };

struct Level {
    virtual ~Level();
    int refCount;
    Level(int primitive);
};

struct LevelPtr {
    Level* p;
};

struct LevelArray {
    void append(LevelPtr* const& v);
};

struct Mesh {
    int vtbl;
    LevelArray levels;
    Mesh();
};

struct LevelBuilder {
    int pad[16];
    float uvScaleX;
    float uvScaleY;
    LevelBuilder(LevelPtr& level, Vector3 size, int arg);
    void buildFace(int normalId, int purpose);
};

Vector3* mapToUvw_Legacy(Vector3* out, const Vector3* size, int normalId);
Vector2 x0y0(const Vector3* v);
extern const float kUvScale;

extern "C" Mesh* __fastcall fn_004fd270(Mesh* self, int unusedEdx, const Vector3* size, int normalId, int arg3)
{
    LevelPtr level;
    Level* raw = (Level*)fn_006a0920(0x28);
    level.p = raw ? new (raw) Level(5) : 0;

    self->levels.append(&level);

    LevelBuilder builder(level, *size, 0);
    Vector3 tmp;
    Vector2 uv = x0y0(mapToUvw_Legacy(&tmp, size, normalId));
    builder.uvScaleX = uv.x * kUvScale / size->x;
    builder.uvScaleY = uv.y * kUvScale / size->y;
    builder.buildFace(normalId, 1);
    return self;
}
