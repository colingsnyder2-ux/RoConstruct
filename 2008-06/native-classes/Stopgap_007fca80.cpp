// STOPGAP: functional rewrite from disassembly, not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: 007fca80 / 007fcb00 / 007fdfa0 / 007ff8c0 are atexit destructor stubs for global SignalDesc objects:
//   destroy the member at +0x18 (fn_004199e0), then reset the object's first word to the base vtable 0x80b730.
// Global declarations mirror the forms the sibling initializers (007f2b50, 004eaae0, 007f4b70, 005e2030) already use.
namespace RBX { class RunService; namespace Reflection {
template<class C, class Sig> class SignalDesc { public: char data[0x40]; };
} }
typedef RBX::Reflection::SignalDesc<RBX::RunService, void(float)> DescendantAddedDesc;
struct SignalDescObj { char data[0x40]; };
struct SignalDescStub { char data[0x40]; };

extern DescendantAddedDesc g_00973e40;
extern "C" char g_00973c38[];
extern SignalDescObj g_00976164;
extern SignalDescStub g_0097a88c;
extern char* g_0080b730;  // INFERRED: base vtable symbol (0x80b730)

extern "C" void __fastcall fn_004199e0(void* member, int edx);

#define RESET(g) do { fn_004199e0((char*)&(g) + 0x18, 0); *(void**)&(g) = &g_0080b730; } while (0)

extern "C" void __cdecl fn_007fca80() { RESET(g_00973e40); }
extern "C" void __cdecl fn_007fcb00() { RESET(g_00973c38[0]); }
extern "C" void __cdecl fn_007fdfa0() { RESET(g_00976164); }
extern "C" void __cdecl fn_007ff8c0() { RESET(g_0097a88c); }
