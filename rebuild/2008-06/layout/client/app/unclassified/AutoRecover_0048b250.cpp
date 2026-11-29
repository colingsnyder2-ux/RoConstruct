// =============================================================================
// AutoRecover_0048b250.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0048b250.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: placeholder has a virtual destructor and no fields accessed here.
namespace boost
{
class any {
public:
    class placeholder {
    public:
        virtual ~placeholder() {}
    };
};
}

// INFERRED: The compiler-generated deleting destructor cannot be named directly.
extern "C" void* __fastcall fn_0048b250(boost::any::placeholder* self, int unusedEdx, unsigned int flags)
{
    self->boost::any::placeholder::~placeholder();
    if (flags & 1)
        ::operator delete((void*)self);
    return self;
}
