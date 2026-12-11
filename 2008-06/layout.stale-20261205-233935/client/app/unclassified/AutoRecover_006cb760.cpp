// =============================================================================
// AutoRecover_006cb760.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006cb760.cpp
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

#include <afxwin.h>

// INFERRED: no class header was provided, so the classes are declared locally.
// INFERRED: the base derives from the MFC CDialog (same shape as the twin at 0x44f5a0).
// Its destructor (0x6cb700) is declared but not defined here.
// The target is the compiler-generated deleting destructor of the derived
// class: an inlined, empty derived destructor that calls the base
// destructor, then the optional global operator delete.

class Local_006cb700 : public CDialog
{
public:
    Local_006cb700();
    virtual ~Local_006cb700();
};

class Local_006cb760 : public Local_006cb700
{
public:
    Local_006cb760();
    virtual ~Local_006cb760() {}
};

// INFERRED: defining the constructor out of line makes this translation unit
// emit the vtable, and with it the deleting destructor (the target).
Local_006cb760::Local_006cb760()
{
}
