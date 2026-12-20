// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/wsstep /I{headers}/variants/part-embedded
// RBX::Workspace::step 005a2580 (?step@Workspace@RBX@@QAEMMH@Z). 2008 signature step(float, int) (ret 8); the int is
// forwarded to World::step(float, int, bool) 005e9fd0 (INFERRED: scratch World.h declares the 3-arg form from its mangled name).
// Body shape from the 2007 donor Workspace::step.
#undef _RELEASEASSERT
#include "v8datamodel/Workspace.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/GameSettings.h"
#include "v8world/World.h"

namespace RBX
{
	float Workspace::step(float timeInterval, int n)
	{
		timeInterval = world->step(timeInterval, n, GameSettings::singleton().funnyPhysics);

		G3D::Array<boost::shared_ptr<PartInstance> > touchParts;
		G3D::Array<boost::shared_ptr<PartInstance> > touchOtherParts;
		G3D::Array<Primitive*> fallen;
		G3D::Array<boost::shared_ptr<PartInstance> > fallenParts;

		PartInstance::primitivesToParts(world->getTouch(), touchParts);
		PartInstance::primitivesToParts(world->getTouchOther(), touchOtherParts);

		world->computeFallen(fallen);
		PartInstance::primitivesToParts(fallen, fallenParts);
		handleFallenParts(fallenParts);

		for (int i = 0; i < touchParts.size(); ++i)
			touchParts[i]->onTouchThisStep(touchOtherParts[i]);

		raiseDrawChanged();
		return timeInterval;
	}
}
