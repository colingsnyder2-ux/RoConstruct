// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
extern "C" void __stdcall sub_0080b1d8(void* base, unsigned stride, unsigned count, void* callback);

void initializeArray() {
    sub_0080b1d8((void*)0xd1f170, 0x84, 10, (void*)0x92b350);
}
