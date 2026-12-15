// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: vector-like container erase(); layout and arg types from disassembly only.
struct Obj40710 {
    int pad[4];
    char* last; // +0x10
};

#include <memory>
namespace Wml { template <class Real> class ConvexClipper { public: class Vertex { public: int v; }; }; }
// 00545e60: stdext::unchecked_copy<ConvexClipper<float>::Vertex*, ConvexClipper<float>::Vertex*>
// (registry mangling).
extern "C" int __fastcall fn_005414a0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_00541360(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" int __fastcall fn_00540710(Obj40710* self, int unusedEdx, int a1, int a2, int a3)
{
    stdext::unchecked_copy(reinterpret_cast<Wml::ConvexClipper<float>::Vertex*>((char*)a3 + 4),
                       reinterpret_cast<Wml::ConvexClipper<float>::Vertex*>(self->last),
                       reinterpret_cast<Wml::ConvexClipper<float>::Vertex*>((char*)a3)); // 00545e60
    fn_005414a0(self, 0, (int)(self->last - 4), (int)self->last);
    self->last = self->last - 4;
    fn_00541360(self, 0, a1, a2, a3);
    return a1;
}
