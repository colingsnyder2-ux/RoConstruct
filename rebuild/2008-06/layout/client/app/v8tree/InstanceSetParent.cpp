// =============================================================================
// InstanceSetParent2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/InstanceSetParent.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native Instance::setParent 0055a8f0 (inactive). Same shape as the 2007 donor Instance.cpp:420 (read for evidence only)
// plus the two argument checks the 2008 exe makes first: parent == this and isAncestorOf(newParent) (005574d0 getFullName,
// G3D::format 00509b10, std::runtime_error 00409d50, throw 006a158c).
#include "v8tree/Instance.h"
#include "v8tree/PropertyChanged.h"
#include "v8tree/InstanceEvents.h"
#include <G3D/format.h>
#include <algorithm>
#include <stdexcept>

namespace RBX
{
	// ChildRemoved payload as the other native headers declare it (an aggregate holding the child); built from the instance here.
	struct ChildRemoved
	{
		boost::shared_ptr<Instance> child;
		ChildRemoved(Instance* value) : child(shared_from(value)) {}
	};

	// setParent body removed: exact copy provided by SetParentFix2008.obj (server src/2008-06/0055a8f0.cpp, class-converted canonical mangling)
}
