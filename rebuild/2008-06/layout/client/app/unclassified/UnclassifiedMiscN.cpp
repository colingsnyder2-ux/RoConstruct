// =============================================================================
// AutoRecover_00564944.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00564944.cpp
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

// INFERRED: 0x564944 is not a real function entry. It starts with a stray "ret" and

extern "C" void __fastcall fn_004077d0(void* vecStrings, int unusedEdx);   // vector<std::string>::_Tidy
extern "C" void __fastcall fn_00553d80(void* tree, int unusedEdx);         // map<BrickColor::Number, Color4uint8> tree dtor
extern "C" void __fastcall fn_0056c080(void* self, int unusedEdx);         // Reflection::EnumDescriptor::~EnumDescriptor

extern "C" void fn_00564944(char* self)
{
    // INFERRED: the first "je" tests the pointer at +0xac before freeing it.
    void* e0 = *(void**)(self + 0xac);
    if (e0)
        ::operator delete(e0);
    void* p0 = *(void**)(self + 0xa0);
    *(void**)(self + 0xac) = 0;
    *(void**)(self + 0xb0) = 0;
    *(void**)(self + 0xb4) = 0;
    ::operator delete(p0);

    // vector<std::string> at +0x88
    fn_004077d0(self + 0x88, 0);
    ::operator delete(*(void**)(self + 0x88));

    // buffer at +0x7c (freed only if non-null), then buffer at +0x70
    void* p1 = *(void**)(self + 0x7c);
    if (p1)
        ::operator delete(p1);
    void* p2 = *(void**)(self + 0x70);
    *(void**)(self + 0x7c) = 0;
    *(void**)(self + 0x80) = 0;
    *(void**)(self + 0x84) = 0;
    ::operator delete(p2);

    // two map trees
    fn_00553d80(self + 0x50, 0);
    fn_00553d80(self + 0x30, 0);

    // base class destructor
    fn_0056c080(self, 0);
}
