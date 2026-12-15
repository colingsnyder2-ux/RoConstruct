// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /U_RELEASEASSERT /I{headers}/part-embedded /I{headers}/pv-parent
// hand-written 00585630 ModelInstance::ModelInstance(): this unit alone (ctor + the statics it touches), body from AppUnit57C_2008ModelInstance.cpp
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PartInstance.h"
#include "v8world/Primitive.h"
#include "tool/DragUtilities.h"
#include "AppDraw/Draw.h"
#include "v8datamodel/Clothing.h"           // IModelModifier (defined there)
#include <algorithm>

static bool physicalCharacterHacked = false;

namespace RBX
{
#pragma warning (push)
#pragma warning (disable : 4355) // 'this' : used in base member initializer list
	ModelInstance::ModelInstance()   // 00585630 (counted by model-vector-lifetime-trial.json)
		: Base("Model"),
		  modelInPrimary(),
		  primaryPart(NULL),
		  FlagHeight(this, &ModelInstance::computeFlagHeight),
		  LocalGridExtents(this, &ModelInstance::computeLocalGridExtents),
		  WorldGridExtents(this, &ModelInstance::computeWorldGridExtents)
	{
		if (!physicalCharacterHacked)
		{
			const Name& name = Name::declare("PhysicalCharacter", -1);
			AbstractFactoryProduct<Instance>::getCreators()[&name] = &getCreator();
			physicalCharacterHacked = true;
		}
	}
#pragma warning (pop)
}
