// =============================================================================
// AutoRecover_0068cc10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068cc10.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: class body unknown; only the vector deleting destructor is defined.
namespace Ogre
{
class __declspec(dllimport) DefaultSphereSceneQuery {
public:
    virtual ~DefaultSphereSceneQuery();
};
}

void operator delete(void*);

extern "C" void* __fastcall fn_0068cc10(Ogre::DefaultSphereSceneQuery* self, int unusedEdx, unsigned int flags)
{
    // Qualified call is non-virtual: matches the direct import call in the original.
    self->Ogre::DefaultSphereSceneQuery::~DefaultSphereSceneQuery();
    if (flags & 1)
        operator delete(self);
    return self;
}
