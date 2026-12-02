// =============================================================================
// CleanStage.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CleanStage.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
#include "v8world/CleanStage2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/JointStage2008.h"
#include "AppUnit658/Edge.h"
#include "util/Name.h"

namespace RBX
{
void CleanStage::sub_0064a3e0(Primitive* p)
{
	p->putInStage(this);
	reinterpret_cast<JointStage*>(getDownstream())->onPrimitiveAdded(p);
}

void CleanStage::onEdgeAdded(Edge* edge)
{
	edge->putInStage(this);
	if (edge->getPrimitive(0) && edge->getPrimitive(1) && edge->getPrimitive(0) != edge->getPrimitive(1))
		static_cast<CleanStage*>(getDownstream())->onEdgeAdded(edge);
}

}
