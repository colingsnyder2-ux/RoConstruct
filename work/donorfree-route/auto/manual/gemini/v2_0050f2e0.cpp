// native-flags: /O2 /GS /EHsc /MD
// INFERRED: GImage::encode's switch is reached with `this` still in ECX; the
// odd-numbered cases use a stdcall-style helper (EAX kept live across the call).

extern "C" void __fastcall fn_0050eaf0(void* self, int unusedEdx, void* out);
extern "C" void __stdcall fn_0050ba30(void* out);
extern "C" void __fastcall fn_0050b700(void* self, int unusedEdx, void* out);
extern "C" void __stdcall fn_0050e8a0(void* out);
extern "C" void __fastcall fn_0050aef0(void* self, int unusedEdx, void* out);
extern "C" void __stdcall fn_0050b1a0(void* out);

extern "C" void __fastcall fn_0050f2e0(void* self, int unusedEdx, int format, void* out)
{
    switch (format) {
    case 6:
        fn_0050eaf0(self, unusedEdx, out);
        break;
    case 7:
        fn_0050ba30(out);
        break;
    case 5:
        fn_0050b700(self, unusedEdx, out);
        break;
    case 0:
        fn_0050e8a0(out);
        break;
    case 1:
        fn_0050aef0(self, unusedEdx, out);
        break;
    case 2:
        fn_0050b1a0(out);
        break;
    default:
        break;
    }
}
