// =============================================================================
// HumanoidState__HumanoidStateStep.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/HumanoidState__HumanoidStateStep.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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
