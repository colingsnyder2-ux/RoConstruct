// INFERRED: partial draft. The disassembly was truncated at 0x689e8x, so only the
// prologue, the sin/cos table setup and the first switch case are recovered.
#include <string>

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

// INFERRED: the disassembly pushes 9 dwords (a1,a2,a3,a4f,a5f,a6,a7,0.0f,G),
// so the callee is declared with 9 parameters rather than the 5 in the hint.
extern "C" int fn_00687860(int a1, int a2, int a3, float a4, float a5,
                           int a6, int a7, float a8, float a9);

// INFERRED: global float read from 0x84e97c
extern float g_float_0084e97c;

extern "C" int __stdcall fn_0068b5c0(int a1, int a2, int a3, float a4, float a5, int a6, int a7)
{
    return fn_00687860(a1, a2, a3, a4, a5, a6, a7, 0.0f, g_float_0084e97c);
}

// INFERRED: partial draft. The disassembly was truncated, so the tail of the function is missing.
// INFERRED: no native headers were shown, so the types are file-local stand-ins.
#include <stdlib.h>
#include <math.h>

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

// INFERRED: boost multi_index ordered_index_node_impl style rotate_left
// with compressed parent/colour word (low bit = colour).
struct OINode;

struct OIParentRef {
    unsigned int* pc;

    OINode* pointer() const { return (OINode*)(*pc & 0xfffffffeu); }

    OIParentRef& operator=(OINode* p) {
        *pc = (unsigned int)p | (*pc & 1u);
        return *this;
    }
    OIParentRef& operator=(const OIParentRef& r) {
        // INFERRED: keep own colour bit, take other's pointer bits
        *pc = (*pc & 1u) | (*r.pc & 0xfffffffeu);
        return *this;
    }
};

struct OINode {
    unsigned int parentcolor;
    OINode* leftp;
    OINode* rightp;

    OIParentRef parent() { OIParentRef r; r.pc = &parentcolor; return r; }
    OINode*& left() { return leftp; }
    OINode*& right() { return rightp; }
};

extern "C" void fn_004c6770(OINode* x, unsigned int* rootpc)
{
    OIParentRef root;
    root.pc = rootpc;

    OINode* y = x->right();
    x->right() = y->left();
    if (y->left() != 0) {
        y->left()->parent() = x;
    }
    y->parent() = x->parent();
    if (x == root.pointer()) {
        root = y;
    } else if (x == x->parent().pointer()->left()) {
        x->parent().pointer()->left() = y;
    } else {
        x->parent().pointer()->right() = y;
    }
    y->left() = x;
    x->parent() = y;
}

// INFERRED: boost::multi_index::detail::ordered_index_node_impl::rotate_right
// with compressed parent/colour word (low bit = colour).
struct Local_004c67f0_Node;

struct Local_004c67f0_ParentRef {
    unsigned int* pc;

    Local_004c67f0_Node* pointer() const { return (Local_004c67f0_Node*)(*pc & 0xfffffffeu); }

    Local_004c67f0_ParentRef& operator=(Local_004c67f0_Node* p) {
        *pc = (unsigned int)p | (*pc & 1u);
        return *this;
    }
    Local_004c67f0_ParentRef& operator=(const Local_004c67f0_ParentRef& r) {
        *pc = (*pc & 1u) | (*r.pc & 0xfffffffeu);
        return *this;
    }
};

struct Local_004c67f0_Node {
    unsigned int parentcolor;
    Local_004c67f0_Node* leftp;
    Local_004c67f0_Node* rightp;

    Local_004c67f0_ParentRef parent() { Local_004c67f0_ParentRef r; r.pc = &parentcolor; return r; }
    Local_004c67f0_Node*& left() { return leftp; }
    Local_004c67f0_Node*& right() { return rightp; }
};

extern "C" void fn_004c67f0(Local_004c67f0_Node* x, unsigned int* rootpc)
{
    Local_004c67f0_ParentRef root;
    root.pc = rootpc;

    Local_004c67f0_Node* y = x->left();
    x->left() = y->right();
    if (y->right() != 0) {
        y->right()->parent() = x;
    }
    y->parent() = x->parent();
    if (x == root.pointer()) {
        root = y;
    } else if (x == x->parent().pointer()->right()) {
        x->parent().pointer()->right() = y;
    } else {
        x->parent().pointer()->left() = y;
    }
    y->right() = x;
    x->parent() = y;
}

// INFERRED: boost::multi_index::detail::ordered_index_node_impl::link with compressed parent/color word.
struct Local_004c6980_Node;

struct Local_004c6980_ParentRef {
    unsigned int* r;
    Local_004c6980_ParentRef(unsigned int* r_) : r(r_) {}
    operator Local_004c6980_Node*() const {
        return (Local_004c6980_Node*)(*r & ~1u);
    }
    Local_004c6980_ParentRef& operator=(Local_004c6980_Node* p) {
        *r = (unsigned int)p | (*r & 1u);
        return *this;
    }
};

struct Local_004c6980_Node {
    unsigned int parentcolor_;
    Local_004c6980_Node* left_;
    Local_004c6980_Node* right_;

    Local_004c6980_ParentRef parent() { return Local_004c6980_ParentRef(&parentcolor_); }
    Local_004c6980_Node*& left() { return left_; }
    Local_004c6980_Node*& right() { return right_; }
};

extern "C" void fn_004c6870(Local_004c6980_Node* x, Local_004c6980_ParentRef root);

extern "C" void fn_004c6980(Local_004c6980_Node* x, int side, Local_004c6980_Node* position, Local_004c6980_Node* header)
{
    if (side == 0) {
        position->left() = x;
        if (position == header) {
            header->parent() = x;
            header->right() = x;
        } else if (position == header->left()) {
            header->left() = x;
        }
    } else {
        position->right() = x;
        if (position == header->right()) {
            header->right() = x;
        }
    }
    x->parent() = position;
    x->left() = 0;
    x->right() = 0;
    fn_004c6870(x, header->parent());
}

// INFERRED: this is std::__push_heap on 8-byte {int, float} elements, ordered by the float member.
struct HeapPair {
    int   first;
    float second;
};

extern "C" void fn_0067c640(HeapPair* heap, int hole, int top, HeapPair value)
{
    int parent = (hole - 1) / 2;
    while (top < hole && heap[parent].second < value.second) {
        heap[hole] = heap[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    heap[hole] = value;
}
