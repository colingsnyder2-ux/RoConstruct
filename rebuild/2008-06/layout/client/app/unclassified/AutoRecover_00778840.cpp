// =============================================================================
// AutoRecover_00778840.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00778840.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no class header was provided, so the classes are declared locally.
// INFERRED: the target is the compiler-generated vector deleting destructor of
// a class derived from CXTPPropertyGridItemMetrics. It calls the base
// destructor (0x776720), then the optional global operator delete.
// Base constructor and destructor are declared but not defined here.

class CXTPPropertyGridItemMetrics
{
public:
    CXTPPropertyGridItemMetrics();
    virtual ~CXTPPropertyGridItemMetrics();
};

// INFERRED: the derived class name is unknown, so a unique local name is used.
class Local_00778840 : public CXTPPropertyGridItemMetrics
{
public:
    Local_00778840();
    virtual ~Local_00778840() {}
};

// INFERRED: defining the constructor out of line makes this translation unit
// emit the vtable, and with it the deleting destructor (the target).
Local_00778840::Local_00778840()
{
}
