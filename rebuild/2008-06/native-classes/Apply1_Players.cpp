// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 Players::apply(Settings&) 004995d0; identity: tail-jmp from DataModel::getRenderSettings 00578c6f.
// INFERRED: Array<Vector4> modeled as 16-byte class (+0xc/+0xd flag bytes, same as Settings in 00578c20);
// copy ctor = extern 00496ef0 then flag copy; passed by value to 004984d0 (thiscall ret 0x20).
struct Arr16;
void __fastcall fn_00496ef0(Arr16* dst, int, const Arr16* src); // 00496ef0 (thiscall, 1 arg)
struct Arr16 {
    int a, b, c; unsigned char f0, f1, pad[2];
    Arr16() {}
    Arr16(const Arr16& o) { fn_00496ef0(this, 0, &o); f0 = o.f0; f1 = o.f1; }
};
struct Settings { Arr16 arr; };
extern unsigned char g_00970298; // INFERRED: unknown global byte (0x970298)
struct Players {
    void apply(Settings& s);
    void fn_004984d0(Arr16 a, Arr16 b);   // 004984d0 thiscall ret 0x20
};
void __stdcall fn_004974f0(void* obj, int ref, void* target); // 004974f0
Arr16 __cdecl fn_00499430(void* cb, int a, void* self, int flag); // 00499430 (hidden-ptr return)
void Players::apply(Settings& s)
{
    s.arr.f0 = 1;
    fn_004984d0(fn_00499430((void*)fn_004974f0, 0, this, g_00970298), s.arr);
}
