// =============================================================================
// HumanoidState__HumanoidStateStep.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/HumanoidState__HumanoidStateStep.cpp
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

#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/GameSettings.h"
#include "humanoid/HumanoidState.h"
#include "humanoid/Humanoid2008.h"

namespace RBX
{
namespace HUMAN
{

void HumanoidState::transition(std::auto_ptr<HumanoidState>& state, float dt)
{
    int current = state->getStateType();
    for (int i = 0; i < 17; ++i)
    {
        int next;
        if (GameSettings::singleton().funnyPhysics)
            next = 7;
        else
        {
            next = transitionTable[current][i];
            if (next == 13)
                continue;
        }
        if (next != current && state->canTransition(i))
        {
            Humanoid* owner = state->humanoid;
            state.reset();
            HumanoidState* created = create(next, owner);
            state.reset(created);
            created->preStep(dt);
            return;
        }
    }
}

void HumanoidState::stepState(std::auto_ptr<HumanoidState>& state, float dt, Controller* controller)
{
    state->preStep(dt);
    transition(state, dt);
    state->onStep(dt, controller);
}

}
}
