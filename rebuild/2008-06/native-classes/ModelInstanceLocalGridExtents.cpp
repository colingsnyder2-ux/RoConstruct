// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /U_RELEASEASSERT /I{headers}/part-embedded /I{headers}/pv-parent
// RBX::ModelInstance::computeLocalGridExtents 00584d80 as its own unit. The mined layout-gates unit
// (client_app_v8datamodel_V8datamodelMiscBY) compiles this function against the donor Primitive (geometry at +0x70); the 2008
// Primitive keeps geometry at +0x9c (part-embedded layout, bytes `mov eax,[edi+9Ch]`), so the mined body dereferenced a bad
// pointer (eax=0x12) while loading the Thrillville map (playsolo82 crash dump). Bodies are identical to AppUnit57C_2008ModelInstance.cpp.
// render3dSelect 00583da0 is in the same unit for the same reason (the mined body used the donor Primitive offsets, original [reg+0x9c]).
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PartInstance.h"
#include "v8world/Primitive.h"
#include "AppDraw/Draw.h"
#include <vector>

namespace RBX
{
	void collectPrimitives(const Instance* object, std::vector<Primitive*>& output); // 0060f340

	Extents ModelInstance::computeLocalGridExtents() const
	{
		std::vector<Primitive*> primitives;
		collectPrimitives(this, primitives);

		Extents answer = Extents::negativeInfiniteExtents();

		for (size_t i = 0; i < primitives.size(); i++)
		{
			Primitive* primitive = primitives[i];
			Extents localExtents = primitive->getExtentsLocal();
			Extents childExtentsInMe = localExtents.express(primitive->getCoordinateFrame(), getLocation());
			answer.unionWith(childExtentsInMe);
		}

		return primitives.size() > 0 ? answer : Extents::zero();
	}

	void ModelInstance::render3dSelect(Adorn* adorn, SelectState selectState)   // 00583da0 (Part ctor 00583980)
	{
		Extents localExtents = getExtentsLocal();
		G3D::CoordinateFrame location = getLocation();
		location.translation = location.pointToWorldSpace(localExtents.center());

		Part part(Part::BLOCK_PART, localExtents.size(), G3D::Color3::white(), location);
		Draw::selectionBox(part, adorn, selectState);
	}
}
