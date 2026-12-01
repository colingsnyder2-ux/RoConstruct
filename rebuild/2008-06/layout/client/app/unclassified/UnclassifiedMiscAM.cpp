#include <string>
#include <stdlib.h>

namespace G3D {
namespace _internal {
void _releaseInputGrab_();
void _restoreInputGrab_();
}

// INFERRED: local declaration of the GLCaps static bug checks; real header not available.
class GLCaps {
public:
    static void checkBug_cubeMapBugs();
    static void checkBug_redBlueMipmapSwap();
    static void checkBug_slowVBO();
};
}

extern "C" int fn_004711a0(void);

// INFERRED: 0x94278c is the G3D assertion hook function pointer; 0x96ee64 is GLCaps::_loadedExtensions;
// 0x96ef41 is the static ignoreAlways flag of the alwaysAssertM; 0x96ee66 is the checkAllBugs "initialized" flag.
extern "C" bool (*fn_var_assertionHook)(const char* expression, const std::string& message,
                                        const char* filename, int line, bool* ignoreAlways,
                                        bool useGuiPrompt);
extern "C" bool fn_var_loadedExtensions;
extern "C" bool fn_var_ignoreAlways;
extern "C" bool fn_var_bugsInitialized;

extern "C" void fn_00471590(void) {
    if (fn_var_bugsInitialized) {
        return;
    }
    fn_var_bugsInitialized = true;

    if (!fn_var_ignoreAlways && !fn_var_loadedExtensions) {
        G3D::_internal::_releaseInputGrab_();
        if (fn_var_assertionHook) {
            if (fn_var_assertionHook("_loadedExtensions",
                                     std::string("Cannot check for OpenGL bugs before extensions are loaded."),
                                     ".\\glg3dcpp\\GLCaps.cpp", 0x21c, &fn_var_ignoreAlways, true)) {
                exit(-1);
            }
        }
        G3D::_internal::_restoreInputGrab_();
    }

    G3D::GLCaps::checkBug_cubeMapBugs();
    G3D::GLCaps::checkBug_redBlueMipmapSwap();
    fn_004711a0();
    G3D::GLCaps::checkBug_slowVBO();
}

// INFERRED: no native headers were shown, so the minimal class layout below is
// a local reconstruction. The real hierarchy has several interface bases,
// which is where the extra vtable stores at +0x10..+0x170 come from.

namespace RBX {

extern const char* const sGlobalSettings;
extern const char* const sInstance;

namespace Reflection {
    class DescribedBase;
    class ClassDescriptor;
}

class Instance;
class GlobalSettings;

// INFERRED: Instance-level base that holds the class descriptor pointer at +0x1c.
class ServiceProvider {
public:
    virtual ~ServiceProvider() {}
    int pad04[3];
    void* iface10;
    void* iface14;
    int pad18;
    const Reflection::ClassDescriptor* descriptor; // +0x1c
};

template<class T, const char* const* Name>
class NonFactoryProduct : public T {
public:
    NonFactoryProduct();
};

template<class T, const char* const* Name>
class Described {
public:
    static const Reflection::ClassDescriptor& classDescriptor();
};

template<class T, class Base, const char* const* Name>
class DescribedNonCreatable : public NonFactoryProduct<Base, Name> {
public:
    DescribedNonCreatable();
};

// INFERRED: the descriptor stored is Described<Instance,&sInstance>::classDescriptor()
template<class T, class Base, const char* const* Name>
DescribedNonCreatable<T, Base, Name>::DescribedNonCreatable()
    : NonFactoryProduct<Base, Name>()
{
    this->descriptor = &Described<Instance, &sInstance>::classDescriptor();
}

// explicit instantiation of the target constructor
template class DescribedNonCreatable<GlobalSettings, ServiceProvider, &sGlobalSettings>;

} // namespace RBX

#include <new>

namespace G3D {
class System {
public:
    static void* alignedMalloc(unsigned int bytes, unsigned int alignment);
    static void alignedFree(void* ptr);
};

// INFERRED: layout of G3D::Array<Vector4> (data, num, numAllocated), from [this+0/4/8] accesses
class Vector4 {
public:
    float x, y, z, w;
    Vector4(const Vector4& v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
};

class Vector4Array {
public:
    Vector4* data;
    int num;
    int numAllocated;

    // INFERRED: G3D Array::realloc(oldNum): copy min(oldNum, numAllocated) elements, free old buffer
    void realloc(int oldNum);
};

void Vector4Array::realloc(int oldNum)
{
    Vector4* oldData = data;
    data = (Vector4*)System::alignedMalloc(numAllocated * sizeof(Vector4), 16);

    int n = (oldNum < numAllocated) ? oldNum : numAllocated;
    for (int i = 0; i < n; ++i) {
        ::new (data + i) Vector4(oldData[i]);
    }

    System::alignedFree(oldData);
}
}

extern "C" void __fastcall fn_00489aa0(G3D::Vector4Array* self, int unusedEdx, int oldNum)
{
    self->realloc(oldNum);
}

// INFERRED: static-destructor for BoundProp<TextureId,1> Sky::prop_SkyRt; the
// dtor frees an owned pointer (operator delete) and resets the vtable.
// Real class header not available, so a minimal local analog is used.
namespace RBX {
namespace Reflection {
struct PropVTable {};
extern PropVTable g_vtbl_80b730; // INFERRED: base-class vtable at 0x80b730
template <class T, int N>
struct BoundProp {
    void* vtbl;   // 0x97c094
    char pad[0x14]; // INFERRED: padding up to the owned pointer
    void* owned;  // 0x97c0ac
    ~BoundProp() {
        if (owned)
            ::operator delete(owned);
        vtbl = &g_vtbl_80b730;
    }
};
}
struct TextureId {};
struct Sky {
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

// INFERRED: static BoundProp<TextureId,1> RBX::Sky::prop_SkyRt atexit destructor.
// Frees heap pointer at 0x97c818 (operator delete), then stores vtable 0x80b730 at 0x97c800.
extern "C" void __cdecl fn_006a067a(void* p);

struct BoundPropTextureIdSkyRt {
    void* vtable;
    char pad[0x18 - 4];
    void* heapPtr;
};

extern "C" BoundPropTextureIdSkyRt g_0097c800;
extern "C" char g_0080b730[];

extern "C" void fn_008005b0(void)
{
    if (g_0097c800.heapPtr)
        fn_006a067a(g_0097c800.heapPtr);
    g_0097c800.vtable = g_0080b730;
}
