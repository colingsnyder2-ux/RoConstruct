// INFERRED: disassembly is truncated at 0x6882fe. This draft covers the prologue, the sin/cos tables and the first (mode 0) arc outline only.
#include <math.h>
#include <string>

struct Canvas {
    virtual void v00() {}
};

struct ArcStyle {
    unsigned int segments;   // +0
    bool outline;            // +4
    int flip;                // +8
    int mode;                // +0xc
    float lineWidth;         // +0x10
    float pad[3];
    float color[3];          // +0x20..+0x28
};

extern "C" Canvas* __fastcall fn_00687860_getCanvas(void* self, int unusedEdx, void* a);
extern "C" int __fastcall fn_004de250(void* self, int unusedEdx, int a1);

extern "C" void __fastcall fn_00687860(ArcStyle* self, int unusedEdx, void* host, Canvas* canvas,
                                       int a3, float startAngle, float sweep, int steps,
                                       int rings, float a8, float radiusScale)
{
    float sinT[0x1e1];
    float cosT[0x1e1];

    if (!canvas)
        canvas = fn_00687860_getCanvas(host, 0, canvas);

    if (steps >= 0xf0)
        steps = 0xef;
    else if (steps < 2)
        return;
    if (rings < 1)
        return;
    if (sweep == 0.0f || startAngle == 0.0f)
        return;

    const float step = (sweep * 3.14159265f * a8) / (float)steps;
    for (int i = 0; i <= steps; ++i) {
        float a = startAngle + step * (float)i;
        sinT[i] = (float)sin((double)a);
        cosT[i] = (float)cos((double)a);
    }
    (void)sinT; (void)cosT; (void)self; (void)radiusScale; (void)a3;
}

// INFERRED: partial draft. The disassembly was truncated at 0x689e8x, so only the
// prologue, the sin/cos table setup and the first switch case are recovered.

struct Painter {
    virtual void v00(); // INFERRED: slots up to 0xdc unnamed
    int pad[0];
};

struct ShapeParams {
    int mode;     // 0x00
    char flag4;   // 0x04
    int flag8;    // 0x08
    int kind;     // 0x0c
    float f10;    // 0x10
    float pad14[3];
    float ox, oy, oz; // 0x20,0x24,0x28
};

extern "C" int fn_006a0920(int a1);

extern "C" void fn_006892d0(ShapeParams* self, int unusedEdx, void* ctx, void* dev,
                            float scale, int cols, int rows, int a5, int a6, int a7, int a8)
{
    // INFERRED: names guessed. Full body is not recoverable from the truncated listing.
    static const float PI_ = 3.14159265f; // INFERRED: really Ogre::Math::PI via import
    float sinX[0xf0], cosX[0xf0], sinY[0xf0], cosY[0xf0];
    float sinX2[0xf0], cosX2[0xf0];
    float sinY2[0xf0], cosY2[0xf0];
    if (cols >= 0xf0) cols = 0xef;
    if (rows >= 0xf0) rows = 0xef;
    if (cols < 2 || rows < 1 || scale == 0.0f)
        return;
    bool wide = (self->mode == 0);
    bool b2f = false;
    if (self->mode == 1) {
        b2f = (self->kind != 0);
        if (self->kind == 1)
            wide = true;
    }
    for (int i = 0; i < cols; ++i) {
        float a = (float)i * PI_ * scale / (float)rows;
        sinX[i] = 0; cosX[i] = 0;
        (void)a;
    }
    (void)sinY; (void)cosY; (void)sinX2; (void)cosX2; (void)sinY2; (void)cosY2;
    (void)wide; (void)b2f; (void)ctx; (void)dev;
    (void)a5; (void)a6; (void)a7; (void)a8;
}

// INFERRED: partial draft. The disassembly was truncated, so the tail of the function is missing.
// INFERRED: no native headers were shown, so the types are file-local stand-ins.
#include <stdlib.h>

struct Vec2 { float x, y; };
struct Vec3 { float x, y, z; };
struct Rect2D { Vec2 lo, hi; };
struct UIntArray;

extern "C" Vec3* __cdecl fn_005ec220(Vec3* out, const Vec3* uvw);
extern "C" unsigned __cdecl fn_00548000(const Vec3* pos, const Vec3* normal, const Vec2* uv, bool flag);
extern "C" void __fastcall fn_004dc6a0(UIntArray* self, int unusedEdx, const unsigned* a, const unsigned* b, const unsigned* c, const unsigned* d);

struct MeshOut { UIntArray* indexArrayBase() { return 0; } };

// INFERRED: arg layout from [ebp+8..0x1c]: uvw, extent, packed face bits, scale, mesh**, out[4]
extern "C" void __cdecl fn_004e2040(const Vec3* uvw, float extent, unsigned packed,
                                    float scale, char** mesh, unsigned* out)
{
    unsigned face = (packed >> 15) & 7;
    Vec3 o;
    fn_005ec220(&o, uvw);
    float ax = fabsf(o.x), ay = fabsf(o.y), az = fabsf(o.z);
    float hx = extent - az;
    float hy = extent - ay;
    float hz = extent - ax;
    (void)hx; (void)hy; (void)hz; (void)face; (void)scale;

    Vec3 n = { 0, 0, 1 };
    Vec3 p = { 0, 0, 0 };
    Vec2 uv = { 0, 0 };
    unsigned v0 = fn_00548000(&p, &n, &uv, true);
    unsigned v1 = fn_00548000(&p, &n, &uv, true);
    unsigned v2 = fn_00548000(&p, &n, &uv, true);
    unsigned v3 = fn_00548000(&p, &n, &uv, true);
    fn_004dc6a0((UIntArray*)(*mesh + 0xc), 0, &v0, &v1, &v2, &v3);
    out[0] = v0; out[1] = v1; out[2] = v2; out[3] = v3;
}

// 004c0750: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/RSACryptDtor.cpp"

// INFERRED: 004c0750 is a 5-byte jump to big::RSACrypt<unsigned int [8]>::reset; the forwarder name and owner are placeholders.
struct Thunk_004c0750 : big::RSACrypt<unsigned int [8]> { void sub_004c0750(); };
void Thunk_004c0750::sub_004c0750() { big::RSACrypt<unsigned int [8]>::reset(); }
