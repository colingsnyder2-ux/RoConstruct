// INFERRED: boost::multi_index::detail::ordered_index_node_impl::rebalance_for_erase
// with compressed parent/colour word (low bit = colour: 0=red, 1=black).
enum Local_004c69e0_Color { red = 0, black = 1 };

struct Local_004c69e0_Node;

struct Local_004c69e0_ColorRef {
    unsigned int* r;
    operator Local_004c69e0_Color() const {
        return (Local_004c69e0_Color)(*r & 1u);
    }
    Local_004c69e0_ColorRef& operator=(Local_004c69e0_Color c) {
        *r &= ~1u;
        *r |= (unsigned int)c;
        return *this;
    }
    Local_004c69e0_ColorRef& operator=(const Local_004c69e0_ColorRef& x) {
        return operator=((Local_004c69e0_Color)x);
    }
};

struct Local_004c69e0_ParentRef {
    unsigned int* r;
    operator Local_004c69e0_Node*() const {
        return (Local_004c69e0_Node*)(*r & ~1u);
    }
    Local_004c69e0_ParentRef& operator=(Local_004c69e0_Node* p) {
        *r = (unsigned int)p | (*r & 1u);
        return *this;
    }
    Local_004c69e0_ParentRef& operator=(const Local_004c69e0_ParentRef& x) {
        return operator=((Local_004c69e0_Node*)x);
    }
    Local_004c69e0_Node* operator->() const {
        return (Local_004c69e0_Node*)(*r & ~1u);
    }
};

struct Local_004c69e0_Node {
    unsigned int parentcolor_;
    Local_004c69e0_Node* left_;
    Local_004c69e0_Node* right_;

    Local_004c69e0_ColorRef color() { Local_004c69e0_ColorRef c; c.r = &parentcolor_; return c; }
    Local_004c69e0_ParentRef parent() { Local_004c69e0_ParentRef p; p.r = &parentcolor_; return p; }
    Local_004c69e0_Node*& left() { return left_; }
    Local_004c69e0_Node*& right() { return right_; }
};

extern "C" void fn_004c6770(Local_004c69e0_Node* x, Local_004c69e0_ParentRef root);
extern "C" void fn_004c67f0(Local_004c69e0_Node* x, Local_004c69e0_ParentRef root);

static inline Local_004c69e0_Node* minimum(Local_004c69e0_Node* x)
{
    while (x->left()) x = x->left();
    return x;
}

static inline Local_004c69e0_Node* maximum(Local_004c69e0_Node* x)
{
    while (x->right()) x = x->right();
    return x;
}

extern "C" Local_004c69e0_Node* fn_004c69e0(
    Local_004c69e0_Node* z, Local_004c69e0_ParentRef root,
    Local_004c69e0_Node*& leftmost, Local_004c69e0_Node*& rightmost)
{
    Local_004c69e0_Node* y = z;
    Local_004c69e0_Node* x = 0;
    Local_004c69e0_Node* x_parent = 0;

    if (y->left() == 0) {
        x = y->right();
    } else {
        if (y->right() == 0) {
            x = y->left();
        } else {
            y = y->right();
            while (y->left()) y = y->left();
            x = y->right();
        }
    }
    if (y != z) {
        z->left()->parent() = y;
        y->left() = z->left();
        if (y != z->right()) {
            x_parent = y->parent();
            if (x) x->parent() = y->parent();
            y->parent()->left() = x;
            y->right() = z->right();
            z->right()->parent() = y;
        } else {
            x_parent = y;
        }
        if (root == z)                      root = y;
        else if (z->parent()->left() == z)  z->parent()->left() = y;
        else                                z->parent()->right() = y;
        y->parent() = z->parent();
        Local_004c69e0_Color c = y->color();
        y->color() = z->color();
        z->color() = c;
        y = z;
    } else {
        x_parent = y->parent();
        if (x) x->parent() = y->parent();
        if (root == z) {
            root = x;
        } else {
            if (z->parent()->left() == z) z->parent()->left() = x;
            else                          z->parent()->right() = x;
        }
        if (leftmost == z) {
            if (z->right() == 0) {
                leftmost = z->parent();
            } else {
                leftmost = minimum(x);
            }
        }
        if (rightmost == z) {
            if (z->left() == 0) {
                rightmost = z->parent();
            } else {
                rightmost = maximum(x);
            }
        }
    }
    if (y->color() != red) {
        while (x != root && (x == 0 || x->color() == black)) {
            if (x == x_parent->left()) {
                Local_004c69e0_Node* w = x_parent->right();
                if (w->color() == red) {
                    w->color() = black;
                    x_parent->color() = red;
                    fn_004c6770(x_parent, root);
                    w = x_parent->right();
                }
                if ((w->left() == 0 || w->left()->color() == black) &&
                    (w->right() == 0 || w->right()->color() == black)) {
                    w->color() = red;
                    x = x_parent;
                    x_parent = x_parent->parent();
                } else {
                    if (w->right() == 0 || w->right()->color() == black) {
                        if (w->left()) w->left()->color() = black;
                        w->color() = red;
                        fn_004c67f0(w, root);
                        w = x_parent->right();
                    }
                    w->color() = x_parent->color();
                    x_parent->color() = black;
                    if (w->right()) w->right()->color() = black;
                    fn_004c6770(x_parent, root);
                    break;
                }
            } else {
                Local_004c69e0_Node* w = x_parent->left();
                if (w->color() == red) {
                    w->color() = black;
                    x_parent->color() = red;
                    fn_004c67f0(x_parent, root);
                    w = x_parent->left();
                }
                if ((w->right() == 0 || w->right()->color() == black) &&
                    (w->left() == 0 || w->left()->color() == black)) {
                    w->color() = red;
                    x = x_parent;
                    x_parent = x_parent->parent();
                } else {
                    if (w->left() == 0 || w->left()->color() == black) {
                        if (w->right()) w->right()->color() = black;
                        w->color() = red;
                        fn_004c6770(w, root);
                        w = x_parent->left();
                    }
                    w->color() = x_parent->color();
                    x_parent->color() = black;
                    if (w->left()) w->left()->color() = black;
                    fn_004c67f0(x_parent, root);
                    break;
                }
            }
        }
        if (x) x->color() = black;
    }
    return y;
}

// INFERRED: element is an 8-byte pair whose second dword is a float sort key.
struct HeapElem {
    int   first;
    float key;
};

// INFERRED: the disassembly shows a plain cdecl call with 5 stack args
// (base, hole, top, value by value as 2 dwords), caller pops 0x14.
// This is the push_heap step.
extern "C" void fn_0067c640(HeapElem* base, int hole, int top, HeapElem value);

// INFERRED: std::__adjust_heap on 8-byte elements, compared by the float key.
extern "C" void fn_0067c780(HeapElem* first, int holeIndex, int len, HeapElem value)
{
    int topIndex = holeIndex;
    int child = 2 * holeIndex + 2;
    while (child < len) {
        // INFERRED: comparator written as greater-than on [child-1] vs [child]
        if (first[child - 1].key > first[child].key)
            --child;
        first[holeIndex] = first[child];
        holeIndex = child;
        child = 2 * (child + 1);
    }
    if (child == len) {
        first[holeIndex] = first[len - 1];
        holeIndex = len - 1;
    }
    fn_0067c640(first, holeIndex, topIndex, value);
}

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

#include "G3D/BinaryInput.h"

namespace G3D {
// INFERRED: not declared in the native headers; signature from mangled callee name
bool fileExists(const std::string& filename);
}

// INFERRED: ref-counted pointer return type (vtable 0x84d1d4, ptr, shared count)
struct RefPtrResult {
    void* ptr;
    int* count;
    virtual ~RefPtrResult() {}
};

extern "C" int fn_006a0920(int size);
extern "C" int __fastcall fn_00684b10(void* self, int unusedEdx, const std::string* name, G3D::BinaryInput* bi);

extern "C" RefPtrResult fn_00684eb0(const std::string& filename)
{
    RefPtrResult r;
    r.ptr = 0;
    r.count = 0;
    if (!G3D::fileExists(filename)) {
        return r;
    }
    G3D::BinaryInput bi(filename, G3D::G3D_LITTLE_ENDIAN, true);
    void* obj = (void*)fn_006a0920(0x218);
    void* res = 0;
    if (obj) {
        res = (void*)fn_00684b10(obj, 0, &filename, &bi);
    }
    r.ptr = res;
    int* c = (int*)fn_006a0920(4);
    if (c) {
        *c = 1;
    }
    r.count = c;
    return r;
}

// The original calls through the MSVCR90 import (IAT pointer loaded into ebp).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this looks like a checked-iterator std::vector::erase(first, last).
// The object has a proxy pointer at +0, begin at +0xC and end at +0x10.
struct RbxVecLike {
    unsigned proxy;     // +0x00
    unsigned pad4;      // +0x04
    unsigned pad8;      // +0x08
    unsigned begin;     // +0x0C
    unsigned end;       // +0x10
};

extern "C" int __fastcall fn_0068e150(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);

extern "C" unsigned* __fastcall fn_00697c10(RbxVecLike* self, int unusedEdx,
                                            unsigned* ret, int firstProxy, unsigned first,
                                            int lastProxy, unsigned last)
{
    ret[0] = 0;
    if (!self || self->begin > first || first > self->end)
        _invalid_parameter_noinfo();
    ret[0] = self->proxy;
    ret[1] = first;

    if (self->begin > last || last > self->end)
        _invalid_parameter_noinfo();

    if (ret[0] == 0 || ret[0] != self->proxy)
        _invalid_parameter_noinfo();

    if (ret[1] != last) {
        // INFERRED: the dummy dword is an (empty) tag argument pushed three times.
        int dummy = 0;
        self->end = (unsigned)fn_0068e150((void*)ret[1], 0, (int)last, (int)self->end,
                                          (int)ret[1], dummy, dummy, dummy);
    }
    return ret;
}

// INFERRED: map<unsigned, V>::operator[] where V holds an Ogre AxisAlignedBox; V is modelled as an opaque blob.
extern "C" int __fastcall fn_006976f0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

struct Node {
    Node* left;
    Node* parent;
    Node* right;
    unsigned key;
    char value[0x2c];
    char pad[1];
    char isnil;
};

struct Map {
    void* proxy;
    Node* head;
};

struct Pair {
    unsigned key;
    char value[0x2c];
};

extern "C" void* __fastcall fn_006999f0(Map* self, int unusedEdx, unsigned* keyp)
{
    Node* head = self->head;
    Node* bound = head;
    Node* n = head->parent;
    while (!n->isnil) {
        if (n->key < *keyp) {
            n = n->right;
        } else {
            bound = n;
            n = n->left;
        }
    }
    if (bound == self->head || *keyp < bound->key) {
        Pair p;
        char ret[8];
        p.key = *keyp;
        int* r = (int*)(void*)fn_006976f0(self, 0, (int)ret, (int)self->proxy, (int)bound, (int)&p);
        bound = (Node*)r[1];
    }
    return (char*)bound + 0x10;
}
