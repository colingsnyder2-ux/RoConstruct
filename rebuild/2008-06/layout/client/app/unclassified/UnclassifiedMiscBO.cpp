// INFERRED: raw offset writes; class layout for this Stats::Item subclass is unknown.
extern "C" void __fastcall fn_0045ebe0(void* self, int unusedEdx);
extern "C" bool fn_0060a2f0(void* args);

struct LocalArgs {
    unsigned int a;
    unsigned int b;
};

static inline void setPtr(void* self, int off, unsigned int v) {
    *(unsigned int*)((char*)self + off) = v;
}

extern "C" void* __fastcall fn_0045ecc0(void* self, int unusedEdx, unsigned int arg) {
    fn_0045ebe0(self, 0);
    LocalArgs local;
    local.a = 0x5ec170;
    setPtr(self, 0x00, 0x81a08c);
    setPtr(self, 0x10, 0x81a07c);
    setPtr(self, 0x14, 0x81a074);
    setPtr(self, 0x20, 0x81a06c);
    setPtr(self, 0x24, 0x81a05c);
    setPtr(self, 0x44, 0x81a04c);
    setPtr(self, 0x64, 0x81a03c);
    setPtr(self, 0x84, 0x81a02c);
    setPtr(self, 0xa4, 0x81a01c);
    setPtr(self, 0xc4, 0x81a00c);
    local.b = arg;
    setPtr(self, 0x158, 0);
    if (!fn_0060a2f0(&local)) {
        unsigned int* dst = (unsigned int*)((char*)self + 0x160);
        if (dst) {
            dst[0] = local.a;
            dst[1] = local.b;
        }
        setPtr(self, 0x158, 0x819cdc);
        return self;
    }
    setPtr(self, 0x158, 0);
    return self;
}

#include <stdlib.h>

// INFERRED: func_0045eef0 is the RBX::Script ctor (object size 0x178), one stack arg.
extern "C" void* __fastcall fn_0045eef0(void* self, int unusedEdx, void* arg);
// INFERRED: func_0045c300 is boost::shared_ptr<Script>::shared_ptr<Script, Creatable<Instance>::Deleter>(p, d); the Deleter is an empty 4-byte value.
extern "C" void* __fastcall fn_0045c300(void* self, int unusedEdx, void* p, int deleter);

extern "C" void* fn_0045f0a0(void* out, void* arg)
{
    int deleter = 0;
    void* p = malloc(0x178);
    void* obj = 0;
    if (p)
        obj = fn_0045eef0(p, 0, arg);
    fn_0045c300(out, 0, obj, deleter);
    return out;
}

// INFERRED: std::map<SoundType, shared_ptr<SoundChannel>>::insert (unique-key _Tree::insert, MSVC 2008 layout)

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    unsigned key;
    char pad[9];
    char color;
    char isNil;
};

struct TreeIter {
    int proxy;
    TreeNode* node;
};

struct InsertResult {
    int proxy;
    TreeNode* node;
    bool inserted;
};

struct SoundTree {
    int proxy;
    int pad[5];
    TreeNode* head;
};

extern "C" TreeIter* __fastcall fn_004ae370(SoundTree* self, int unusedEdx, TreeIter* where, bool addLeft, TreeNode* y, const unsigned* val);
extern "C" void fn_004abf40(TreeIter* it);

extern "C" InsertResult* __fastcall fn_004af270(SoundTree* self, int unusedEdx, InsertResult* out, const unsigned* val)
{
    TreeNode* y = self->head;
    TreeNode* x = y->parent;
    bool addLeft = true;
    while (!x->isNil) {
        y = x;
        addLeft = *val < x->key;
        x = addLeft ? x->left : x->right;
    }
    TreeIter where;
    where.proxy = self->proxy;
    where.node = y;
    if (addLeft) {
        if (y == self->head->left) {
            TreeIter* r = fn_004ae370(self, 0, &where, true, y, val);
            out->node = r->node;
            out->inserted = true;
            out->proxy = r->proxy;
            return out;
        }
        fn_004abf40(&where);
    }
    if (where.node->key < *val) {
        TreeIter* r = fn_004ae370(self, 0, &where, addLeft, y, val);
        out->node = r->node;
        out->inserted = true;
        out->proxy = r->proxy;
        return out;
    }
    out->node = where.node;
    out->inserted = false;
    out->proxy = where.proxy;
    return out;
}

#include <new>

namespace RBX {
    class TextureId {};
    namespace Reflection {
        // INFERRED: base descriptor with a vtable and padding up to offset 0x18.
        class PropDescriptor {
        public:
            int pad[5];
            virtual ~PropDescriptor() {}
        };
        // INFERRED: derived vtable store absent in original destructor.
        template<class T, int B>
        class __declspec(novtable) BoundProp : public PropDescriptor {
        public:
            // INFERRED: heap pointer owned by the property object.
            void* owned;
            BoundProp() : owned(0) {}
            ~BoundProp() { if (owned) operator delete(owned); }
        };
    }
    class Sky {
    public:
        static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
    };
    Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

// INFERRED: this is std::vector<pod8>::_Ufill(E* dest, size_t count, const E& val),
// which returns dest + count. The class name is not known, so self is a void*.
// INFERRED: the disassembly pushes only 6 args (add esp,0x18), so this
// declaration has 6 params. The convention and name are unchanged.
// INFERRED: the 5th argument is a pointer-sized struct passed by value, and the
// 6th is an empty tag struct passed by value.

struct E { int v[2]; };
struct Tag { };
struct PtrWrap { const E* p; };

extern "C" int fn_0067ca20(E* dest, unsigned int count, const E* val, void* alloc, PtrWrap val2, Tag tag);

extern "C" E* __fastcall fn_0065ac20(void* self, int unusedEdx, E* dest, unsigned int count, const E& val)
{
    PtrWrap w;
    w.p = &val;
    fn_0067ca20(dest, count, &val, (char*)self + 8, w, Tag());
    return dest + count;
}

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: checked-iterator vector<8-byte element>::erase(first, last); layout from disassembly.
struct Elem { unsigned a, b; };
struct Iter { void* cont; Elem* ptr; };
struct Vec8 {
    void* proxy;
    unsigned pad[2];
    Elem* first;
    Elem* last;
};

extern "C" Iter* __fastcall fn_0065aee0(Vec8* self, int unusedEdx, Iter* out,
                                        void* firstCont, Elem* firstPtr,
                                        void* lastCont, Elem* lastPtr)
{
    out->cont = 0;
    if (!self || firstPtr < self->first || firstPtr > self->last)
        _invalid_parameter_noinfo();
    out->cont = self->proxy;
    out->ptr = firstPtr;
    if (self->first > lastPtr || lastPtr > self->last)
        _invalid_parameter_noinfo();
    if (!out->cont || out->cont != self->proxy)
        _invalid_parameter_noinfo();
    if (out->ptr != lastPtr) {
        Elem* end = self->last;
        Elem* newEnd = out->ptr + (end - lastPtr);
        for (Elem* p = lastPtr; p != end; ++p)
            p[out->ptr - lastPtr] = *p;
        self->last = newEnd;
    }
    return out;
}
