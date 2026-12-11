// =============================================================================
// Primitive__PrimitiveLifetime.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/Primitive__PrimitiveLifetime.cpp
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

#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8world/Primitive.h"
#include "v8world/Contact2008.h"
#include "v8world/Joints2008.h"
#include "v8kernel/Constants.h"
#include "v8world/Controller.h"
#include "v8world/World2008.h"

namespace RBX
{
void newTouch(Primitive* touch, Primitive* touchOther);

bool Primitive::disableSleep = false;

Primitive::Primitive(Geometry::GeometryType geometryType)
    : guidSetExternally(false), edgeVersion(1), contacts(this), joints(this),
      worldIndex(-1), traverseId(-1), world(NULL), clump(NULL), clumpDepth(-1),
      spatialNodes(NULL), fuzzyExtentsStateId(-2), geometry(newGeometry(geometryType)),
      body(new Body), myOwner(NULL), dragging(false), anchored(false),
      jointAnchored(false), canSleep(false), canCollide(true), friction(0.0f),
      elasticity(0.75f), controller(NullController::getStaticNullController()),
      JointK(this, &Primitive::computeJointK)
{
    for (int i = 0; i < 6; i++) {
        surfaceType[i] = NO_SURFACE;
        surfaceData[i] = NULL;
    }
}

Primitive::~Primitive()
{
    Geometry::GeometryType type = geometry->getGeometryType();
    if (type != Geometry::GEOMETRY_NONE) {
        delete geometry;
        delete body;
    }
    for (int i = 0; i < 6; i++)
        delete surfaceData[i];
}

Contact* Primitive::getFirstContact()
{
    return contacts.edges.size() > 0 ? rbx_static_cast<Contact*>(contacts.edges[0]) : NULL;
}

Joint* Primitive::getFirstJoint() const
{
    return joints.edges.size() > 0 ? rbx_static_cast<Joint*>(joints.edges[0]) : NULL;
}

Edge* Primitive::getFirstEdge() const
{
    return joints.edges.size() > 0 ? joints.edges[0] : (contacts.edges.size() > 0 ? contacts.edges[0] : NULL);
}

const G3D::CoordinateFrame& Primitive::getCoordinateFrame() const
{
    return body->getPV().position;
}

Extents Primitive::computeFuzzyExtents() const
{
    const G3D::Matrix3& rotation = body->getCoordinateFrame().rotation;
    const G3D::Vector3& translation = body->getCoordinateFrame().translation;

    Extents extents = Extents::fromCenterCorner(translation, geometry->getCenterToCorner(rotation));
    extents.expand(0.01f);

    return extents;
}

const Extents& Primitive::getFastFuzzyExtents() const
{
    if (fuzzyExtentsStateId != body->getStateIndex()) {
        fuzzyExtents = computeFuzzyExtents();
        fuzzyExtentsStateId = body->getStateIndex();
    }

    return fuzzyExtents;
}

bool Primitive::hitTest(const G3D::Ray& worldRay, G3D::Vector3& worldHitPoint, bool& inside)
{
    G3D::Ray localRay = body->getCoordinateFrame().toObjectSpace(worldRay);
    G3D::Vector3 localHitPoint;

    if (geometry->hitTest(localRay, localHitPoint, inside)) {
        worldHitPoint = body->getCoordinateFrame().pointToWorldSpace(localHitPoint);
        return true;
    }

    return false;
}

void Primitive::onNewTouch(Primitive* p0, Primitive* p1)
{
    newTouch(p0, p1);
    newTouch(p1, p0);
}

void Primitive::setController(Controller* _controller)
{
    if (!_controller)
        _controller = NullController::getStaticNullController();

    if (controller != _controller)
        controller = _controller;
}

float Primitive::computeJointK() const
{
    Geometry::GeometryType type = geometry->getGeometryType();
    return Constants::getJointK(geometry->getGridSize(), type == Geometry::GEOMETRY_BALL);
}

// STOPGAP: 2008-layout Primitive setters beating 2007-layout client_app_v8world_V8worldMiscI.cpp.obj
// (whose setClump wrote to +0x2c, smashing contacts.otherPrimitives.num and leaving +0x5c clump NULL).
void Primitive::setClump(Clump* set)
{
    if (clump != set)
        clump = set;
}

void Primitive::setCanCollide(bool value)
{
    if (canCollide != value)
        canCollide = value;
}

void Primitive::setFriction(float _friction)
{
    if (_friction != friction) {
        friction = _friction;
        if (world)
            world->onPrimitiveContactParametersChanged(this);
    }
}

void Primitive::setElasticity(float _elasticity)
{
    if (_elasticity != elasticity) {
        elasticity = _elasticity;
        if (world)
            world->onPrimitiveContactParametersChanged(this);
    }
}

void Primitive::setGuid(const Guid& g)
{
    guid.copyDataFrom(g);
    guidSetExternally = true;
}

void Primitive::setVelocity(const Velocity& vel)
{
    if (body)
        body->setVelocity(vel);
}
}

template class G3D::Array<RBX::Edge *>;
