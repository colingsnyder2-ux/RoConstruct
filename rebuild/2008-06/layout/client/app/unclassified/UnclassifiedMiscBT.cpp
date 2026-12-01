#include <stdlib.h>

namespace G3D { class Color3; }

namespace RBX
{
    // INFERRED: a virtual base makes PartInstance pointer-to-members 12 bytes
    // {code, this-adjust, vbtable index}, matching the three-dword argument blocks.
    class PartInstanceVBase {};

    class PartInstance : public virtual PartInstanceVBase
    {
    public:
        // INFERRED: getter at 0x00598bf0, setter at 0x0059e3d0
        const G3D::Color3& getColor() const;
        void setColor3(const G3D::Color3& c); // exe name ?setColor3@PartInstance@RBX@@QAEXABVColor3@G3D@@@Z (0059e3d0)
    };
}

typedef const G3D::Color3& (RBX::PartInstance::*ColorGetter)() const;
typedef void (RBX::PartInstance::*ColorSetter)(const G3D::Color3&);

// PropDescriptor<PartInstance,Color3> constructor (thiscall)
extern "C" int __fastcall fn_0059ca00(void* self, int unusedEdx,
                                      const char* name, const char* category,
                                      ColorGetter getter, ColorSetter setter,
                                      int flags);

// INFERRED: the static prop_Color object lives at 0x0097610c
extern "C" char g_0097610c[];

// INFERRED: atexit destructor stub for prop_Color
extern "C" void fn_007fde10(void);

// INFERRED: the mangled dynamic-initializer name cannot be written in C++; using fn_<addr> convention
extern "C" void fn_007f4630(void)
{
    fn_0059ca00(g_0097610c, 0,
                "Color", "Appearance",
                &RBX::PartInstance::getColor, &RBX::PartInstance::setColor3,
                0);
    atexit(fn_007fde10);
}

// INFERRED: SignalDesc<RunService, void(float)> modeled as a struct with a thiscall constructor-like member
struct SignalDescObj {
    void init(const char* name, const char* arg);
};

// INFERRED: global SignalDesc object
extern SignalDescObj g_00976164;

// INFERRED: atexit destructor stub for the global descriptor
extern "C" void __cdecl fn_007fdfa0();

extern "C" void fn_007f4b70()
{
    // INFERRED: string literals "Touched" and "part"
    g_00976164.init("Touched", "part");
    atexit(fn_007fdfa0);
}

#include <new>

namespace RBX {
class TextureId {};

namespace Reflection {
// INFERRED: minimal layout; real header unavailable.
class PropDescriptorBase {
public:
    virtual ~PropDescriptorBase() {}
    char pad[0x18 - sizeof(void*)];
};

// INFERRED: member at offset 0x18 owns a heap pointer, freed in its destructor without nulling.
struct OwnedPtr {
    void* p;
    OwnedPtr() : p(0) {}
    ~OwnedPtr() {
        if (p)
            operator delete(p);
    }
};

template<class T, int N>
class BoundProp : public PropDescriptorBase {
public:
    OwnedPtr owned;
};
}

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

// INFERRED: MSVCR90 import (called via indirect [0x802890]); not declared by the headers used here.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is std::vector<T*>::resize(n, val) with MSVC 2008 checked iterators.
// Layout: +0 proxy/container, +0xc _Myfirst, +0x10 _Mylast.
struct VecIter {
    void* proxy;
    int*  ptr;
};

struct PtrVector {
    void* proxy;      // +0
    int   pad[2];     // +4, +8
    int*  first;      // +0xc
    int*  last;       // +0x10
};

extern "C" int __fastcall fn_004c7a90(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
// INFERRED: iterator operator+(ptrdiff_t)
extern "C" VecIter* __fastcall fn_0064a900(VecIter* self, int unusedEdx, VecIter* ret, int n);
// INFERRED: vector::erase(first, last)
extern "C" void __fastcall fn_00445dc0(PtrVector* self, int unusedEdx, VecIter* ret, VecIter f, VecIter l);

extern "C" void __fastcall fn_004c7d20(PtrVector* self, int unusedEdx, unsigned int newSize, int val)
{
    int* first = self->first;
    int* last = self->last;
    unsigned int size = (unsigned int)(last - first);

    if (newSize > size) {
        if (first > last)
            _invalid_parameter_noinfo();
        fn_004c7a90(self, 0, (int)self->proxy, (int)last,
                    (int)(newSize - (unsigned int)(self->last - self->first)), (int)&val);
        return;
    }
    if (newSize < size) {
        if (first > last)
            _invalid_parameter_noinfo();
        void* proxy = self->proxy;
        int* b = self->first;
        if (b > self->last)
            _invalid_parameter_noinfo();
        VecIter it;
        it.proxy = self->proxy;
        it.ptr = b;
        VecIter tmp;
        VecIter* r = fn_0064a900(&it, 0, &tmp, (int)newSize);
        VecIter lastIt;
        lastIt.proxy = proxy;
        lastIt.ptr = last;
        VecIter out;
        fn_00445dc0(self, 0, &out, *r, lastIt);
    }
}
