// =============================================================================
// RobloxAppAtlModuleAliases.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/RobloxAppAtlModuleAliases.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// CRobloxApp's provisional names refer to the application's ATL module object.
#pragma comment(linker, "/alternatename:?nativeAtlModule@@3VNativeAtlModule@@A=?_AtlModule@@3VCRobloxModule@@A")
#pragma comment(linker, "/alternatename:?RegisterServer@NativeAtlModule@@QAEJHPBU_GUID@@@Z=?RegisterServer@?$CAtlModuleT@VCAtlMfcModule@ATL@@@ATL@@QAEJHPBU_GUID@@@Z")
