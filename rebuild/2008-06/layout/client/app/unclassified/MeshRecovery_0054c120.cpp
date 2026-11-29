// =============================================================================
// MeshRecovery_0054c120.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/MeshRecovery_0054c120.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: owner type unknown; analog from server donor 0054c120 (S with 12 byte header then first pointer).
extern "C" void (__cdecl * _invalid_parameter_noinfo)();

struct Element {
    float x, y, z;
};

struct ElementVector {
    char header[12]; // INFERRED: _Myfirst at +0xc per assembly
    Element* _Myfirst;

    unsigned int size() const;
    Element& sub_0054c120(unsigned int _Pos);
};

Element& ElementVector::sub_0054c120(unsigned int _Pos)
{
    if (_Pos >= size())
        _invalid_parameter_noinfo();

    do {
    } while (false);

    return _Myfirst[_Pos];
}
