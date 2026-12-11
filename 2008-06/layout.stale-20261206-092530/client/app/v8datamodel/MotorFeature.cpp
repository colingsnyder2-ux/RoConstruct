// =============================================================================
// Feature__MotorFeatureCommands.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Feature__MotorFeatureCommands.cpp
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

#include "v8datamodel/Feature.h"
namespace RBX
{
template<> template<> boost::shared_ptr<VelocityMotor> Creatable<Instance>::create<VelocityMotor>();
void MotorFeature::join(Instance* a, Instance* b) {
    if (canJoin(a, b)) {
        Instance* hole = dynamic_cast<Hole*>(a) ? a : b;
        if (hole == a) a = b;
        boost::shared_ptr<VelocityMotor> motor = Creatable<Instance>::create<VelocityMotor>();
        motor->setHole(static_cast<Hole*>(hole));
        motor->setParent(a);
    }
}

bool MotorFeature::canJoin(Instance* a, Instance* b) {
    return (dynamic_cast<Hole*>(a) && dynamic_cast<MotorFeature*>(b)) ||
           (dynamic_cast<Hole*>(b) && dynamic_cast<MotorFeature*>(a));
}
}
