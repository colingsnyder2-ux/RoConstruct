#include <new>

// INFERRED: scalar deleting destructor of a class derived from HUMAN::HumanoidState
// with two vtable pointers (offsets 0 and 4); operator delete is ??3@YAXPAX@Z.
// The base destructor takes only ecx (this), so it is declared with a single
// __fastcall parameter. This keeps the compiler from zeroing edx before the call.
extern "C" void __fastcall fn_006435c0(void* self);

// INFERRED: unknown vtable globals, referenced by address only
extern "C" char g_0084cc38[];
extern "C" char g_0084cc30[];

struct Obj666da0
{
    const void* table0;
    const void* table1;
};

extern "C" Obj666da0* __fastcall fn_00666520(Obj666da0* self, int unusedEdx, unsigned int flags)
{
    self->table0 = g_0084cc38;
    self->table1 = g_0084cc30;
    fn_006435c0(self);
    if (flags & 1)
        ::operator delete(self);
    return self;
}

#include "reflection/Metadata.h"
#include "reflection/object.h"
#include "reflection/property.h"
#include "reflection/function.h"
#include "reflection/signal.h"

namespace RBX { namespace Metadata {

RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::PropertyDescriptor& descriptor) const
{
    Instance* item = classes ? classes->findFirstChildByName(descriptor.owner.name.name) : NULL;
    if (item) {
        RBX::Reflection::Metadata::Properties* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Properties>();
        if (members) return static_cast<RBX::Reflection::Metadata::Member*>(members->findFirstChildByName(descriptor.name.name));
    }
    return NULL;
}


}}

#include "G3D/Matrix3.h"
#include "G3D/g3dmath.h"

// INFERRED: the argument is a Matrix3 passed by pointer or reference (same ABI),
// and the function checks that every element is finite.
extern "C" bool fn_0053f970(const G3D::Matrix3* m)
{
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (!G3D::isFinite((double)(*m)[r][c])) {
                return false;
            }
        }
    }
    return true;
}

#include "G3D/Vector3.h"

// INFERRED: cdecl helper taking Vector3*; threshold double at 0x82cef8 is unknown, 1e-5 guessed.
extern "C" bool fn_0053f9e0(const G3D::Vector3* v)
{
    if (!v->isFinite())
        return false;
    for (int i = 0; i < 3; ++i) {
        if (!(G3D::abs((double)(*v)[i]) > 1e-5))
            return false;
    }
    return true;
}

// INFERRED: iterator/pointer types are opaque; shapes come from the disassembly only.
struct It { int a, b; };

extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540630(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00540660(void* self, int unusedEdx, int a1);
extern "C" bool __fastcall fn_00540f20(It* self, int unusedEdx, It* other);
extern "C" void* __fastcall fn_00541180(It* self, int unusedEdx);
extern "C" void __fastcall fn_00540f50(It* self, int unusedEdx);
extern "C" int __fastcall fn_0071f210(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540530(void* self, int unusedEdx, int a1);
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);
extern "C" void* __fastcall fn_004e6030(void* self, int unusedEdx, void* p);
extern "C" int __fastcall fn_00545e30(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00540780(void* self, int unusedEdx);
extern "C" void __fastcall fn_004d7db0(void* self, int unusedEdx, void* model);
extern "C" void __fastcall fn_004d8320(void* self, int unusedEdx, void* ptr);
extern int g_00972890;

struct Ref {
    void* p;
    ~Ref() { fn_00502a70(this, 0); }
};

struct Scene {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void* model, int flag);
};

extern "C" void __fastcall fn_005400f0(Scene* self, int unusedEdx, Ref arg)
{
    It it, end;
    int base = fn_00540e80(&arg, 0) + 0xf0;
    fn_00540630((void*)base, 0, (int)&it);
    for (;;) {
        fn_00540660((void*)(fn_00540e80(&arg, 0) + 0xf0), 0, (int)&end);
        if (!fn_00540f20(&it, 0, &end))
            break;
        void* elem = fn_00541180(&it, 0);
        {
            Ref tmp;
            fn_004e6030(&tmp, 0, 0);
            fn_00540530((void*)(fn_0071f210(elem, 0) + 0x20), 0, (int)&tmp);
        }
        g_00972890 -= 1;
        fn_004d7db0(self, 0, elem);
        self->v4(elem, 1);
        fn_00540f50(&it, 0);
    }
    {
        Ref tmp2;
        fn_00545e30(&tmp2, 0, (int)&arg);
        fn_004d8320(self, 0, &tmp2);
    }
    fn_00540780((void*)(fn_00540e80(&arg, 0) + 0xf0), 0);
}

// INFERRED: no class headers were visible, so every type below is a file-local stand-in
// and every callee is declared with the fn_<addr> convention. The result is a best-effort
// reconstruction, not a verified byte match.

struct RcPtr { void* p; };                 // G3D::ReferenceCountedPointer<T> stand-in
struct Color3 { float r, g, b; };

struct MaterialKey {                       // PlayerNativeMaterial::Attributes (INFERRED layout)
    int   kind;
    float a;
    float b;
};

struct WeakRcPtr { void* p; };

struct MapNode {
    char      pad[0x18];
    MaterialKey key;                       // INFERRED
    WeakRcPtr   value;
};

struct RegistryMutex { int dummy; };

struct Registry {
    char pad0[0x20];
    char mapStorage[0x20];                 // std::map<Attributes, WeakRcPtr> lives at +0x20
    RegistryMutex mutex;                   // +0x40
};

struct MaterialObj {                       // INFERRED vtable usage
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(RcPtr tex, Color3 white, float g0, float g1, float x, float a);
};

extern Registry* g_registry;               // [0x972880]
extern long      g_onceFlag;               // [0x972884]
extern float     g_const0;                 // [0x941d5c]
extern float     g_const1;                 // [0x941d60]

extern "C" {
void  fn_00557330(void (*fn)(), long* flag);                      // boost::call_once
void  __fastcall fn_00563090(RegistryMutex* m, int);              // lock
void  __fastcall fn_005630e0(RegistryMutex* m, int);              // unlock
void  __fastcall fn_004f0d40(void* map, int, MapNode** itOut, MaterialKey* key);        // find
RcPtr* __fastcall fn_004e6c00(WeakRcPtr* w, int, RcPtr* out);                           // createStrongPtr
void  __fastcall fn_00598fa0(RcPtr* self, int, void* p);                                // setPointer
void* fn_00551730();                                                                    // new material
const Color3* fn_00514a60();                                                            // Color3::white
WeakRcPtr* __fastcall fn_004f1710(void* map, int, MaterialKey* key);                    // map::operator[]
void  __fastcall fn_004f0c40(WeakRcPtr* self, int, RcPtr* src);                         // weak = strong
void  fn_004f1a00();                                                                    // once init
}

struct GuidLock {
    RegistryMutex* m;
    explicit GuidLock(RegistryMutex* mm) : m(mm) { fn_00563090(m, 0); }
    ~GuidLock() { fn_005630e0(m, 0); }
};

extern "C" RcPtr* __fastcall fn_004f1a60(void* self, int unusedEdx, RcPtr* out, float arg2, float a, float b)
{
    fn_00557330(fn_004f1a00, &g_onceFlag);
    Registry* reg = g_registry;
    GuidLock lock(&reg->mutex);

    MaterialKey key;
    key.kind = 0xc2;
    key.a = a;
    key.b = b;

    out->p = 0;
    void* map = reg->mapStorage;

    MapNode* found = 0;
    fn_004f0d40(map, 0, &found, &key);
    MapNode* endNode = *(MapNode**)((char*)map + 0x18);

    if (found != endNode) {
        RcPtr tmp;
        RcPtr* strong = fn_004e6c00(&found->value, 0, &tmp);
        fn_00598fa0(out, 0, strong->p);
        // tmp released by its destructor (InterlockedDecrement / zeroWeakPointers / delete)
    }

    if (out->p == 0) {
        fn_00598fa0(out, 0, fn_00551730());
        MaterialObj* m = (MaterialObj*)out->p;
        if (a == 1.0f) {
            m->v1();
        } else {
            Color3 white = *fn_00514a60();
            RcPtr copy;
            copy.p = 0;
            fn_00598fa0(&copy, 0, out->p);
            m->v3(copy, white, g_const0, g_const1, arg2, a);
        }
        WeakRcPtr* slot = fn_004f1710(map, 0, &key);
        fn_004f0c40(slot, 0, out);
    }
    return out;
}

// INFERRED: the disassembly pushes no stack arguments before the call, so the callee is declared
// here with no stack args instead of the two the header hint lists. The return value is passed
// through, since eax is untouched after the call.
extern "C" int __fastcall fn_00540780(void* self, int unusedEdx);

extern "C" int __fastcall fn_005404b0(void* self, int unusedEdx)
{
    return fn_00540780((char*)self + 0xc, 0);
}
