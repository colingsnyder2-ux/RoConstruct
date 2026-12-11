// =============================================================================
// AutoRecover_00596a50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00596a50.cpp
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

// INFERRED: the disassembly reads two stack arguments and ends in a plain `ret`,
// so this is cdecl (void* dest, const void* src), not the __thiscall the header
// claims. It looks like a placement copy-construct of a list/bind node.
// INFERRED: the node layout is a dword, 4 bytes of padding, then a
// boost::bind storage2 member at +8, plus one trailing dword at storage+0x40.

struct NodeStorage {
    char bytes[0x44];
};

struct BindNode {
    int first;
    int pad;
    NodeStorage storage;
};

// storage2 copy constructor (thiscall: ecx = this, one stack arg)
extern "C" void __fastcall fn_005962d0(NodeStorage* self, int unusedEdx, const NodeStorage* src);

extern "C" void fn_00596a50(BindNode* dest, const BindNode* src)
{
    if (dest) {
        dest->first = src->first;
        fn_005962d0(&dest->storage, 0, &src->storage);
        *(int*)(dest->storage.bytes + 0x40) = *(const int*)(src->storage.bytes + 0x40);
    }
}
