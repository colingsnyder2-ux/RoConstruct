// =============================================================================
// Unit_00492320.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Unit_00492320.cpp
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

struct Target {
    char padding[0x1d0];
    double timestamp;
};

struct Result {
    char padding[0x1a0];
    Target* target;
};

struct Input {
    Result* get();
};

extern "C" int __cdecl check(Target*);
extern "C" double __cdecl timeNow();

void __cdecl update(Input* input)
{
    Result* result = input->get();
    if (result) {
        Target* target = result->target;
        if (target && check(target))
            target->timestamp = timeNow();
    }
}
