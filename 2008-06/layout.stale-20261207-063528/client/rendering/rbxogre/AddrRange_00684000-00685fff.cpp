#include <string>
#include <stdlib.h>

// INFERRED: draft only. Arg roles come from the disassembly and nothing was compiled.
// Arguments are guessed as: out vec2, owner (+0x14 = TwoDManager*), text string,
// pos vec2, scale, color, alignX, alignY, flags, quad count, extra.
extern "C" int __fastcall fn_00684640(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);
extern "C" int __fastcall fn_006843f0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12);
extern "C" void __fastcall fn_00682d60(void* twoD, int unusedEdx, std::string name, float a, float b, float c, float d, float e, float f, float g, float h, int color);

struct Vec2f { float x, y; };
struct Surface { virtual void v0(); };
struct TextOwner { char pad[0x14]; void* twoD; };

struct TextDrawer {
    char pad0[0x200];
    int width;
    int height;
    int pad208;
    int unk20c;
    struct Dev {
        char pad[0x24];
        std::string material;
    }* dev;
};

extern "C" void __fastcall fn_00684730(TextDrawer* self, int unusedEdx, Vec2f* out, TextOwner* owner,
                                       std::string* text, Vec2f* pos, float a5, float a6, float a7,
                                       float a8, int alignX, int alignY, int a11)
{
    float x = pos->x;
    float y = pos->y;
    int count = 0;
    for (unsigned i = 0; i < text->size(); ++i)
        if ((*text)[i] != ' ')
            ++count;
    if (!count) {
        out->x = 0;
        out->y = 0;
        return;
    }
    void* glyphs = malloc(count << 6);
    // The real code lays out quads via fn_006843f0 / fn_00684640 and emits them with addQuad.
    (void)x; (void)y; (void)owner; (void)alignX; (void)alignY; (void)a11;
    (void)a5; (void)a6; (void)a7; (void)a8; (void)self;
    free(glyphs);
    out->x = 0;
    out->y = 0;
}

// INFERRED: layout from the disassembly only; field names are guesses.
struct Vec4f { float x, y, z, w; };

struct Func685e30Obj {
    int   f0;
    char  b4;
    int   f8;
    int   fC;
    Vec4f v;
    float p0, p1, p2;
};

// INFERRED: float constant at 0x0081c3b8, name is a guess.
extern "C" float g_float_0081c3b8;

extern "C" void __fastcall fn_00685e30(Func685e30Obj* self, int unusedEdx)
{
    self->v.x = 1.0f; self->v.y = 1.0f; self->v.z = 1.0f; self->v.w = 1.0f;
    self->f0 = 0;
    self->b4 = 0;
    self->f8 = 0;
    Vec4f t = { g_float_0081c3b8, g_float_0081c3b8, g_float_0081c3b8, g_float_0081c3b8 };
    self->v = t;
    self->fC = 2;
    self->p0 = 0.0f;
    self->p1 = 0.0f;
    self->p2 = 0.0f;
}

// INFERRED: the disassembly is truncated after 0x6868c2, so this is a partial draft.
// It covers the setup, the sin/cos tables and the first ring loop only.
#include <math.h>

extern "C" int __fastcall fn_004de250(void* self, int unusedEdx, int a1);

// INFERRED: the render context is a vtable-only object; slots come from the disassembly offsets.
struct RenderCtx {
    virtual void pad() {}
};

struct ShapeDesc {
    int   kind;        // 0x00
    char  flag;        // 0x04
    int   mirror;      // 0x08
    int   capKind;     // 0x0c
    float lineWidth;   // 0x10
    int   pad14[3];
    float ox, oy, oz;  // 0x20..0x28
};

static const float kTwoPi = 6.2831853f; // INFERRED: stands in for the Ogre Math::PI global used by the original

extern "C" void __stdcall fn_00685ea0_impl(ShapeDesc* d, RenderCtx* ctx, void* provider,
                                           float a, float b, float c,
                                           int segs, int rings, int extra)
{
    float sinT[240], cosT[240];
    if (segs >= 240) segs = 239;
    else if (segs < 2) return;
    if (rings < 1) return;
    if (a == 0.0f || b == 0.0f || c == 0.0f) return;

    float dx = a - b;
    float len = sqrtf(dx * dx + c * c);
    if (len == 0.0f) return;

    for (int i = 0; i < segs; ++i) {
        float ang = (float)i * kTwoPi * (float)rings / (float)segs;
        sinT[i + 1] = sinf(ang);
        cosT[i + 1] = cosf(ang);
    }
    sinT[segs] = sinT[0];
    cosT[segs] = cosT[0];
    // INFERRED: the remainder (ring/cap emission via vtable +0xe0/+0xf0/+0xfc/+0x10c/+0x118/+0x11c) is not visible.
    (void)d; (void)ctx; (void)provider; (void)extra;
}
