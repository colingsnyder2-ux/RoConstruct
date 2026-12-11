// =============================================================================
// DataModelRecovery_00577460.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/DataModelRecovery_00577460.cpp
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

// (+0x204 -> +0x344, 576940) with a cleared one-byte argument. Names INFERRED from call shapes only.
struct Fn00577460Event { void* first; };
struct Fn00577460Arg { unsigned char flag; unsigned char pad[3]; };   // passed by value (4 bytes pushed)
struct Fn00577460Notifier { void raise(Fn00577460Arg arg); };           // 00576940
struct Fn00577460Owner { char pad[0x344]; Fn00577460Notifier notifier; };
struct Fn00577460Run { char pad[0x1b4]; int mode; };
struct Fn00577460Self {
    char pad0[0x204];
    Fn00577460Owner* owner;
    char pad1[0x20c - 0x208];
    Fn00577460Run* run;
    char pad2[0x259 - 0x210];
    bool running;
    void onEvent(Fn00577460Event* ev);   // 00575ba0
    void handle(Fn00577460Event* ev);    // 00577460
};
void Fn00577460Self::handle(Fn00577460Event* ev)
{
    if (running) {
        if (ev->first)
            onEvent(ev);
        switch (run->mode) {   // INFERRED: switch form compiles to mov/sub eax,1/je like the target
        case 1:
            break;
        default: {
            Fn00577460Arg arg;
            arg.flag = 0;
            owner->notifier.raise(arg);
        }
        }
    }
}
