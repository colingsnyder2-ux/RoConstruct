#include <string>
#include <exception>
#include "G3D/BinaryInput.h"
#include "G3D/GImage.h"
#include "G3D/System.h"

// INFERRED: GImage-like object; fields at +4 (data), +8, +0xc (zeroed on reset)
struct ImageLoader;

extern "C" int fn_0050ddc0(const std::string* filename, const unsigned char* data, int length, int a4);
extern "C" int __fastcall fn_005102d0(ImageLoader* self, int unusedEdx, G3D::BinaryInput* in, int fmt);

struct ImageLoader {
    int vtbl;
    void* data;
    int width;
    int height;
    void load(const std::string& filename, int a4);
};

extern "C" void __fastcall fn_00510490(ImageLoader* self, int unusedEdx, const std::string& filename, int a4) {
    self->load(filename, a4);
}

void ImageLoader::load(const std::string& filename, int a4) {
    width = 0;
    height = 0;
    G3D::System::free(data);
    data = 0;

    G3D::BinaryInput input(filename, G3D::G3D_LITTLE_ENDIAN, false);

    if (input.getLength() <= 0) {
        throw G3D::GImage::Error("File not found.", filename);
    }
    if (input.getLength() > 0xFFFFFFFFu) { // INFERRED: "huge file" check on upper length dword
        throw std::exception("Cannot getCArray for a huge file");
    }

    int fmt = fn_0050ddc0(&filename, input.getCArray(), (int)input.getLength(), a4);
    fn_005102d0(this, 0, &input, fmt);
}

#include <stdlib.h>

// INFERRED: checked string iterator (_Mycont at +0, _Ptr at +4); -4 marks an unchecked iterator
struct StrIter {
    const std::string* cont;
    const char* ptr;
};

struct StrAccess : std::string {
    const char* myptr() const { return _Myptr(); }
};

extern "C" StrIter* __fastcall fn_0046f980(StrIter* self, int unusedEdx)
{
    if (self->cont != (const std::string*)-4) {
        if (self->cont == 0)
            _invalid_parameter_noinfo();
        if (!(self->ptr < static_cast<const StrAccess*>(self->cont)->myptr() + self->cont->size()))
            _invalid_parameter_noinfo();
    }
    ++self->ptr;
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
