// =============================================================================
// WorkspaceGuids.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/WorkspaceGuids.cpp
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

extern const IID IID_IWorkspace = {0x0730c3c6, 0x092d, 0x4f45, {0xb8, 0xb9, 0xbd, 0xeb, 0x82, 0xde, 0x1c, 0x7b}};
extern const IID LIBID_RobloxLib = {0x03e1c8ed, 0xc1c6, 0x47bf, {0xb9, 0xb9, 0xa3, 0x7b, 0x67, 0x73, 0x18, 0xdd}};
extern const CLSID CLSID_Workspace = {0xabb1fabf, 0xe42e, 0x45b8, {0x81, 0xb4, 0x39, 0xb1, 0xcf, 0x16, 0x01, 0x42}};
