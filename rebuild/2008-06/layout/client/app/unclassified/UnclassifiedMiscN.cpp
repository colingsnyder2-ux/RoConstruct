#include <string>

// INFERRED: all class/layout names below are guesses from the disassembly
// (no headers were provided).

extern "C" void __fastcall fn_0045ad90(void* self, int unusedEdx); // ReferenceCountedObject::zeroWeakPointers

struct RcObj;

// INFERRED: G3D::ReferenceCountedPointer-like smart pointer
struct RcPtr {
    RcObj* p;
    RcPtr() {} // intentionally uninitialised (used as an out-parameter)
    inline ~RcPtr();
};

struct RcObj {
    virtual ~RcObj() {}
    long refCount; // +4
    int  pad8;     // +8 (weak pointer list)
    std::string name; // +0xc
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void getChild(RcPtr* out, int arg) {} // slot 6 (+0x18)
};

extern "C" long __stdcall InterlockedDecrement(volatile long*);

inline RcPtr::~RcPtr()
{
    RcObj* o = p;
    if (o) {
        if (InterlockedDecrement(&o->refCount) == 0) {
            fn_0045ad90(p, 0);
            if (p) delete p;
        }
        p = 0;
    }
}

// INFERRED: owner object: +4 an int id, +8 a std::string
struct Owner {
    int         unk0;
    int         id;
    std::string name;
};

extern "C" void __fastcall fn_006700e0(Owner* self, int unusedEdx, int arg1, RcPtr arg2)
{
    if (arg2.p == 0) {
        self->name = "";  // INFERRED: literal at 0x80b716
        return;
    }
    self->name = arg2.p->name;
    RcPtr child;
    arg2.p->getChild(&child, self->id);
}

// INFERRED: no CRT header is included, so the CRT import is declared here (called via the IAT, as in the disassembly).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: layouts reconstructed from the disassembly (std::_Tree map with checked iterators)
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

struct TreeIter {
    void* cont;       // proxy / container pointer, compared with tree[0]
    TreeNode* node;
};

struct TreeObj {
    void* proxy;      // +0x00
    int pad[5];       // +0x04..+0x17
    TreeNode* head;   // +0x18
    int size;         // +0x1c
};

extern "C" void __fastcall fn_00671160(TreeObj* self, int unusedEdx, TreeNode* n);          // _Erase
extern "C" void __fastcall fn_00409f60(TreeIter* it, int unusedEdx);                        // _Inc
extern "C" void* __fastcall fn_00670a50(TreeObj* self, int unusedEdx, TreeIter* ret,
                                        void* cont, TreeNode* node);                        // erase(it)

extern "C" TreeIter* __fastcall fn_00671830(TreeObj* self, int unusedEdx, TreeIter* ret,
                                            void* firstCont, TreeNode* firstNode,
                                            void* lastCont, TreeNode* lastNode)
{
    TreeIter first;
    first.cont = firstCont;
    first.node = firstNode;
    TreeNode* begin = self->head->left;

    if (!first.cont || first.cont != self->proxy)
        _invalid_parameter_noinfo();

    if (first.node == begin) {
        TreeNode* head = self->head;
        if (!lastCont || lastCont != self->proxy)
            _invalid_parameter_noinfo();
        if (lastNode == head) {
            fn_00671160(self, 0, self->head->parent);
            self->head->parent = self->head;
            self->size = 0;
            self->head->left = self->head;
            self->head->right = self->head;
            ret->node = self->head->left;
            ret->cont = self->proxy;
            return ret;
        }
    }

    for (;;) {
        if (!first.cont || first.cont != lastCont)
            _invalid_parameter_noinfo();
        TreeNode* n = first.node;
        if (n == lastNode)
            break;
        fn_00409f60(&first, 0);
        TreeIter tmp;
        fn_00670a50(self, 0, &tmp, first.cont, n);
    }
    ret->cont = self->proxy;
    ret->node = first.node;
    return ret;
}

// INFERRED: opaque types; callees are rgmain imports / fn_ externs, member layout from disassembly only.
struct Sub;
struct Mesh;
struct Vec3 { float x, y, z; };
struct MeshPtr { void* rep; Mesh* mesh; };

extern "C" MeshPtr* __fastcall fn_006719f0(void* map, int unusedEdx, void* key, const MeshPtr* src);
extern "C" MeshPtr* __fastcall fn_MeshPtrAssign(MeshPtr* self, int unusedEdx);
extern "C" float __fastcall fn_getBoundingSphereRadius(Mesh* m);
extern "C" const void* __fastcall fn_getBounds(Mesh* m, int unusedEdx, void* ret);
extern "C" Vec3* __fastcall fn_getCenter(const void* box, int unusedEdx, void* ret);
extern "C" unsigned short __fastcall fn_getNumSubMeshes(Mesh* m);
extern "C" Sub* __fastcall fn_getSubMesh(Mesh* m, int unusedEdx, unsigned short i);

typedef void (__thiscall *SinkFn)(void*, Sub*, float*);

struct MeshHolder {
    char pad0[0x34];
    void** sink;      // +0x34, object whose vtable slot 0x1c4 takes (Sub*, float*)
    char pad1[0x78 - 0x38];
    char meshMap[1];  // +0x78 std::map<std::string, Ogre::MeshPtr>
};

extern "C" void __fastcall fn_00671b60(MeshHolder* self, int unusedEdx, void* key, const MeshPtr* src)
{
    fn_MeshPtrAssign(fn_006719f0(self->meshMap, 0, key, src), 0);
    Mesh* mesh = src->mesh;
    float data[4];
    char boxTmp[16];
    data[0] = fn_getBoundingSphereRadius(mesh);
    Vec3* c = fn_getCenter(fn_getBounds(mesh, 0, boxTmp), 0, boxTmp);
    data[1] = c->x;
    data[2] = c->y;
    data[3] = c->z;
    for (int i = 0; i < (int)fn_getNumSubMeshes(src->mesh); ++i) {
        void* obj = self->sink;
        SinkFn f = *(SinkFn*)((char*)*(void**)obj + 0x1c4);
        f(obj, fn_getSubMesh(src->mesh, 0, (unsigned short)i), data);
    }
}

// INFERRED: boost::bind storage objects; layouts guessed from the disassembly offsets only.
struct FnBase { void (*manager)(void*, void*, int); };
struct BoundFn { int a; FnBase* vtable; char pad[0x38]; int tail; };
struct BindStorage { int first; char fn[0x3c]; int last; };

extern "C" int __fastcall fn_00596700(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16);
extern "C" void __fastcall fn_005962d0(void* self, int unusedEdx, void* src);
extern "C" void __fastcall fn_00596470(void* self, int unusedEdx);

// INFERRED: hidden struct return in ebp; arg is a std::string by value copied for the bind.
extern "C" BindStorage* __fastcall fn_005968d0(void* self, int unusedEdx, BindStorage* out, std::string name)
{
    std::string copy(name);
    char tmp[0x20];
    int* src = reinterpret_cast<int*>(self);
    int* srcFn = src ? reinterpret_cast<int*>(*src) : 0;
    (void)srcFn; (void)tmp;
    int* r = reinterpret_cast<int*>(fn_00596700(self, 0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0));
    out->first = 0;
    fn_005962d0(&out->fn, 0, r);
    out->last = r[0x10];
    fn_00596470(self, 0);
    return out;
}

#include <typeinfo>
#include <new>

// INFERRED: this is a boost::function functor manager for a bind_t object
// (0x50 bytes) that holds a function0<void> at offset 8.
struct function_buffer {
    union {
        void* obj_ptr;
        const std::type_info* type;
    };
};

// INFERRED: operator new wrapper; the call site passes a single size argument.
extern "C" int fn_006a0920(int size);
// INFERRED: copy constructor of the bound functor (dest, src).
extern "C" int fn_00596a50(int dest, int src);
// INFERRED: storage2<value<function0<void>>> destructor (thiscall).
extern "C" void __fastcall fn_00596470(void* self, int unusedEdx);

// INFERRED: the original compares against the type_info object at 0x949af8;
// a local functor type stands in for it here.
struct bound_functor_t { char pad[0x50]; };

extern "C" void fn_00596cd0(const function_buffer* in_buffer, function_buffer* out_buffer, int op)
{
    if (op == 0) {
        // clone
        void* src = in_buffer->obj_ptr;
        int mem = fn_006a0920(0x50);
        fn_00596a50(mem, (int)src);
        out_buffer->obj_ptr = (void*)mem;
        return;
    }
    if (op == 1) {
        // destroy
        char* p = (char*)out_buffer->obj_ptr;
        fn_00596470(p + 8, 0);
        ::operator delete(p);
        out_buffer->obj_ptr = 0;
        return;
    }
    // check type
    if (*out_buffer->type == typeid(bound_functor_t)) {
        out_buffer->obj_ptr = in_buffer->obj_ptr;
    } else {
        out_buffer->obj_ptr = 0;
    }
}

// INFERRED: the object being built is a small polymorphic holder (vtable at +0, pointer at +8).
// INFERRED: arg3 onward is a boost signals slot passed by value on the stack; its destructor is
// called on &arg3 at the end. Exact argument types are unknown, so every argument is a dword.

struct FnObject {
    void* vtable;   // +0
    int   pad4;     // +4
    void* payload;  // +8
};

// INFERRED: vtable of the bound-call object stored into the holder on success.
extern "C" char g_00832350[];

extern "C" int  fn_006a0920(int size);   // INFERRED: operator new, only one argument is actually pushed
extern "C" char fn_0060a2f0(int* str);   // StringConverter<CoordinateFrame>::convertToValue
extern "C" void __fastcall fn_00595f90(void* self, int unusedEdx, void* args); // bind storage2 ctor
extern "C" void __fastcall fn_0049f710(void* self, int unusedEdx);             // slot dtor

extern "C" FnObject* __fastcall fn_00596f90(FnObject* self, int unusedEdx,
    int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7,
    int arg8, int arg9, int arg10, int arg11, int arg12, int arg13)
{
    self->vtable = 0;
    if (!fn_0060a2f0(&arg1)) {
        int* p = (int*)fn_006a0920(0x30);
        if (p) {
            p[0] = arg1;
            fn_00595f90(p + 2, 0, &arg3);
        }
        self->payload = p;
        self->vtable = (void*)g_00832350;
    } else {
        self->vtable = 0;
    }
    fn_0049f710(&arg3, 0);
    return self;
}
