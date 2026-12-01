// =============================================================================
// CRobloxWnd.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CRobloxWnd.cpp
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

struct Data { int data[2]; };
struct Pad { char padding0[0x54]; };
struct Receiver {
    void notify(Data&);
};

struct CRobloxWnd : Pad, Data {
    int mode;
    char padding1[0x18];
    Receiver* receiver;

    bool first();
    bool second();
    void sub_0045eaa0();
};

void CRobloxWnd::sub_0045eaa0()
{
    bool handled;
    if (mode == 2)
        handled = first();
    else
        handled = second();

    if (!handled && receiver)
        receiver->notify(*this);
}
