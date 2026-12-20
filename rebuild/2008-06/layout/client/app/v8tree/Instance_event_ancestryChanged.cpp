// =============================================================================
// Instance_event_ancestryChanged.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/Instance_event_ancestryChanged.cpp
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

// INFERRED: headers unavailable, so the types are declared locally.
// The constructor at 0x559b10 is declared as an extern "C" __fastcall helper.
// The atexit destructor stub is at 0x7fcb00.

namespace boost { template<class T> class shared_ptr; }

namespace RBX
{
class Instance;
namespace Reflection
{
template<class C, class Sig> class SignalDesc {
public:
    char data[64]; // INFERRED: size unknown
};
}
}

extern "C" void fn_007fcb00(void);
extern "C" void __fastcall fn_00559b10(void* self, int unusedEdx, const char* name, const char* arg);
extern "C" int __cdecl atexit(void (__cdecl *)(void));

namespace RBX
{
class Instance {
public:
    static Reflection::SignalDesc<Instance, void (boost::shared_ptr<Instance>)> event_ancestryChanged;
};
}

// Not a named function in source; this is the dynamic initializer.
// INFERRED: the target symbol is compiler-generated; the original name is used by linker only.
void __cdecl dynamic_initializer_event_ancestryChanged()
{
    fn_00559b10(&RBX::Instance::event_ancestryChanged, 0, "AncestryChanged", "child");
    atexit(fn_007fcb00);
}
