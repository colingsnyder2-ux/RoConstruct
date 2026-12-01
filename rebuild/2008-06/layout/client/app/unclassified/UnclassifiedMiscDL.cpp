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

// INFERRED: callees are declared with the fn_ convention because no headers were visible.
extern "C" const std::string* fn_004709a0(void);   // G3D::GLCaps::renderer()
extern "C" char __fastcall fn_00470600(void* table, int unusedEdx, const std::string& key); // Table<string,int>::containsKey
extern "C" bool fn_005120b0(const std::string& s, const std::string& prefix); // G3D::beginsWith

// INFERRED: unknown globals: the extension table object and a result flag byte.
extern "C" char g_009336b0[];
extern "C" bool g_0096ee76;

extern "C" void fn_004711a0(void)
{
    const std::string& renderer = *fn_004709a0();

    bool result;
    if (fn_00470600((void*)g_009336b0, 0, std::string("GL_SGIS_generate_mipmap"))) {
        result = fn_005120b0(renderer, std::string("MOBILITY RADEON 90"))
              || fn_005120b0(renderer, std::string("MOBILITY RADEON 57"))
              || fn_005120b0(renderer, std::string("Intel 845G"))
              || fn_005120b0(renderer, std::string("Intel 854G"));
    } else {
        result = false;
    }
    g_0096ee76 = result;
}
