// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: layout from the disassembly. Members at 0x0 (base, filled by fn_0054bf50),
// 0xc list, 0x18 (fn_0054bfe0), 0x24 list, 0x30 HuffmanEncodingTree.
struct Fn54A9F0Obj;

extern "C" int __fastcall fn_0054bf50(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);
extern "C" int __fastcall fn_0054bfe0(void* self, int unusedEdx);
extern "C" void __fastcall fn_00481520(void* self, int unusedEdx);
extern "C" void __fastcall fn_004f0810(void* self, int unusedEdx);

extern "C" Fn54A9F0Obj* __fastcall fn_0054a9f0(Fn54A9F0Obj* self, int unusedEdx)
{
    char* p = (char*)self;
    // INFERRED: disassembly pushes no stack args to fn_0054bf50 here; the callee
    // reads them as garbage, so pass zeros to keep the call shape.
    fn_0054bf50(p, 0, 0, 0, 0, 0, 0, 0);
    fn_00481520(p + 0xc, 0);
    fn_0054bfe0(p + 0x18, 0);
    fn_00481520(p + 0x24, 0);
    fn_004f0810(p + 0x30, 0);
    return self;
}

// INFERRED: no headers were available, so the callee declarations below are
// local and written to produce the same mangled names as the originals.
namespace Wml {
    template <class Real>
    class ConvexHull3 {
    public:
        int GetType() const;
    };
}

namespace G3D {
    int iClamp(int val, int low, int hi);
}

// INFERRED: the owning class is unknown; the sub-object at +0xc is used as the hull.
struct FnObj_0054aca0 {
    char pad[0xc];
    Wml::ConvexHull3<float> hull;
};

extern "C" int __fastcall fn_0054aca0(FnObj_0054aca0* self, int unusedEdx, double x)
{
    // clamp((int)(GetType() * x), 0, GetType() - 1)
    int hi = self->hull.GetType() - 1;
    int n = self->hull.GetType();
    int v = (int)((double)n * x);
    return G3D::iClamp(v, 0, hi);
}
