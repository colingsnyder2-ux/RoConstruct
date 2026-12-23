// =============================================================================
// ViewNewPartUpdateMesh.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/ViewNewPartUpdateMesh.cpp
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

//   2. The limb factory 004e54e0 is only an INFERRED free function in ViewNewBrickCacheRecovery2008.cpp
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#include <winsock2.h>
#include "util/NativeContentProvider.h"
#include "ViewNew/PartChunk.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Clothing.h"
#include "humanoid/Humanoid2008.h"
#include "ViewNew/SphereMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/BrickMesh.h"
#include "ViewNew/FileMesh.h"
#include <cmath>

// Pending guard: define to compile the parked draft once blockers 1-5 above are resolved in their owning headers.
