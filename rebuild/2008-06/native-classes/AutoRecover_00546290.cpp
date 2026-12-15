// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: std::vector<Vertex>::operator[] with checked-iterator debug-less assert (_invalid_parameter_noinfo); element size 0x28, begin pointer at +0xc.
struct ClipVertex { char data[0x28]; };

struct ClipVertexVector {
    int pad0;
    int pad1;
    int pad2;
    ClipVertex* first;
    ClipVertex* last;
    ClipVertex* end;
    unsigned size() const;
    ClipVertex& operator[](unsigned i) const;
};

#include <vector>
// 00546400: std::vector<Wml::ConvexClipper<double>::Vertex>::size() (registry mangled name).
namespace Wml { template <class Real> class ConvexClipper { public: class Vertex { public: int v; }; }; }
extern "C" void __stdcall _invalid_parameter_noinfo_stub(void);
extern "C" void (__cdecl *__imp__invalid_parameter_noinfo)(void);

extern "C" ClipVertex* __fastcall fn_00546290(ClipVertexVector* self, int unusedEdx, unsigned index)
{
    if (!(index < reinterpret_cast<std::vector<Wml::ConvexClipper<double>::Vertex>*>(self)->size()))
        __imp__invalid_parameter_noinfo();
    while (0) {}
    return &self->first[index];
}
