// native-flags: /O2 /GS /EHsc /MD
// INFERRED: GImage::encode's switch is reached with `this` still in ECX; each
// named callee is a const member taking BinaryOutput& on the stack.

extern "C" void __fastcall fn_0050eaf0(void* self, int unusedEdx, void* out);
extern "C" void __fastcall fn_0050ba30(void* self, int unusedEdx, void* out);
extern "C" void __fastcall fn_0050b700(void* self, int unusedEdx, void* out);
extern "C" void __fastcall fn_0050e8a0(void* self, int unusedEdx, void* out);
extern "C" void __fastcall fn_0050aef0(void* self, int unusedEdx, void* out);
extern "C" void __fastcall fn_0050b1a0(void* self, int unusedEdx, void* out);

extern "C" void __fastcall fn_0050f2e0(void* self, int unusedEdx, int format, void* out)
{
    switch (format) {
    case 6:
        fn_0050eaf0(self, unusedEdx, out);
        break;
    case 7:
        fn_0050ba30(self, unusedEdx, out);
        break;
    case 5:
        fn_0050b700(self, unusedEdx, out);
        break;
    case 0:
        fn_0050e8a0(self, unusedEdx, out);
        break;
    case 1:
        fn_0050aef0(self, unusedEdx, out);
        break;
    case 2:
        fn_0050b1a0(self, unusedEdx, out);
        break;
    default:
        break;
    }
}
