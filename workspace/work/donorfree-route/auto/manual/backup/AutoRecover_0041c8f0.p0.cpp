// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

extern "C" int fn_006a0920(int a1);
extern "C" int __fastcall fn_00419010(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_00497740(void* self, int unusedEdx);
// INFERRED: RBX::StringConverter<G3D::CoordinateFrame>::convertToValue, cdecl, one pointer arg
extern "C" bool fn_0060a2f0(void* str);

struct Local_0041c8f0 {
    const void* manager;
    unsigned int reserved;
    void* storage;
};

// INFERRED: guard runs the by-value argument's destructor (shared member at +8)
struct Local_0041c8f0_Guard {
    void* p;
    ~Local_0041c8f0_Guard() { fn_00497740(p, 0); }
};

extern "C" void __fastcall fn_0041c8f0(Local_0041c8f0* self, int unusedEdx,
    int a1, int a2, int a3, int a4, int a5, int a6, int a7,
    int a8, int a9, int a10, int a11, int a12, int a13)
{
    Local_0041c8f0_Guard guard;
    guard.p = &a3;
    self->manager = 0;
    if (!fn_0060a2f0(&a1)) {
        int p = fn_006a0920(0x30);
        fn_00419010((void*)p, 0, (int)&a1, 0);
        self->storage = (void*)p;
        self->manager = (const void*)0x0080ee30;
    } else {
        self->manager = 0;
    }
}
