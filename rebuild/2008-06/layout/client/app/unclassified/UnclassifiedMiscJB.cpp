// =============================================================================
// AutoRecover_00540d60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540d60.cpp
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

// INFERRED: this looks like std::set<int>::clear() / _Tree::clear():
//   _Erase(_Root()); _Root() = _Myhead; _Mysize = 0; _Lmost() = _Myhead; _Rmost() = _Myhead;
// The class has no known name, so a minimal layout is declared here.
struct TreeSetInt {
    char pad[0x18];
    void* myhead;   // +0x18
    unsigned mysize; // +0x1c
};

// INFERRED: _Parent()/_Root() accessor, returns a reference to the root node pointer.
// Declared with 0 stack args to match the disassembly (no pushes before the call).
extern "C" void** __fastcall fn_005423f0(void* self, int unusedEdx);
// INFERRED: _Erase(node)
extern "C" int __fastcall fn_00541ef0(void* self, int unusedEdx, void* node);
// INFERRED: _Lmost() (mangled in the original as std::_Tree<...>::_Lmost)
extern "C" void** __fastcall fn_005508e0(void* self, int unusedEdx);
// INFERRED: _Rmost()
extern "C" void** __fastcall fn_0054cec0(void* self, int unusedEdx);

extern "C" void __fastcall fn_00540d60(TreeSetInt* self, int unusedEdx)
{
    fn_00541ef0(self, 0, *fn_005423f0(self, 0));
    *fn_005423f0(self, 0) = self->myhead;
    self->mysize = 0;
    *fn_005508e0(self, 0) = self->myhead;
    *fn_0054cec0(self, 0) = self->myhead;
}
