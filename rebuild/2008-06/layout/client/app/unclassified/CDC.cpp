// =============================================================================
// AutoRecover_007a16a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007a16a0.cpp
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

// INFERRED: no class header was provided, so CXTMemDC is declared locally.
// INFERRED: CXTMemDC derives from the MFC CDC.
// The target is the compiler-generated scalar deleting destructor of CXTMemDC.
// It calls the out-of-line destructor (??1CXTMemDC@@UAE@XZ at 0x7a1590),
// then the optional global operator delete.
class CXTMemDC : public CDC
{
public:
    CXTMemDC();
    virtual ~CXTMemDC();
};

// INFERRED: defining the constructor out of line makes this translation unit
// emit the vtable, and with it the deleting destructor (the target).
CXTMemDC::CXTMemDC()
{
}
