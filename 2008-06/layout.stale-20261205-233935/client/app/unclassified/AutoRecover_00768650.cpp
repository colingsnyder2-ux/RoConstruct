// =============================================================================
// AutoRecover_00768650.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00768650.cpp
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

// INFERRED: no class header was provided, so the classes are declared locally.
// The target is the compiler-generated scalar deleting destructor of a class
// derived from CXTPDockingPanePaintManager. It calls the base destructor
// (0x762d60), then the global operator delete when the low flag bit is set.
// INFERRED: the derived class name and its empty destructor are guesses.

class CXTPDockingPanePaintManager
{
public:
    CXTPDockingPanePaintManager();
protected:
    virtual ~CXTPDockingPanePaintManager();
};

class Local_00768650 : public CXTPDockingPanePaintManager
{
public:
    Local_00768650();
    virtual ~Local_00768650() {}
};

// INFERRED: defining the constructor out of line makes this translation unit
// emit the vtable, and with it the deleting destructor (the target).
Local_00768650::Local_00768650()
{
}
