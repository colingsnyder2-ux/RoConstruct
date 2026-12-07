// 006d06f0: explicit instantiation of the class the body at 006d06f0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <XTToolkitPro.h>

template class CXTPBatchAllocManagerT<class CXTPReportRowAllocator,struct CXTPReportGroupRow_BatchData>;

// INFERRED: no native headers were shown for this function, so every type below is a
// minimal local stand-in. The layouts and vtable slots are taken from the disassembly.

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

namespace G3D {
class ReferenceCountedObject {
public:
    virtual ~ReferenceCountedObject() {}
    volatile long m_refCount;                 // +4
    void ReferenceCountedObject_zeroWeakPointers();
};
}

namespace Ogre {

class Resource;
class Texture {
public:
    // INFERRED: slot 24 (+0x60) and slot 25 (+0x64) are width/height style getters.
    virtual int slot_pad() { return 0; }
};

template <class T>
class SharedPtr {
public:
    virtual ~SharedPtr() {}
    T* pRep;                 // +4
    unsigned int* pUseCount; // +8
};

class TexturePtr : public SharedPtr<Texture> {
public:
    __declspec(dllimport) TexturePtr(const SharedPtr<Resource>& r);
    __declspec(dllimport) virtual ~TexturePtr();
};

class TextureManager {
public:
    __declspec(dllimport) static TextureManager& getSingleton();
};

}

struct SelfObj {
    int pad0;
    int field4;
};

struct RectOut {
    float x0, y0, x1, y1;
};

typedef G3D::ReferenceCountedObject RCO;

// Release a G3D-style intrusive reference (the inlined ReferenceCountedPointer dtor).
static inline void releaseRef(RCO* p)
{
    if (p) {
        if (InterlockedDecrement(&p->m_refCount) == 0) {
            p->ReferenceCountedObject_zeroWeakPointers();
            if (p) {
                delete p;
            }
        }
    }
}

typedef RCO* (__fastcall *GetRefFn)(void* self, int edx, RCO** ret, int arg);
typedef void (__fastcall *GetTexFn)(void* self, int edx, Ogre::SharedPtr<Ogre::Resource>* ret, const void* name);
typedef int  (__fastcall *GetIntFn)(void* self, int edx);

extern "C" RectOut* __fastcall fn_00670210(SelfObj* self, int unusedEdx, RectOut* out, RCO* source)
{
    RCO* tmpRef = 0;
    {
        void** vt = *(void***)source;
        ((GetRefFn)vt[6])(source, 0, &tmpRef, self->field4);
    }
    releaseRef(tmpRef);

    Ogre::TextureManager& mgr = Ogre::TextureManager::getSingleton();
    Ogre::SharedPtr<Ogre::Resource>* resTmp;
    char resBuf[12];
    resTmp = (Ogre::SharedPtr<Ogre::Resource>*)resBuf;
    {
        void** vt = *(void***)&mgr;
        ((GetTexFn)vt[0x4c / 4])(&mgr, 0, resTmp, (const char*)source + 0xc);
    }

    Ogre::TexturePtr tex(*resTmp);
    // temporary SharedPtr<Resource> released here (inlined in the original)

    void** tvt = *(void***)tex.pRep;
    int a = ((GetIntFn)tvt[0x64 / 4])(tex.pRep, 0);
    void** tvt2 = *(void***)tex.pRep;
    int b = ((GetIntFn)tvt2[0x60 / 4])(tex.pRep, 0);

    out->x0 = 0.0f;
    out->y0 = 0.0f;
    out->x1 = (float)(unsigned int)a;
    out->y1 = (float)(unsigned int)b;

    // tex destroyed here
    releaseRef(source);
    return out;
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

// INFERRED: declaration-only views of the real Ogre classes (rgmain imports, called through the IAT as in the binary at
// 00671b60); Ogre headers cannot be included in this unit because it holds stand-in Ogre types for 00670210. Member names,
// signatures and constness are the exe's import names: Mesh::getBoundingSphereRadius, Mesh::getBounds, AxisAlignedBox::
// getCenter, Mesh::getNumSubMeshes, Mesh::getSubMesh, MeshPtr::operator=.
#include <map>
namespace Ogre {
class SubMesh;
class Vector3 { public: float x, y, z; };
class AxisAlignedBox { public: __declspec(dllimport) Vector3 getCenter() const; };
class Mesh {
public:
    __declspec(dllimport) float getBoundingSphereRadius() const;
    __declspec(dllimport) const AxisAlignedBox& getBounds() const;
    __declspec(dllimport) unsigned short getNumSubMeshes() const;
    __declspec(dllimport) SubMesh* getSubMesh(unsigned short index) const;
};
class MeshPtr : public SharedPtr<Mesh> {
public:
    __declspec(dllimport) MeshPtr();
    __declspec(dllimport) MeshPtr(const MeshPtr& r);
    __declspec(dllimport) MeshPtr& operator=(const MeshPtr& r);
    __declspec(dllimport) virtual ~MeshPtr();
    Mesh* operator->() const { return pRep; }
};
}

typedef void (__thiscall *SinkFn)(void*, Ogre::SubMesh*, float*);

struct MeshHolder {
    char pad0[0x34];
    void** sink;      // +0x34, RbxSceneNode* (setSphere, vtable slot 0x1c4: SubMesh*, Sphere{radius, center})
    char pad1[0x78 - 0x38];
    std::map<std::string, Ogre::MeshPtr> meshes;  // +0x78 (AdornRbxGfx2008.h: meshes)
};

// 00671b60: AdornRbxGfx helper (name not in the registry): cache the mesh by name, then setSphere on every sub-mesh,
// the same block as AdornRbxGfx::sphere's mesh creation (AdornRbxGfx.cpp).
extern "C" void __fastcall fn_00671b60(MeshHolder* self, int unusedEdx, const std::string& key, const Ogre::MeshPtr& src)
{
    self->meshes[key] = src;
    Ogre::Mesh* mesh = src.pRep;
    float data[4];
    data[0] = mesh->getBoundingSphereRadius();
    Ogre::Vector3 c = mesh->getBounds().getCenter();
    data[1] = c.x;
    data[2] = c.y;
    data[3] = c.z;
    for (int i = 0; i < (int)mesh->getNumSubMeshes(); ++i) {
        void* obj = self->sink;
        SinkFn f = *(SinkFn*)((char*)*(void**)obj + 0x1c4);
        f(obj, mesh->getSubMesh((unsigned short)i), data);
    }
}

#include <string>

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
