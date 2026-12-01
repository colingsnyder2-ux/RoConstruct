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

// INFERRED: object layout unknown; vtable stores done through byte offsets.
// INFERRED: 8-byte local is {static data ptr 0x5ec170, ctor arg}, copied to self+0x160 on convert failure.

struct Pair8 {
    const void* a;
    int b;
};

extern "C" char vt_0081a154[], vt_0081a144[], vt_0081a13c[], vt_0081a134[], vt_0081a124[];
extern "C" char vt_0081a114[], vt_0081a104[], vt_0081a0f4[], vt_0081a0e4[], vt_0081a0d4[];
extern "C" char vt_00819ce4[];
extern "C" char data_005ec170[];

extern "C" void* __fastcall fn_0045ebe0(void* self, int unusedEdx);
extern "C" bool fn_0060a2f0(Pair8* out);

#define AT(off) (*(const void**)((char*)self + (off)))

extern "C" void* __fastcall fn_0045eef0(void* self, int unusedEdx, int arg)
{
    fn_0045ebe0(self, 0);

    Pair8 v;
    v.a = data_005ec170;
    AT(0x00) = vt_0081a154;
    AT(0x10) = vt_0081a144;
    AT(0x14) = vt_0081a13c;
    AT(0x20) = vt_0081a134;
    AT(0x24) = vt_0081a124;
    AT(0x44) = vt_0081a114;
    AT(0x64) = vt_0081a104;
    AT(0x84) = vt_0081a0f4;
    AT(0xa4) = vt_0081a0e4;
    AT(0xc4) = vt_0081a0d4;
    v.b = arg;
    AT(0x158) = 0;

    if (!fn_0060a2f0(&v)) {
        Pair8* dst = (Pair8*)((char*)self + 0x160);
        if (dst)
            *dst = v;
        AT(0x158) = vt_00819ce4;
        return self;
    }
    AT(0x158) = 0;
    return self;
}

#include <stdlib.h>

// INFERRED: func_0045ecc0 is the Script ctor (thiscall, one stack arg); returns this.
extern "C" void* __fastcall fn_0045ecc0(void* self, int unusedEdx, int arg);

// INFERRED: boost::shared_ptr<Script>::shared_ptr(Script*, Creatable<Instance>::Deleter)
// at 0x45c250; thiscall, ecx = shared_ptr out, stack = (ptr, empty-deleter dword).
extern "C" void* __fastcall fn_0045c250(void* self, int unusedEdx, void* ptr, int deleter);

// INFERRED: cdecl; arg0 = shared_ptr<Script>* out (returned), arg1 = Script ctor arg.
// Equivalent to Creatable<Instance>::create<Script>(arg).
extern "C" void* fn_0045f020(void* out, int arg)
{
    void* mem = malloc(0x178);
    void* s = 0;
    if (mem)
        s = fn_0045ecc0(mem, 0, arg);
    fn_0045c250(out, 0, s, 0);
    return out;
}

// INFERRED: raw-offset constructor; sub-object vtables written directly (types unknown)
extern "C" {
void* __fastcall fn_0045ebe0(void* self, int unusedEdx);
void* __fastcall fn_0045f120(void* self, int unusedEdx, const char* name, void* val);
void* __fastcall fn_0045f230(void* self, int unusedEdx, const char* name, void* val);
void* __fastcall fn_005c9c70(void* self, int unusedEdx, const char* name);
void* __fastcall fn_0045f340(void* self, int unusedEdx, char* arg);
}

#define F(o) (*(void**)((char*)self + (o)))
#define VT(o, a) (*(unsigned*)((char*)self + (o)) = (a))

void* __fastcall fn_0045f340(void* self, int unusedEdx, char* arg)
{
    fn_0045ebe0(self, 0);
    VT(0x00, 0x81a32c);
    VT(0x10, 0x81a31c);
    VT(0x14, 0x81a314);
    VT(0x20, 0x81a30c);
    VT(0x24, 0x81a2fc);
    VT(0x44, 0x81a2ec);
    VT(0x64, 0x81a2dc);
    VT(0x84, 0x81a2cc);
    VT(0xa4, 0x81a2bc);
    VT(0xc4, 0x81a2ac);
    F(0x170) = arg;

    fn_0045f120(self, 0, "2D CPU Render", arg);
    void* t = fn_0045f120(self, 0, "3D CPU Total", arg + 0x108);
    t = fn_0045f120(t, 0, "CPU Shadow", arg + 0x160);
    fn_0045f120(t, 0, "computeProxyArrays", arg + 0x1b8);
    fn_0045f120(t, 0, "Sort", arg + 0xb0);
    fn_0045f230(t, 0, "Proxy count", arg + 0x220);
    t = fn_0045f230(t, 0, "Total Triangles", arg + 0x228);
    fn_0045f230(t, 0, "Ambient + Unshadowed", arg + 0x234);
    fn_0045f230(t, 0, "Mark Shadows", arg + 0x22c);
    fn_0045f230(t, 0, "Shadowed Light", arg + 0x230);
    fn_0045f120(self, 0, "SwapBuffer", arg + 0x58);

    void* agg = fn_005c9c70(self, 0, "Aggregation");
    F(0x158) = agg;
    fn_0045f230(agg, 0, "Total Chunks", (void*)0x97288c);
    fn_0045f230(F(0x158), 0, "Aggregated Chunks", (void*)0x972890);
    fn_0045f230(F(0x158), 0, "AggregateChunks", (void*)0x972894);

    void* mem = fn_005c9c70(self, 0, "Memory");
    F(0x15c) = fn_005c9c70(mem, 0, "Tex");
    F(0x160) = fn_005c9c70(mem, 0, "VAR");
    F(0x164) = fn_005c9c70(mem, 0, "Video");

    void* sc = fn_005c9c70(self, 0, "State Changes");
    F(0x168) = fn_005c9c70(sc, 0, "Major");
    F(0x16c) = fn_005c9c70(sc, 0, "Minor");
    return self;
}

// INFERRED: std::map<unsigned, T> hint insert (iterator insert(const_iterator where, const value_type& v)),
// compiled with checked iterators; node layout: left +0, parent +4, right +8, key +0xc, isnil +0x19.
// INFERRED: tree layout: proxy +0, head +0x18, size +0x1c.

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    unsigned key;
    unsigned pad;
    unsigned pad2;
    char color;
    char isnil;
};

struct TreeIter {
    void* proxy;
    TreeNode* node;
};

struct Tree {
    void* proxy;
    unsigned pad[5];
    TreeNode* head;
    unsigned size;
};

extern "C" int __fastcall fn_004af270(void* self, int unusedEdx, int a1, int a2);
extern "C" void __fastcall fn_004ae370(Tree* self, int unusedEdx, TreeIter* ret, int addLeft, TreeNode* where, const unsigned* val);
extern "C" void __fastcall fn_004abf40(TreeIter* self);
extern "C" void __fastcall fn_005b7250(TreeIter* self);
extern "C" bool __fastcall fn_005ecca0(TreeIter* self, int unusedEdx, TreeIter* other);
extern "C" void __cdecl _invalid_parameter_noinfo();

extern "C" TreeIter* __fastcall fn_00592350(Tree* self, int unusedEdx, TreeIter* ret,
                                            void* whereProxy, TreeNode* whereNode, const unsigned* val)
{
    if (self->size == 0) {
        fn_004ae370(self, 0, ret, 1, self->head, val);
        return ret;
    }
    if (!whereProxy || whereProxy != self->proxy)
        _invalid_parameter_noinfo();

    if (whereNode == self->head->left) {
        if (*val < whereNode->key) {
            fn_004ae370(self, 0, ret, 1, whereNode, val);
            return ret;
        }
    } else {
        if (!whereProxy || whereProxy != self->proxy)
            _invalid_parameter_noinfo();
        if (whereNode == self->head) {
            TreeNode* last = self->head->right;
            if (last->key < *val) {
                fn_004ae370(self, 0, ret, 0, last, val);
                return ret;
            }
        } else if (*val < whereNode->key) {
            TreeIter prev = { whereProxy, whereNode };
            fn_004abf40(&prev);
            if (prev.node->key < *val) {
                if (prev.node->right->isnil)
                    fn_004ae370(self, 0, ret, 0, prev.node, val);
                else
                    fn_004ae370(self, 0, ret, 1, whereNode, val);
                return ret;
            }
        } else if (whereNode->key < *val) {
            TreeIter next = { whereProxy, whereNode };
            TreeIter endIt = { self->proxy, self->head };
            fn_005b7250(&next);
            if (fn_005ecca0(&next, 0, &endIt) || *val < next.node->key) {
                if (whereNode->right->isnil)
                    fn_004ae370(self, 0, ret, 0, whereNode, val);
                else
                    fn_004ae370(self, 0, ret, 1, next.node, val);
                return ret;
            }
        }
    }

    TreeIter tmp;
    TreeIter* r = (TreeIter*)(long)fn_004af270(self, 0, (int)&tmp, (int)val);
    ret->proxy = r->proxy;
    ret->node = r->node;
    return ret;
}

// INFERRED: no class headers were provided, so the types below are minimal
// stand-ins that reproduce the member offsets seen in the disassembly.

struct ClassDescriptor;

struct AccessorImpl {            // 0x18-byte object allocated by fn_006a0920
    void*       vtbl;            // +0x00
    void*       owner;           // +0x04
    int         a3;              // +0x08
    int         pad0c;           // +0x0c (never written here)
    int         a4;              // +0x10
    int         a5;              // +0x14
};

struct SoundFloatProp {          // derived from TypedPropertyDescriptor<float>
    void*         vtbl;          // +0x00
    char          base[0x14];    // +0x04 .. +0x17 (base-class members)
    AccessorImpl* accessor;      // +0x18
};

// INFERRED: null auto_ptr passed by value to the base constructor.
// Its destructor gives the temporary's EH unwind states in the original.
struct NullAutoPtr {
    void* p;
    NullAutoPtr() : p(0) {}
    ~NullAutoPtr() { if (p) ::operator delete(p); }
};

// INFERRED: vtables of the derived property descriptor and its accessor impl.
extern "C" char g_00824134[];
extern "C" char g_0083760c[];

extern "C" int fn_006a0920(int a1);                      // operator new
extern "C" ClassDescriptor* fn_005bb7f0();               // Described<SoundService,...>::classDescriptor
extern "C" void __fastcall fn_00445610(void* self, int unusedEdx,
                                       ClassDescriptor* desc, const char* name,
                                       const char* category, NullAutoPtr getter,
                                       int arg6);

extern "C" SoundFloatProp* __fastcall fn_005bb940(SoundFloatProp* self, int unusedEdx,
                                                  const char* arg1, const char* arg2,
                                                  int arg3, int arg4, int arg5, int arg6)
{
    fn_00445610(self, 0, fn_005bb7f0(), arg1, arg2, NullAutoPtr(), arg6);
    self->vtbl = (void*)g_00824134;

    AccessorImpl* impl = (AccessorImpl*)fn_006a0920(0x18);
    if (impl) {
        impl->vtbl  = (void*)g_0083760c;
        impl->owner = self;
        impl->a3    = arg3;
        impl->a4    = arg4;
        impl->a5    = arg5;
    }

    AccessorImpl* old = self->accessor;
    if (impl != old && old)
        ::operator delete(old);
    self->accessor = impl;
    return self;
}

extern "C" int __fastcall fn_0065af80(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" int __fastcall fn_0065aee0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);
// INFERRED: _Vector_iterator::operator+ ; ecx = iterator, args = (result buffer, offset), returns pointer to iterator
extern "C" int* __fastcall fn_0067c910(void* self, int unusedEdx, void* outBuf, unsigned n);

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: layout of a checked-iterator vector<shared_ptr<Instance>>: container ptr at 0, first/last at 0xc/0x10
struct InstVec {
    int* cont;
    int pad[2];
    int* first;
    int* last;
    int* end;
};

// INFERRED: behaves like vector::resize(newSize, val) with val (8 bytes, shared_ptr) passed on the stack
extern "C" void __fastcall fn_0065b430(InstVec* self, int unusedEdx, unsigned newSize, int v1, int v2)
{
    int* last = self->last;
    unsigned size = (unsigned)(last - self->first) >> 1;
    if (newSize > size) {
        if (self->first > last)
            _invalid_parameter_noinfo();
        fn_0065af80(self, 0, (int)self->cont, (int)self->last,
                    (int)(newSize - (((unsigned)((char*)self->last - (char*)self->first)) >> 3)),
                    (int)&v1);
        return;
    }
    if (newSize < size) {
        if (self->first > last)
            _invalid_parameter_noinfo();
        int* cont = self->cont;
        int* first = self->first;
        if (first > self->last)
            _invalid_parameter_noinfo();
        struct { int* cont; int* ptr; } it;
        it.cont = self->cont;
        it.ptr = first;
        int tmp[2];
        int* r = fn_0067c910(&it, 0, tmp, newSize);
        fn_0065aee0(self, 0, (int)tmp, r[0], r[1], (int)it.cont, (int)last);
        (void)cont;
    }
}
