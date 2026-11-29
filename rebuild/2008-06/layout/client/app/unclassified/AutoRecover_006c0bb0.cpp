// =============================================================================
// AutoRecover_006c0bb0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006c0bb0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <new>

// INFERRED: The destructor is virtual; no native class header was found.
class CXTPImageManager
{
public:
    virtual ~CXTPImageManager();
};

extern "C" CXTPImageManager* __fastcall fn_006c0bb0(
    CXTPImageManager* self, int unusedEdx, unsigned int flags)
{
    self->CXTPImageManager::~CXTPImageManager();
    if (flags & 1)
        ::operator delete(self);
    return self;
}
