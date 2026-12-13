#include <string>

// INFERRED: G3D GImage::resolveFormat; enum values from return constants.
// Arg order inferred from stack offsets (arg3 unused, length is arg5).
extern std::string toUpper_G3D(const std::string& s);
extern "C" int fn_0050d600(const std::string* ext); // GImage::stringToFormat
extern "C" int fn_0051dbf0(const unsigned char* sig, int start, int num); // png_sig_cmp

extern "C" int fn_0050ddc0(const std::string* filename, const unsigned char* data,
                           int unused, int maybeFormat, int length)
{
    if (maybeFormat != 8)
        return maybeFormat;

    std::string ext;
    int size = (int)filename->size();
    if (size >= 5) {
        int n = size - 1;
        if (n < 5) n = 5;
        for (int i = 1; i <= n; ++i) {
            if ((*filename)[size - i] == '.') {
                ext = toUpper_G3D(filename->substr(size - i + 1));
                break;
            }
        }
    }

    if (ext == "PPM" && length > 3) {
        if (data[0] == 'P' && data[1] == '6')
            return 7;
        return 6;
    }

    int f = fn_0050d600(&ext);
    if (f != 8 && f != 9)
        return f;

    if (length > 3 && data[0] == 'P') {
        if (data[1] == '3' || data[1] == '2' || data[1] == '1')
            return 6;
        if (data[1] == '6')
            return 7;
    }
    if (length > 8 && fn_0051dbf0(data, 0, 8) == 0)
        return 5;
    if (length > 0 && data[0] == 'B')
        return 1;
    if (length > 10 && length > 11 && data[0] == 0xff && data[1] == 0xd8 && data[2] == 0xff)
        return 0;
    if (length > 0x28 && memcmp(data + length - 0x12, "TRUEVISION-XFILE", 16) == 0)
        return 2;
    if (length > 4 && data[0] == 0 && data[1] == 0 && data[2] == 0 && data[3] == 1)
        return 4;
    if (length > 0 && data[0] == 10)
        return 3;
    return 9;
}

// INFERRED: no GImage header was provided, so GImage is forward-declared and the
// private GImage::_copy is reached through the fn_0050e1b0 extern.
// INFERRED: the target looks like GImage::operator=(const GImage&), i.e. { _copy(other); return *this; }.
namespace G3D {
class GImage;
}

// ?_copy@GImage@G3D@@AAEXABV12@@Z
extern "C" void __fastcall fn_0050e1b0(G3D::GImage* self, int unusedEdx, const G3D::GImage& other);

extern "C" G3D::GImage* __fastcall fn_0050e260(G3D::GImage* self, int unusedEdx, const G3D::GImage& other)
{
    fn_0050e1b0(self, 0, other);
    return self;
}

// INFERRED: global G3D::Table<std::string,int> instance at 0x9336b0; symbol name is a placeholder.
extern "C" char dat_009336b0[];

// G3D::Table<std::string,int>::containsKey (__thiscall, one stack arg, callee pops)
extern "C" bool __fastcall fn_00470600(void* self, int unusedEdx, const void* key);

extern "C" bool fn_00471060(const void* key)
{
    return fn_00470600(dat_009336b0, 0, key);
}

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
