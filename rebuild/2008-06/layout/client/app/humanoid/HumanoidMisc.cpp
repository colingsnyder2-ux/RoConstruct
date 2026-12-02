// =============================================================================
// HumanoidMisc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/HumanoidMisc.cpp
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

// 2008-06 RBX::Humanoid::getLocalHeadFromContext (inactive). The native Humanoid2008.h (Humanoid2008*.cpp, other
// owners) does not declare it, so this unit takes the declaration from native-headers/humanoid/Humanoid.h (same
// static cdecl signature, ?getLocalHeadFromContext@Humanoid@RBX@@SAPAVPartInstance@2@PBVInstance@2@@Z) as the
// MouseCommand / LaserTool / ShootTool callers do. Flags line from Humanoid2008Parts.cpp.
#include "humanoid/Humanoid.h"
#include "Network/Players.h"

namespace RBX
{
	// 005d7990: Network::Players::findLocalCharacter 0049aca0 (cdecl, context), then a tail jump to
	// getHeadFromCharacter 005d75a0 with the result. Callers: MouseCommand::distanceFromCharacter 00615830 /
	// characterCanReach 00615880, ShootTool::shoot 0063e890, LaserTool::onMouseDown 0063f970.
	PartInstance* Humanoid::getLocalHeadFromContext(const Instance* context)
	{
		return getHeadFromCharacter(Network::Players::findLocalCharacter(context));
	}
}

// 00666af0: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/HumanoidStates1Leaves.cpp"

template void RBX::Name::callDoDeclare<RBX::HUMAN::sRunning>();

// 00644420: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "set"
#include "v8world/Primitive2008.h"

template std::set<RBX::Primitive*, std::less<RBX::Primitive*>, std::allocator<RBX::Primitive*> >::set(
    std::vector<RBX::Primitive*>::iterator,
    std::vector<RBX::Primitive*>::iterator);
