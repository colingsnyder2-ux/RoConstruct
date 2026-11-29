// =============================================================================
// AutoRecover_0069fc8a.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069fc8a.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: 0x69fc8a is an import thunk (jmp through the IAT) for rgmain!Ogre::DataStream::getLine.
// INFERRED: getLine is __thiscall(this, std::string* ret, bool trimAfter); ecx and the two stack args pass through unchanged.
struct DataStream;
struct StdString;

extern "C" __declspec(dllimport) StdString* __fastcall Ogre_DataStream_getLine(
    DataStream* self,
    int unusedEdx,
    StdString* ret,
    bool trimAfter);

extern "C" StdString* __fastcall fn_0069fc8a(DataStream* self, int unusedEdx, StdString* ret, bool trimAfter)
{
    return Ogre_DataStream_getLine(self, unusedEdx, ret, trimAfter);
}
