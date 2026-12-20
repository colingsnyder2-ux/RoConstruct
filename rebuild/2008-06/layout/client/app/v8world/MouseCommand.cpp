// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/prim /I{headers}/variants/part-embedded
#pragma float_control(precise, off)
#include "v8datamodel/MouseCommand.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Filters.h"
#include "v8world/ContactManager.h"
#include "v8world/Primitive.h"
#include "humanoid/Humanoid.h"


#undef _RELEASEASSERT
#include <G3D/AABox.h>
#include <G3D/CollisionDetection.h>

namespace RBX {
Surface* PartInstance::getSurface(const G3D::Ray& source, int& faceIndex)
{
    const G3D::CoordinateFrame& frame = primitive.getCoordinateFrame();
    G3D::Ray ray = frame.toObjectSpace(source);
    const G3D::Vector3& size = primitive.getGridSize();
    float x = size.x * 0.5f;
    float y = size.y * 0.5f;
    float z = size.z * 0.5f;
    Extents bounds(G3D::Vector3(-x, -y, -z), G3D::Vector3(x, y, z));
    const G3D::Vector3& low = bounds.min();
    const G3D::Vector3& high = bounds.max();
    G3D::Vector3 point(0.0f, 0.0f, 0.0f);
    G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(
        ray.origin, ray.direction, G3D::AABox(low, high), point);
    for (int i = 0; i < 3; ++i) {
        if (point[i] == high[i]) {
            faceIndex = i;
            return &surfaces[static_cast<NormalId>(i)];
        }
        if (point[i] == low[i]) {
            faceIndex = i + 3;
            return &surfaces[static_cast<NormalId>(i + 3)];
        }
    }
    return NULL;
}
}

#undef _RELEASEASSERT

namespace RBX {
bool PartInstance::lockedInPlace() const
{
    bool above = false, below = false;
    const Primitive* p = &primitive;
    Joint* joint = p->getFirstJoint();
    while (joint) {
        Edge* edge = joint;
        int type;
        if ((edge->getEdgeType() == Edge::JOINT &&
             ((type = joint->getJointType()) == Joint::WELD_JOINT || type == Joint::SNAP_JOINT)) ||
            (edge->getEdgeType() == Edge::JOINT && joint->getJointType() == Joint::MOTOR_JOINT)) {
            NormalId normal = p == edge->getPrimitive(0)
                ? Matrix3ToNormalId(joint->getJointCoord(0).rotation)
                : normalIdOpposite(Matrix3ToNormalId(joint->getJointCoord(1).rotation));
            if (normal == NORM_Y) above = true;
            else if (normal == NORM_Y_NEG) below = true;
        }
        joint = p->getNextJoint(joint);
    }
    return above && below;
}
}

// PartInstance::setName 00598c20 split out of AppUnit598PartInstance.cpp: its Primitive::setUnknown0x14 declaration comes from the scratch header
// native-headers/variants/prim/v8world/Primitive.h (part-embedded/v8world/Primitive.h lacks it).
#undef _RELEASEASSERT
// 2008-06 native recovery (inactive): v8datamodel/PartInstance.cpp rows of the application range 00598000..0059c000.
// Built by tests/record_native_app_unit598.py against the committed read-only
// native-headers/variants/part-embedded/v8datamodel/PartInstance.h (Primitive embedded at +0x228, ahead of native-headers on
// the include path) with document-swap flags, VS2008 RTM 21022, /fp:fast and /U_RELEASEASSERT (the 2008 ~IMoving
// assert is compiled out: ~PartInstance 0059b970 has no iMovingManager test). Bodies follow the donor
// tools/rbxgs PartInstance.cpp shape; every offset comes from the shared native headers, none is invented here.
// Each definition names the original row it reproduces; the recorder verifies bytes and every call/data target.
#include "v8world/World.h"
#include "AppDraw/Draw.h"
#include "AppDraw/HitTest.h"
#include "tool/Dragger.h"
#include "util/Math.h"

// INFERRED: the shared native util/SurfaceType.h currently stops at GLUE = 4 (proposal sent to its owner: add
// SPAWN_deprecated 5, ROTATE 6, ROTATE_V 7, ROTATE_P 8, NUM_SURF_TYPES, the donor order). The values are read from
// computeSurfacesNeedAdorn 00599640 (cmp eax, 6 / 8 / 7 for ROTATE / ROTATE_P / ROTATE_V) and WorldJointRotate 00645e40.
// Unit-local stand-ins at global scope: once RBX::ROTATE.. exist, lookup inside namespace RBX

namespace RBX
{
	// 00598c20 ?setName@PartInstance@RBX@@UAEXABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
	// (registry placeholder func_00598c20). Instance::setName 0055af90, then string == "Torso" (00832a1c) and
	// primitive (+0x228) setUnknown0x14 005e7420 with 5, else 1. Guarded: part-embedded/v8world/Primitive.h does not
	// declare setUnknown0x14 (v8world/Primitive2008.h does, line 148); header proposal filed.
	void PartInstance::setName(const std::string& name)
	{
		Instance::setName(name);
		if (name == "Torso")
			primitive.setUnknown0x14(5);
		else
			primitive.setUnknown0x14(1);
	}
}
