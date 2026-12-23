// =============================================================================
// XmlTagNames.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/XmlTagNames.cpp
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

#include "v8xml/XmlElement.h"

const RBX::Name& name_xsinil = RBX::Name::declare("xsi:nil", 3);   // 007f3800
const RBX::Name& tag_X = RBX::Name::declare("X", 23);              // 007f3980
const RBX::Name& tag_Y = RBX::Name::declare("Y", 24);              // 007f39a0
const RBX::Name& tag_Z = RBX::Name::declare("Z", 25);              // 007f39c0
const RBX::Name& tag_R00 = RBX::Name::declare("R00", 26);          // 007f39e0
const RBX::Name& tag_R01 = RBX::Name::declare("R01", 27);          // 007f3a00
const RBX::Name& tag_R02 = RBX::Name::declare("R02", 28);          // 007f3a20
const RBX::Name& tag_R10 = RBX::Name::declare("R10", 29);          // 007f3a40
const RBX::Name& tag_R11 = RBX::Name::declare("R11", 30);          // 007f3a60
const RBX::Name& tag_R12 = RBX::Name::declare("R12", 31);          // 007f3a80
const RBX::Name& tag_R20 = RBX::Name::declare("R20", 32);          // 007f3aa0
const RBX::Name& tag_R21 = RBX::Name::declare("R21", 33);          // 007f3ac0
const RBX::Name& tag_R22 = RBX::Name::declare("R22", 34);          // 007f3ae0
const RBX::Name& tag_R = RBX::Name::declare("R", 35);              // 007f3b00
const RBX::Name& tag_G = RBX::Name::declare("G", 36);              // 007f3b20
const RBX::Name& tag_B = RBX::Name::declare("B", 37);              // 007f3b40
const RBX::Name& tag_hash = RBX::Name::declare("hash", 45);        // 007f3be0
const RBX::Name& tag_null = RBX::Name::declare("null", 1);         // 007f3c00 (exe: one-arg call 0x554290 on the existing "null" Name; INFERRED: declare of the same name/index so init order across TUs cannot miss it)
const RBX::Name& tag_mimeType = RBX::Name::declare("mimeType", 48);// 007f3c20
