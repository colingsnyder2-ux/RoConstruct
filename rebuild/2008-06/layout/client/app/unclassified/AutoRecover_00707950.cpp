// =============================================================================
// AutoRecover_00707950.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00707950.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <new>

class CXTPDockingPane;

extern "C" CXTPDockingPane* __fastcall fn_00707950(
    CXTPDockingPane* self, int unusedEdx, unsigned int flags);

// INFERRED: The destructor is protected and virtual, as indicated by its decorated name.
class CXTPDockingPane
{
protected:
    virtual ~CXTPDockingPane();

    friend CXTPDockingPane* __fastcall fn_00707950(
        CXTPDockingPane* self, int unusedEdx, unsigned int flags);
};

extern "C" CXTPDockingPane* __fastcall fn_00707950(
    CXTPDockingPane* self, int unusedEdx, unsigned int flags)
{
    self->CXTPDockingPane::~CXTPDockingPane();
    if (flags & 1)
        ::operator delete(self);
    return self;
}
