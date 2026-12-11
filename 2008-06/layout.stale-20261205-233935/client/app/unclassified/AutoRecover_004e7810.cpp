// =============================================================================
// AutoRecover_004e7810.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e7810.cpp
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

namespace G3D
{
class System {
public:
    static void* alignedMalloc(unsigned int bytes, unsigned int alignment);
    static void memset(void* dst, unsigned char value, unsigned int numBytes);
};
}

// INFERRED: layout from the disassembly offsets; +0 is untouched by this function.
struct Table4E7810 {
    int field0;
    int field4;
    void** buckets;
    int count;
};

// Callee only reads ecx; a single fastcall arg avoids the dummy edx zeroing.
extern "C" void* __fastcall fn_004e6eb0(void* self);

extern "C" void __fastcall fn_004e7810(Table4E7810* self, int unusedEdx, Table4E7810* other)
{
    self->field4 = other->field4;
    self->count = other->count;
    self->buckets = (void**)G3D::System::alignedMalloc(self->count * 4, 16);
    G3D::System::memset(self->buckets, 0, self->count * 4);
    for (int i = 0; i < self->count; ++i) {
        if (other->buckets[i] != 0) {
            self->buckets[i] = fn_004e6eb0(other->buckets[i]);
        }
    }
}
