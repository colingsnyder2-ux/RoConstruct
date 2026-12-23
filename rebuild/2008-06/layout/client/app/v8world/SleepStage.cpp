// =============================================================================
// SleepStage.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/SleepStage.cpp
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

#include "v8world/SleepStage2008.h"

namespace RBX
{
    void SleepStage::stepWorld(int worldStepId, int newUiStepId, bool newThrottling, bool moveBodiesTest)
    {
        throttling = newThrottling;
        uiStepId = newUiStepId;
        if (moveBodiesTest)
            wakeAllAssemblies();
        else
            stepContactsAndSleep(worldStepId);
        getDownstream()->stepWorld(worldStepId, uiStepId, throttling, moveBodiesTest);
    }

    void SleepStage::wakeAllAssemblies()
    {
        wakeAssemblies(wakePending, 0, Sim::WAKE_PENDING);
        wakeAssemblies(recursiveWakePending, 0, Sim::RECURSIVE_WAKE_PENDING);
        wakeAssemblies(sleepingChecking, 0, Sim::SLEEPING_CHECKING);
        wakeAssemblies(sleepingDeeply, 0, Sim::SLEEPING_DEEPLY);
    }

    int SleepStage::getMetric(MetricType metricType)
    {
        switch (metricType)
        {
        case NUM_CONTACTSTAGE_CONTACTS: return numContactsInStage;
        case NUM_STEPPING_CONTACTS: return steppingContacts.size();
        case NUM_TOUCHING_CONTACTS: return numContactsInKernel;
        default: return static_cast<IWorldStage*>(getDownstream())->getMetric(metricType);
        }
    }
}

namespace RBX
{

}
