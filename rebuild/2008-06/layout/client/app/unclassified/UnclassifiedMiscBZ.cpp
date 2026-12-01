// INFERRED: boost::multi_index::detail::ordered_index_node_impl::rebalance
// with compressed parent/colour word (low bit = colour: 0=red, 1=black).
enum Local_004c6870_Color { red = 0, black = 1 };

struct Local_004c6870_Node;

struct Local_004c6870_ColorRef {
    unsigned int* r;
    operator Local_004c6870_Color() const {
        return (Local_004c6870_Color)(*r & 1u);
    }
    Local_004c6870_ColorRef& operator=(Local_004c6870_Color c) {
        *r &= ~1u;
        *r |= (unsigned int)c;
        return *this;
    }
    Local_004c6870_ColorRef& operator=(const Local_004c6870_ColorRef& x) {
        return operator=((Local_004c6870_Color)x);
    }
};

struct Local_004c6870_ParentRef {
    unsigned int* r;
    operator Local_004c6870_Node*() const {
        return (Local_004c6870_Node*)(*r & ~1u);
    }
    Local_004c6870_ParentRef& operator=(Local_004c6870_Node* p) {
        *r = (unsigned int)p | (*r & 1u);
        return *this;
    }
    Local_004c6870_ParentRef& operator=(const Local_004c6870_ParentRef& x) {
        return operator=((Local_004c6870_Node*)x);
    }
    Local_004c6870_Node* operator->() const {
        return (Local_004c6870_Node*)(*r & ~1u);
    }
};

struct Local_004c6870_Node {
    unsigned int parentcolor_;
    Local_004c6870_Node* left_;
    Local_004c6870_Node* right_;

    Local_004c6870_ColorRef color() { Local_004c6870_ColorRef c; c.r = &parentcolor_; return c; }
    Local_004c6870_ParentRef parent() { Local_004c6870_ParentRef p; p.r = &parentcolor_; return p; }
    Local_004c6870_Node*& left() { return left_; }
    Local_004c6870_Node*& right() { return right_; }
};

extern "C" void fn_004c6770(Local_004c6870_Node* x, Local_004c6870_ParentRef root);
extern "C" void fn_004c67f0(Local_004c6870_Node* x, Local_004c6870_ParentRef root);

extern "C" void fn_004c6870(Local_004c6870_Node* x, Local_004c6870_ParentRef root)
{
    x->color() = red;
    while (x != root && x->parent()->color() == red) {
        if (x->parent() == x->parent()->parent()->left()) {
            Local_004c6870_Node* y = x->parent()->parent()->right();
            if (y && y->color() == red) {
                x->parent()->color() = black;
                y->color() = black;
                x->parent()->parent()->color() = red;
                x = x->parent()->parent();
            } else {
                if (x == x->parent()->right()) {
                    x = x->parent();
                    fn_004c6770(x, root);
                }
                x->parent()->color() = black;
                x->parent()->parent()->color() = red;
                fn_004c67f0(x->parent()->parent(), root);
            }
        } else {
            Local_004c6870_Node* y = x->parent()->parent()->left();
            if (y && y->color() == red) {
                x->parent()->color() = black;
                y->color() = black;
                x->parent()->parent()->color() = red;
                x = x->parent()->parent();
            } else {
                if (x == x->parent()->left()) {
                    x = x->parent();
                    fn_004c67f0(x, root);
                }
                x->parent()->color() = black;
                x->parent()->parent()->color() = red;
                fn_004c6770(x->parent()->parent(), root);
            }
        }
    }
    root->color() = black;
}

#include <vector>

namespace RBX { namespace LDraw2Lua { class LDrawItem; } }

// INFERRED: no class header was provided, so Resource is declared locally.
// The vector<LDrawItem*> sits at +0xd8 (its end pointer at +0xe8), and the
// disassembly is a checked-iterator erase(begin(), end()), i.e. clear().
class Resource {
public:
    void release();
private:
    char pad[0xd8];
    std::vector<RBX::LDraw2Lua::LDrawItem*> drawItems;
};

void Resource::release()
{
    drawItems.erase(drawItems.begin(), drawItems.end());
}

// INFERRED: the callee is cdecl with six pushed arguments (the caller's
// `add esp, 0x1c` covers the six pushes plus the 4-byte local slot), so it is
// declared as plain cdecl. Its real signature is unknown.
extern "C" int fn_00659f60(int a1, int a2, int a3, void* p, int a5, int a6);

// INFERRED: the object type is unknown; the code only uses (this + 8).
extern "C" int __fastcall fn_0067d5b0(void* self, int unusedEdx, int arg1, int arg2, int arg3)
{
    // INFERRED: a byte is zeroed and then passed as a whole dword (upper bytes
    // uninitialised), matching `mov byte [esp],0` / `mov eax,[esp]`.
    int flag;
    *(char*)&flag = 0;
    // INFERRED: volatile forces arg3 to be loaded twice, as the original does.
    // This is a guess and has not been checked against the original bytes.
    volatile int& v = arg3;
    return fn_00659f60(arg1, arg2, v, (char*)self + 8, v, flag);
}

// INFERRED: callee is vector<Listener<Players,SuperSafeChanged>*, alloc>::push_back
// (thiscall: ecx = vector, one stack arg = const T&). Declared per the fixed naming convention.
extern "C" void __fastcall fn_004213a0(void* vec, int unusedEdx, void* const* value);

// INFERRED: target is a thiscall member (uses ecx, ret 4). It pushes its argument onto
// the listener vector stored at this+0xD8.
extern "C" void __fastcall fn_0067da50(char* self, int unusedEdx, void* listener)
{
    void* local = listener;
    fn_004213a0(self + 0xd8, 0, &local);
}

// INFERRED: best-effort draft. Class and header layouts are unknown, so everything is declared locally with extern "C" fn_ names.
// Fix for the earlier C2148: the pad array after the vector had a negative size. The vectors at 0x2a4 and 0x2b0 are one std::vector<unsigned char> (first at 0x2b0, last at 0x2b4), so there is now a single member and no trailing pad.
#include <algorithm>
#include <string.h>
#include <math.h>

struct Obj;
struct Vec3 { float x, y, z; };

// INFERRED: 0x278 flag selects the visibility query, 0x27a flag selects the "mark selected" output.
struct Self {
    void** vtbl;
    char pad0[0xe0];
    Obj** itemsBegin;                       // 0xe4
    Obj** itemsEnd;                         // 0xe8
    char pad1[0x274 - 0xec];
    void* history;                          // 0x274 FrameHistory*
    bool flag278;
    char pad2;
    bool flag27a;
    char pad3[0x29c - 0x27b];
    float ratio;                            // 0x29c
    int minCount;                           // 0x2a0
    std::vector<unsigned char> state;       // 0x2a4 (first at 0x2b0, last at 0x2b4)
};

struct Frame { float a, b, c; };

extern "C" int fn_006a0920(int a1);
extern "C" int __fastcall fn_0065b430(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_0065aee0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);
extern "C" int __fastcall fn_006740e0(void* self, int unusedEdx, int a1);
extern "C" Frame* __fastcall fn_00678630(void* self, int unusedEdx, int ago);
extern "C" float __fastcall fn_00679990(void* self, int unusedEdx, int n);
extern "C" void __fastcall fn_006785f0(void* self, int unusedEdx, const void* frame);

extern bool g_enabled;  // 0x962f64
extern float g_k0;      // 0x962f6c
extern float g_k1;      // 0x962f70

extern "C" void __fastcall fn_0067daf0(Self* self, int unusedEdx, void* arg1)
{
    std::vector<double> dists;
    bool enabled = g_enabled && self->history;
    size_t n = self->itemsEnd - self->itemsBegin;

    if (enabled) {
        dists.resize(n);
    }
    if (n) {
        self->state.resize(n, 0);
        memset(&self->state[0], 0, self->state.size());
    }
    // INFERRED: per-item visibility pass; decompiled control flow incomplete.
    for (size_t i = 0; i < n; ++i) {
        self->state[i] = 2;
    }
    if (enabled) {
        int count = (int)dists.size();
        std::sort(dists.begin(), dists.end());
        for (int i = 0; i < count; ++i) {
            self->state[i] = 3;
        }
    }
}

// INFERRED: no Ogre header path is known to resolve, so MeshPtr is declared locally.
// Layout is vtable + pRep + pUseCount = 12 bytes, which matches "ret 12" for a by-value argument.
// The imports are rgmain's operator= and virtual ~MeshPtr.
namespace Ogre {
class __declspec(dllimport) MeshPtr {
public:
    virtual ~MeshPtr();
    MeshPtr& operator=(const MeshPtr& r);
private:
    void* pRep;
    unsigned* pUseCount;
};
}

// INFERRED: __thiscall setter taking MeshPtr by value, which stores it at this+0xcc.
// The callee destroys the by-value argument, which explains the SEH frame and the ~MeshPtr call.
struct fn_0067c520_Obj {
    char pad[0xcc];
    Ogre::MeshPtr mesh;
};

extern "C" void __fastcall fn_0067c520(fn_0067c520_Obj* self, int unusedEdx, Ogre::MeshPtr m)
{
    self->mesh = m;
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
