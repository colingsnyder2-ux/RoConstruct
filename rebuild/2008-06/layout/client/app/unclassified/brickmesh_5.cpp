// =============================================================================
// AutoRecover_004dcd90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004dcd90.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: std::vector<Ogre::Vector3>::_Ufill(_Ptr, _Count, _Val); arg order from the push sequence.
struct Vector3 { float x, y, z; };

extern "C" void fn_004dca70(Vector3* first, unsigned count, const Vector3* val,
                            void* alloc, const Vector3* valTypePtr, char scalarTag);

extern "C" Vector3* __fastcall fn_004dcd90(char* self, int unusedEdx, Vector3* first,
                                           unsigned count, const Vector3* val)
{
    fn_004dca70(first, count, val, self + 8, val, 0);
    return first + count;
}
