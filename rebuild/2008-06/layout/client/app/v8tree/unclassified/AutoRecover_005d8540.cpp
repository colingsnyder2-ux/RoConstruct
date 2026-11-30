// =============================================================================
// AutoRecover_005d8540.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/unclassified/AutoRecover_005d8540.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8tree/Instance.h"

// INFERRED: The two arguments form a bound callback and its reference argument.
extern "C" void __fastcall fn_005d8540(
    RBX::Instance* self, int unusedEdx,
    void (__cdecl *callback)(boost::shared_ptr<RBX::Instance>, void*),
    void* argument)
{
    if (self->children)
    {
        boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > > c =
            self->children.read();
        std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator end = c->end();
        std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator iter = c->begin();

        for (; iter != end; iter++)
        {
            callback(*iter, argument);
            fn_005d8540(iter->get(), 0, callback, argument);
        }
    }
}
