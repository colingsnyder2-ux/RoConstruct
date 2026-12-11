// =============================================================================
// Stopgap_007fca80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Stopgap_007fca80.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: 007fca80 / 007fcb00 / 007fdfa0 / 007ff8c0 are atexit destructor stubs for global SignalDesc objects:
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
