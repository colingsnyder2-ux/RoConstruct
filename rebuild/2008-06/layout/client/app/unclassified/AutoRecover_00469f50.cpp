// =============================================================================
// AutoRecover_00469f50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00469f50.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: arg type unknown; raw byte offsets used, flag bits all test 0x80.
extern "C" unsigned int fn_00469f50(const unsigned char* p)
{
    unsigned int r = 0;
    if (p[0x2a] & 0x80) r = 1;
    if (p[0x36] & 0x80) r |= 2;
    if (p[0x1d] & 0x80) r |= 0x40;
    if (p[0x9d] & 0x80) r |= 0x80;
    unsigned char m = p[0x38] & 0x80;
    if (m) r |= 0x100;
    if (m) r |= 0x200;
    return r;
}
