// =============================================================================
// AutoRecover_007f1c00.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f1c00.cpp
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

// INFERRED: the constructor is a plain thiscall member with no EH, so declare it
namespace RBX
{
class RunService;
namespace Reflection
{
template<class C, class Sig>
struct SignalDesc {
    SignalDesc(const char* name, const char* arg);
};
}
}

typedef RBX::Reflection::SignalDesc<RBX::RunService, void(float)> Desc;

extern Desc g_00970c7c;
extern "C" void fn_007fbae0(void);
extern "C" int atexit(void (__cdecl *)(void));

extern "C" void fn_007f1c00()
{
    // INFERRED: constructs the global in place
    g_00970c7c.Desc::SignalDesc("ConnectionRejected", "peer");
    atexit(fn_007fbae0);
}
