#include "v8datamodel/DebugSettings.h"
#include "RenderLib/Profiler.h"

namespace RBX {
int DebugSettings::videoMemory() const { return Render::SpecData().videoMemory; }
int DebugSettings::cpuSpeed() const { return Render::SpecData().CPUSpeed; }
int DebugSettings::cpuCount() const { return Render::SpecData().CPUCount; }
int DebugSettings::ram() const { return Render::SpecData().ram; }
float DebugSettings::shaderModel() const { return Render::SpecData().shaderModel; }
std::string DebugSettings::glVendor() const { return Render::SpecData().glVendor; }
std::string DebugSettings::cpu() const { return Render::SpecData().cpu; }
std::string DebugSettings::resolution() const { return Render::SpecData().resolution; }
}

#include "v8datamodel/MouseCommand.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "humanoid/Humanoid.h"

namespace RBX {
float MouseCommand::distanceFromCharacter(const G3D::Vector3& point) const
{
    PartInstance* head = Humanoid::getLocalHeadFromContext(workspace);
    if (head) return (head->getCoordinateFrame().translation - point).magnitude();
    return 0.0f;
}
bool MouseCommand::characterCanReach(const G3D::Vector3& point) const
{
    return Humanoid::getLocalHeadFromContext(workspace) && distanceFromCharacter(point) < 60.0;
}
}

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

// RBX::PartInstance::onTouchThisStep (placeholder func_0059d7f0, 171 B) of the PartInstance unit 00598000..005a0000.
// Identity: the only caller is Workspace::step 005a2580 (005a26a2), which walks the touch / touch-other part Arrays
// and passes touchOtherParts[i] by value to touchParts[i]; the body fires PartInstance::event_Touched (00976164)
// through SignalDesc fire 0049d200 on the SignalSource subobject (+0x14) with the part converted to
// shared_ptr<Instance>. Statement shape from the 2007 analog (tools/openrbx v8datamodel/PartInstance.cpp).

namespace RBX
{
	// 0059d7f0
	void PartInstance::onTouchThisStep(boost::shared_ptr<PartInstance> other)
	{
		event_Touched.fire(this, other);
	}
}
