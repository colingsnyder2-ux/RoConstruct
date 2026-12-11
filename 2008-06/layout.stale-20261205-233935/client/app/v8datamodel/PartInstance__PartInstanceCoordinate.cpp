// =============================================================================
// PartInstance__PartInstanceCoordinate.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/PartInstance__PartInstanceCoordinate.cpp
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

#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/PartInstance.h"
#include "util/Math.h"
#include "v8datamodel/Workspace.h"

namespace RBX
{
const Reflection::PropDescriptor<PartInstance, G3D::CoordinateFrame> PartInstance::prop_CFrame(
    "CFrame", "Data", &PartInstance::getCoordinateFrame, &PartInstance::setCoordinateFrame,
    Reflection::PropertyDescriptor::STANDARD);
Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_PositionUi(
    "Position", "Data", &PartInstance::getTranslationUi, &PartInstance::setTranslationUi,
    Reflection::PropertyDescriptor::UI);
Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_Velocity(
    "Velocity", "Data", &PartInstance::getLinearVelocity, &PartInstance::setLinearVelocity,
    Reflection::PropertyDescriptor::STANDARD);
Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_RotVelocity(
    "RotVelocity", "Data", &PartInstance::getRotationalVelocity, &PartInstance::setRotationalVelocity,
    Reflection::PropertyDescriptor::STANDARD);

void PartInstance::setCoordinateFrame(const G3D::CoordinateFrame& value)
{
    Primitive* storage = &primitive;
    const G3D::CoordinateFrame& current = storage->getCoordinateFrame();
    const G3D::CoordinateFrame* source = &value;
    if (*source != current) {
        G3D::CoordinateFrame newValue = *source;
        Math::orthonormalizeIfNecessary(newValue.rotation);
        if (newValue != storage->getCoordinateFrame()) {
            storage->setCoordinateFrame(newValue);
            PersistentPart.setDirty();
            onExtentsChanged();
        }
        raisePropertyChanged(prop_CFrame);
        raisePropertyChanged(prop_PositionUi);
    }
}
void PartInstance::setTranslationUi(const G3D::Vector3& value)
{
    G3D::CoordinateFrame current = primitive.getCoordinateFrame();
    if (current.translation != value) {
        current.translation = value;
        World* world = Workspace::getWorldIfInWorkspace(this);
        if (world) world->destroyJoints(&primitive);
        setCoordinateFrame(current);
        safeMove();
        world = Workspace::getWorldIfInWorkspace(this);
        if (world) world->createJoints(&primitive);
    }
}
float PartInstance::getMass()
{
    return primitive.getBody()->getMass();
}
const G3D::Vector3& PartInstance::getTranslationUi() const
{
    return primitive.getBody()->getPos();
}
const G3D::Vector3& PartInstance::getLinearVelocity() const
{
    return primitive.getBody()->getVelocity().linear;
}
const G3D::Vector3& PartInstance::getRotationalVelocity() const
{
    return primitive.getBody()->getVelocity().rotational;
}
void PartInstance::setLinearVelocity(const G3D::Vector3& set)
{
    Velocity vel = primitive.getBody()->getVelocity();
    if (vel.linear != set) {
        vel.linear = set;
        primitive.getBody()->setVelocity(vel);
        raisePropertyChanged(prop_Velocity);
    }
}
void PartInstance::setRotationalVelocity(const G3D::Vector3& set)
{
    Velocity vel = primitive.getBody()->getVelocity();
    if (vel.rotational != set) {
        vel.rotational = set;
        primitive.getBody()->setVelocity(vel);
        raisePropertyChanged(prop_RotVelocity);
    }
}
}
