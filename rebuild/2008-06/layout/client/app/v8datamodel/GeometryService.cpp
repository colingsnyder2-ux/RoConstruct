// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/PartInstance.h"
#include "v8world/World.h"
#include "v8world/ContactManager.h"
#include "v8datamodel/Filters2008.h"
#include <vector>
#include "util/Object.h"
#include "util/Object.inl"

namespace RBX
{
	char sGeometryService[] =
	    "Geometry"; // 0095c530 (.data; doDeclare 005bfa30, classDescriptor 005c0470, ctor 0062def7)

	GeometryService::GeometryService() : Base(static_cast<const char*>(sGeometryService)), workspace(NULL) {}

	void GeometryService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (newProvider)
			workspace = newProvider->create<Workspace>();
	}

	void GeometryService::getPartsTouchingExtents(
	    const Extents& extents, const Primitive* ignore, G3D::Array<PartInstance*>& result)
	{
		if (workspace)
		{
			ContactManager& contactManager = workspace->getWorld()->getContactManager();
			primitives.fastClear();
			contactManager.getPrimitivesTouchingExtents(extents, ignore, primitives);
			for (int i = 0; i < primitives.size(); ++i)
				result.append(PartInstance::fromPrimitive(primitives[i]));
		}
	}

	G3D::Vector3 GeometryService::getHitLocationFilterStairs(Instance* filterModel, G3D::Ray ray)
	{
		if (!workspace)
			return G3D::Vector3::ZERO;

		FilterStairs filter(filterModel);
		ContactManager& contactManager = workspace->getWorld()->getContactManager();
		G3D::Vector3 hitPoint(0.0f, 0.0f, 0.0f);
		std::vector<const Primitive*> ignore;
		Primitive* hit = contactManager.getHit(ray, &ignore, &filter, hitPoint);
		if (!hit)
			hitPoint = ray.unit().origin + ray.direction;

		return hitPoint;
	}
}

template void RBX::Name::callDoDeclare<RBX::sGeometryService>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::GeometryService, RBX::Instance,
    RBX::sGeometryService>::Creator::create() const;
