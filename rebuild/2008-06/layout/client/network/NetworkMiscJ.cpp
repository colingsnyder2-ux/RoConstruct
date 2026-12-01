// =============================================================================
// Player__AutoRecover_00492320.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Player__AutoRecover_00492320.cpp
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

// INFERRED: layout from disassembly offsets; no native header for Players members used here.
struct Local_00492320_Players {
    char padding[0x1a0];
    char* localPlayer;
};

// ServiceProvider::find<Players> is __thiscall (ecx = provider, no edx use): one-arg __fastcall.
extern "C" Local_00492320_Players* __fastcall fn_004125d0(void* serviceProvider);
extern "C" const void* __cdecl fn_004898d0(const void* instance);
extern "C" double __cdecl fn_00508410(void);

extern "C" void __cdecl fn_00492320(void* serviceProvider)
{
    Local_00492320_Players* players = fn_004125d0(serviceProvider);
    if (players) {
        // INFERRED: member at 0x1a0 is an Instance*, 0x1d0 double lives on that object.
        char* inst = players->localPlayer;
        if (inst && fn_004898d0(inst))
            *(double*)(inst + 0x1d0) = fn_00508410();
    }
}
