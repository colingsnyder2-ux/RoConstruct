// INFERRED: the G3D header path is not shown, so only the minimal declaration needed to
// produce the mangled call ?resize@?$Array@PBX@G3D@@QAEXH@Z is given here.
namespace G3D {
    template<class T>
    class Array {
    public:
        void resize(int n);
    };
}

// INFERRED: the target takes `this` as a G3D::Array<const void*> and clears it by resizing to 0.
extern "C" void __fastcall fn_00552810(G3D::Array<const void*>* self, int unusedEdx)
{
    self->resize(0);
}

// INFERRED: layout from offsets only (+0xc input, +0x10 result)
struct Fn552ff0Obj {
    int pad0[3];
    int f0c;
    int f10;
};

extern "C" unsigned char __fastcall fn_00553160(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_005531e0(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_00542500(void* self, int unusedEdx);

extern "C" void __fastcall fn_00552ff0(Fn552ff0Obj* self, int unusedEdx, int a1, int a2)
{
    if (fn_00553160(self, 0, a1)) {
        try {
            self->f10 = fn_005531e0(self, 0, self->f0c, a1, a2);
        } catch (...) {
            fn_00542500(self, 0);
            throw;
        }
    }
}
