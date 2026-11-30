// =============================================================================
// AutoRecover_005526d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005526d0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: <locale> is not included, because its inline definition of
// INFERRED: the original bytes have an unoptimized frame (push ebp / push ecx /
namespace std
{

class codecvt_base
{
protected:
    virtual bool do_always_noconv() const throw();
};

#pragma optimize("", off)
bool codecvt_base::do_always_noconv() const throw()
{
    return true;
}
#pragma optimize("", on)

}
