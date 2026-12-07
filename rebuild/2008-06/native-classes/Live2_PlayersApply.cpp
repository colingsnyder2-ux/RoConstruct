// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 2008-06 Players::apply(Settings&) 004995d0 (tail-jmp target of DataModel::getRenderSettings 00578c6f), no afx prelude.
// INFERRED: Array<Vector4> modeled as a 16-byte class (+0xc/+0xd flag bytes); copy = 00496ef0 then flag copy; ~Arr16 is the
// G3D::Array dtor (by-value temps are torn down by the callee, ret 0x20).
// INFERRED: 00499430 is cdecl, returns a 0x20-byte pair of Arrays through a hidden pointer, takes the Array by value last
// (the 0x24 cleanup after the call = 5 dwords + the 0x10 Array copy above them); 004984d0 takes that pair by value (ret 0x20).
// Remaining diff vs the original (78-82%): the original interleaves the flag-byte copies with the argument pushes
// (movzx edx,[970298] before them) and keeps the 0x4974f0 pair in registers; compiler scheduling not reproduced.
struct Arr16 {
    int a, b, c; unsigned char f0, f1, pad[2];
    Arr16() {}
    ~Arr16();
    void _copy(const Arr16& src);   // 00496ef0 G3D::Array<Vector4>::_copy (thiscall)
    Arr16(const Arr16& o) { _copy(o); f0 = o.f0; f1 = o.f1; }
};
#pragma comment(linker, "/alternatename:?_copy@Arr16@@QAEXABU1@@Z=?_copy@?$Array@VVector4@G3D@@@G3D@@AAEXABV12@@Z")
struct Arr16Raw { int a, b, c; unsigned char f0, f1, pad[2]; };   // INFERRED: trivially copyable (the pair is passed through in place)
struct Pair16 { Arr16Raw first, second; Pair16() {} Pair16(const Pair16& o) : first(o.first), second(o.second) {} };
struct Settings { Arr16 arr; };
extern "C" unsigned char g_00970298; // INFERRED: unknown global byte (0x970298)
struct Players {
    void apply(Settings& s);
    void consume(Pair16 p);   // 004984d0 thiscall ret 0x20
};
#pragma comment(linker, "/alternatename:?consume@Players@@QAEXUPair16@@@Z=?run@fn_004984d0_Holder@@QAEXHHPAX0HHHH@Z")
extern "C" void __stdcall fn_004974f0(void*, void*, void*);   // 004974f0 (AutoRecover_004974f0.cpp; address only here)
typedef void (__stdcall *Callback)(void*, void*, void*);
extern "C" Pair16 __cdecl fn_00499430(Callback cb, void* a, Players* self, int flag, Arr16 arr);
void Players::apply(Settings& s)
{
    s.arr.f0 = 1;
    consume(fn_00499430(fn_004974f0, 0, this, g_00970298, s.arr));
}
