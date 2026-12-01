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

// INFERRED: odd cases pass BinaryOutput& both in EDX (thiscall-style register
// argument) and as the stack argument, which makes MSVC emit mov edx,[esp+8] /
// push edx exactly like the original.

extern "C" void __fastcall fn_0050eaf0(void* self, int unusedEdx, void* out);
extern "C" void __fastcall fn_0050ba30(void* self, void* outReg, void* outStack);
extern "C" void __fastcall fn_0050b700(void* self, int unusedEdx, void* out);
extern "C" void __fastcall fn_0050e8a0(void* self, void* outReg, void* outStack);
extern "C" void __fastcall fn_0050aef0(void* self, int unusedEdx, void* out);
extern "C" void __fastcall fn_0050b1a0(void* self, void* outReg, void* outStack);

extern "C" void __fastcall fn_0050f2e0(void* self, int unusedEdx, int format, void* out)
{
    switch (format) {
    case 6:
        fn_0050eaf0(self, unusedEdx, out);
        break;
    case 7:
        fn_0050ba30(self, out, out);
        break;
    case 5:
        fn_0050b700(self, unusedEdx, out);
        break;
    case 0:
        fn_0050e8a0(self, out, out);
        break;
    case 1:
        fn_0050aef0(self, unusedEdx, out);
        break;
    case 2:
        fn_0050b1a0(self, out, out);
        break;
    default:
        break;
    }
}

// INFERRED: no native headers were shown, so G3D is declared minimally here.
// The target is GImage::decode(BinaryInput&, Format). ecx = this is passed
// through unchanged to the decodeXXX callees, so it is a thiscall member
// despite the "stdcall, 2 args" hint.
namespace G3D {

class BinaryInput {
public:
    std::string getFilename() const;
};

class GImage {
public:
    // INFERRED: the order is taken from the jump table at 0x510470.
    enum Format {
        JPEG = 0,
        BMP,
        TGA,
        PCX,
        ICO,
        PNG,
        PPM_ASCII,
        PPM
    };

    class Error {
    public:
        std::string reason;
        std::string filename;
        Error(const std::string& reason, const std::string& filename);
    };

    void decode(BinaryInput& input, Format format);

private:
    void decodeJPEG(BinaryInput& input);
    void decodeBMP(BinaryInput& input);
    void decodeTGA(BinaryInput& input);
    void decodePCX(BinaryInput& input);
    void decodeICO(BinaryInput& input);
    void decodePNG(BinaryInput& input);
    void decodePPMASCII(BinaryInput& input);
    void decodePPM(BinaryInput& input);
};

// INFERRED: 0x50cb40 is unnamed in the disassembly; the callee conventions
// give it as a __thiscall helper taking one stack arg, and it sits in the
// JPEG slot of the jump table. It is the target's own member, so it is
// bridged through the fixed fn_ name.
} // namespace G3D

extern "C" int __fastcall fn_0050cb40(void* self, int unusedEdx, int a1);

namespace G3D {

void GImage::decodeJPEG(BinaryInput& input)
{
    fn_0050cb40(this, 0, (int)&input);
}

void GImage::decode(BinaryInput& input, Format format)
{
    switch (format) {
    case JPEG:
        decodeJPEG(input);
        break;
    case BMP:
        decodeBMP(input);
        break;
    case TGA:
        decodeTGA(input);
        break;
    case PCX:
        decodePCX(input);
        break;
    case ICO:
        decodeICO(input);
        break;
    case PNG:
        decodePNG(input);
        break;
    case PPM_ASCII:
        decodePPMASCII(input);
        break;
    case PPM:
        decodePPM(input);
        break;
    default:
        throw Error(std::string("invalid format"), input.getFilename());
    }
}

} // namespace G3D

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
