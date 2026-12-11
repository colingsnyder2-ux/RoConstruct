// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 2008-06 Players::apply(Settings&) 004995d0 (tail-jmp target of DataModel::getRenderSettings 00578c6f), no afx prelude.
// INFERRED: Settings = G3D::Array<Vector4> (12-byte core, copied by 00496ef0) + two bool flags at +0xc/+0xd; empty inline dtors
// (the original's esp bookkeeping stores come from by-value temps with dtors). 004974f0 is passed as a member function pointer
// (ptr + adj 0 pushed from registers), so Players has multiple inheritance (__multiple_inheritance).
// INFERRED: 00499430 is cdecl, returns a 0x20-byte pair through a hidden pointer; 004984d0 takes that pair by value (ret 0x20).
// INFERRED: the byte at 0x970298 is a TU-static (read-only flag argument); an extern global compiles to different scheduling.
struct Core { unsigned char data[12]; Core(const Core&); };   // G3D::Array<Vector4>
#pragma comment(linker, "/alternatename:??0Core@@QAE@ABU0@@Z=?_copy@?$Array@VVector4@G3D@@@G3D@@AAEXABV12@@Z")
struct Settings : Core { bool first; bool second; ~Settings() {} };
struct Result { unsigned char data[32]; Result(const Result&); ~Result() {} };
struct B1 {}; struct B2 {};
struct __multiple_inheritance Players : B1, B2 {
    void apply(Settings& s);
    void consume(Result r);   // 004984d0 thiscall ret 0x20
    void callback();          // 004974f0 (AutoRecover_004974f0.cpp)
};
#pragma comment(linker, "/alternatename:?consume@Players@@QAEXUResult@@@Z=?run@fn_004984d0_Holder@@QAEXHHPAX0HHHH@Z")
#pragma comment(linker, "/alternatename:?callback@Players@@QAEXXZ=_fn_004974f0@12")
static unsigned char g_00970298;
extern "C" Result __cdecl fn_00499430(void (Players::*cb)(), Players* self, unsigned char flag, Settings arg);
void Players::apply(Settings& s)
{
    s.first = true;
    consume(fn_00499430(&Players::callback, this, g_00970298, s));
}
