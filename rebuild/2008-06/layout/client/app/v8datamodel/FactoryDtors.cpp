// =============================================================================
// FactoryDtors.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/FactoryDtors.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: each original (disassembly + RTTI of the stored vtable) re-stores ~10 vtable pointers of FactoryProduct<X,Base,...>
namespace RBX { struct Instance { virtual ~Instance(); }; }
static __forceinline void kill_instance(void* self) { ((RBX::Instance*)self)->RBX::Instance::~Instance(); }

extern "C" void __fastcall fn_0040a0e0(void* self, int edx) { kill_instance(self); }
extern "C" void __fastcall fn_005bf0d0(void* self, int edx) { kill_instance(self); }
extern "C" void __fastcall fn_005d1cb0(void* self) { kill_instance(self); }
extern "C" void __fastcall fn_005d3bc0(void* self) { kill_instance(self); }
extern "C" void __fastcall fn_0062ba70(void* self) { kill_instance(self); }
extern "C" void __fastcall fn_00563b40(void* self, int edx) { kill_instance(self); }

struct Local_004a9d00 { void fn_004a9b70(); };
void Local_004a9d00::fn_004a9b70() { kill_instance(this); }
struct Local_005640a0 { void fn_00563b40(); };
void Local_005640a0::fn_00563b40() { kill_instance(this); }

#pragma comment(linker, "/alternatename:_fn_0040a0e0=@fn_0040a0e0@8")
#pragma comment(linker, "/alternatename:_fn_005bf0d0=@fn_005bf0d0@8")
