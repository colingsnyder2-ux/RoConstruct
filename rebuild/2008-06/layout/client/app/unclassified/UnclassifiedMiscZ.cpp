// INFERRED: layout of the BoundProp object as seen by the atexit destructor:
// vtable at +0x00, a heap-owned pointer at +0x18.
struct BoundPropLayout {
    void* vtable;
    int pad[5];
    void* owned;
};

extern "C" BoundPropLayout g_00977734;
// INFERRED: base-class vtable symbol written back during destruction
extern "C" void* g_0080b730[];

extern "C" void __cdecl fn_007fe600(void)
{
    // INFERRED: the dynamic atexit destructor deletes the owned member, then resets the vtable
    void* p = g_00977734.owned;
    if (p) {
        ::operator delete(p);
    }
    g_00977734.vtable = (void*)g_0080b730;
}

#include <string>
#include <exception>

// INFERRED: minimal libjpeg 6b decompress struct layout; only fields this function touches.
struct jpeg_decompress_struct_min {
    struct Err { void* pad[2]; } *err;   // +0x00
    struct Mem { void* a; void* b; unsigned char** (__cdecl *alloc_sarray)(void*, int, unsigned, unsigned); } *mem; // +0x04
    char pad0[0x58 - 8];
    unsigned output_height_dummy;         // +0x58 (image_height region)
    char pad1[0x68 - 0x5C];
    unsigned output_width;                // +0x68
    unsigned output_height;               // +0x6c
    unsigned output_components;           // +0x70 (placeholder)
    char pad2[0x1b0 - 0x74];
};

struct GImageMin { int vtbl_pad; unsigned char* _byte; int width; int height; int channels; };
struct BinaryInputMin;

extern "C" void* __cdecl fn_0051eb40(void* err);
extern "C" void  __cdecl fn_0051e280(void* cinfo, int version, int size);
extern "C" void  __cdecl fn_0050ad20(void* cinfo, unsigned char* data, int len);
extern "C" int   __cdecl fn_0051e700(void* cinfo, int require_image);
extern "C" int   __cdecl fn_0051e8f0(void* cinfo);
extern "C" void* __cdecl fn_00508530(unsigned size);
extern "C" unsigned __cdecl fn_0051e850(void* cinfo, unsigned char** rows, unsigned n);
extern "C" int   __cdecl fn_0051e630(void* cinfo);
extern "C" int   __cdecl fn_0051e380(int a1);
extern "C" std::string* __fastcall fn_0050aa30(BinaryInputMin* self, int unusedEdx, std::string* out);
extern "C" void  __fastcall fn_004728b0(void* self, int unusedEdx, const std::string* a, const std::string* b);

extern "C" void __fastcall fn_0050cb40(GImageMin* self, int unusedEdx, BinaryInputMin* input)
{
    // INFERRED: this is GImage::decodeJPEG; BinaryInput layout (length +0x34/+0x38, data +0x40) from disassembly.
    char* in = (char*)input;
    jpeg_decompress_struct_min cinfo;
    char errmgr[0x80];
    int row = 0;

    self->channels = 3;
    cinfo.err = (jpeg_decompress_struct_min::Err*)fn_0051eb40(errmgr);
    fn_0051e280(&cinfo, 62, 0x1b0);

    unsigned hi = *(unsigned*)(in + 0x34);
    int len = *(int*)(in + 0x38);
    if (hi != 0) {
        throw std::exception("Cannot getCArray for a huge file");
    }
    fn_0050ad20(&cinfo, *(unsigned char**)(in + 0x40), len);
    fn_0051e700(&cinfo, 1);
    fn_0051e8f0(&cinfo);

    self->width = cinfo.output_width;
    self->height = cinfo.output_height;
    self->_byte = (unsigned char*)fn_00508530(cinfo.output_height * cinfo.output_width * 3);

    int rowStride = cinfo.output_components * cinfo.output_height;
    unsigned char** buffer = cinfo.mem->alloc_sarray(&cinfo, 1, rowStride, 1);

    while (cinfo.output_width < cinfo.output_height) {
        switch (cinfo.output_components) {
        case 1: {
            fn_0051e850(&cinfo, buffer, 1);
            unsigned char* d = self->_byte + row * 3;
            unsigned char* e = d + self->width * 3;
            unsigned char* s = buffer[0];
            for (; d < e; d += 3, ++s) { d[0] = *s; d[1] = *s; d[2] = *s; }
            break;
        }
        case 3: {
            unsigned char* rows[1] = { self->_byte + row };
            fn_0051e850(&cinfo, rows, 1);
            break;
        }
        case 4: {
            fn_0051e850(&cinfo, buffer, 1);
            unsigned char* d = self->_byte + row * 3;
            unsigned char* e = d + self->width * 3;
            unsigned char* s = buffer[0];
            for (; d < e; d += 3, s += 4) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }
            break;
        }
        default: {
            std::string msg("Unexpected number6 of channels.");
            std::string fname;
            fn_0050aa30(input, 0, &fname);
            char err[0x40];
            fn_004728b0(err, 0, &msg, &fname);
            throw err;
        }
        }
        row += rowStride;
    }

    fn_0051e630(&cinfo);
    fn_0051e380((int)&cinfo);
}

// INFERRED: layout from the disassembly; [+4] is a 32-bit element buffer and [+8] is the row stride.
struct Grid2D {
    int pad0;
    int* data;
    int stride;
};

extern "C" void fn_0050d3a0(Grid2D* g, int x, int y, int value)
{
    g->data[g->stride * y + x] = value;
}

// INFERRED: color lerp, out[i] = (int)(a[i]*(1-t)) + b[i]*t per byte; signature from stack usage.
extern "C" void fn_0050d3c0(unsigned char* out, unsigned int a, unsigned int b, float t)
{
    float s = 1.0f - t;
    out[0] = (unsigned char)((float)(int)((a & 0xff) * s) + (b & 0xff) * t);
    out[1] = (unsigned char)((float)(int)(((a >> 8) & 0xff) * s) + ((b >> 8) & 0xff) * t);
    out[2] = (unsigned char)((float)(int)(((a >> 16) & 0xff) * s) + ((b >> 16) & 0xff) * t);
    out[3] = (unsigned char)((float)(int)((a >> 24) * s) + (b >> 24) * t);
}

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
