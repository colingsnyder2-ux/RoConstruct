// =============================================================================
// ComGuids.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/ComGuids.cpp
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

#include <guiddef.h>

// C linkage names the exe's BrowserViewExternalApp code uses (_IID_IApp, _CLSID_App)
extern "C" const IID IID_IApp = {0x54f58168, 0x734e, 0x4379, {0xb1, 0x98, 0x64, 0xb0, 0x82, 0x6a, 0x00, 0x2e}};
extern "C" const CLSID CLSID_App = {0xeec6b245, 0x01be, 0x4a51, {0x92, 0xba, 0x2a, 0xfd, 0xaf, 0x97, 0x58, 0x1b}};

// ILuaFunction: __declspec(uuid("D5AB3A9C-C462-48BA-A430-34B227340E42")) in LuaFunctionCom2008.h; same record at exe VA 0x8164a8
extern const IID IID_ILuaFunction = {0xd5ab3a9c, 0xc462, 0x48ba, {0xa4, 0x30, 0x34, 0xb2, 0x27, 0x34, 0x0e, 0x42}};

// INFERRED: some layout objects reference the C++ name IID_App; it is the IApp interface id (same record as IID_IApp).
extern const IID IID_App = {0x54f58168, 0x734e, 0x4379, {0xb1, 0x98, 0x64, 0xb0, 0x82, 0x6a, 0x00, 0x2e}};
