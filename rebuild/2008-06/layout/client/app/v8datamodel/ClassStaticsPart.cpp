// =============================================================================
// ClassStaticsPart.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ClassStaticsPart.cpp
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

#include "v8datamodel/Workspace.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	bool PartInstance::highlightSleepParts = false;  // 00975f8a
	bool PartInstance::highlightAwakeParts = false;  // INFERRED: 00975f8b (next byte), zero
	bool PartInstance::showAnchoredParts = false;    // 00975f8c
	bool PartInstance::showPartCoord = false;        // INFERRED: 00975f8d/8e, zero
	bool PartInstance::showUnalignedParts = false;   // 00975f8e
	bool PartInstance::showSpanningTree = false;     // 00975f8f
	bool Workspace::showWorldCoord = false;          // 00976899
	bool Workspace::showHashGrid = false;            // INFERRED: zero
}
