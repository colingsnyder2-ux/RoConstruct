// =============================================================================
// AutoRecover_0053f160.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0053f160.cpp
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

// INFERRED: no class headers were available. This is the scalar body of a
// SceneManager-derived destructor. It sets the vtable, destroys three members
// in reverse order (offsets 0x48, 0x28, 0x08), then runs the base destructor.
// The disassembly shows the SEH unwind-state writes (2, 1, 0, -1), but plain
// C helpers cannot generate those, so they are not reproduced here.

struct SceneManagerDerived {
    void** vtable;   // +0x00
    // members live at +0x08, +0x28 and +0x48; accessed by offset below
};

// INFERRED: the derived class's vtable, referenced as an unknown global symbol.
extern "C" void* g_0082ced0[];

extern "C" void __fastcall fn_00540350(void* self, int unusedEdx); // Triangle dtor (ConvexHull3<float>)
extern "C" void __fastcall fn_00540330(void* self, int unusedEdx); // Triangle dtor (ConvexHull3<float>)
extern "C" void __fastcall fn_004d6f50(void* self, int unusedEdx); // RBX::RenderBase::SceneManager::~SceneManager

extern "C" void __fastcall fn_0053f160(SceneManagerDerived* self, int unusedEdx)
{
    self->vtable = g_0082ced0;
    fn_00540350(reinterpret_cast<char*>(self) + 0x48, 0);
    fn_00540350(reinterpret_cast<char*>(self) + 0x28, 0);
    fn_00540330(reinterpret_cast<char*>(self) + 0x08, 0);
    fn_004d6f50(self, 0);
}
