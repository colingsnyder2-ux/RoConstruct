// 005d2170: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/FlagStandService.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sFlagStandService>();

// 005d7c70: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)

template void RBX::Name::callDoDeclare<RBX::sFlagStandService>();

// 005c10c0 ?create@Creator@?$FactoryProduct@VFlagStand@RBX@@VPartInstance@2@$1?sFlagStand@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject@R: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/PartInstance.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::FlagStand, RBX::PartInstance, RBX::sFlagStand>::Creator::create() const;

// 0045c580 ??$create@VControllerService@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VControllerService@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/UserController.h"

template boost::shared_ptr<RBX::ControllerService> RBX::Creatable<RBX::Instance>::create<RBX::ControllerService>();

#include "v8datamodel/Team.h"

// INFERRED: the disassembly names GameSettings::GameSettings and shared_ptr<Script>
// constructors, which look like identical-code-folded twins of the Team ones.
// The real vendor body is the Creatable<Instance>::create<T>() template:
//     return boost::shared_ptr<T>(new T(), Deleter());
// I assume Team.h declares Creatable<Instance> with that template body, so an
// explicit instantiation produces this function.
// The headers were not visible, so this was not compiled or checked against the bytes.
template boost::shared_ptr<RBX::Team> RBX::Creatable<RBX::Instance>::create<RBX::Team>();

// 005685f0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Camera.h"

template void RBX::Name::callDoDeclare<RBX::sCamera>();

// 2008-06 native Creatable<Instance>::create<X, ...> instances of the GUI hud builders and ForceField (inactive):
// create<ForceField> 0045c580, create<ImageButton, Adorn*, Verb*, const char*> 00601f00,
// create<PercentPanel, Rect::Location, Rect::Location, Vector2> 006021e0, create<ArrowPanel, Adorn*, DataModel*,
// Controller::ControllerType> 00602650, create<ArrowButton, Adorn*, std::string, SDLKey, ControllerType, DataModel*>
// 00657190. The 3- and 5-parameter create forms come from the
// creatable-n-params overlay of util/Object.h (the core header only has 0..2 parameters).
#include "gui/ArrowPanel.h"
#include "gui/WidgetButtons.h"
#include "gui/Gui.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/DataModel.h"

using namespace RBX;
template boost::shared_ptr<ForceField> Creatable<Instance>::create<ForceField>();
template boost::shared_ptr<ImageButton> Creatable<Instance>::create<ImageButton, Adorn*, Verb*, const char*>(Adorn*, Verb*, const char*);
template boost::shared_ptr<PercentPanel> Creatable<Instance>::create<PercentPanel, Rect::Location, Rect::Location, G3D::Vector2>(Rect::Location, Rect::Location, G3D::Vector2);
template boost::shared_ptr<ArrowPanel> Creatable<Instance>::create<ArrowPanel, Adorn*, DataModel*, Controller::ControllerType>(Adorn*, DataModel*, Controller::ControllerType);
template boost::shared_ptr<ArrowButton> Creatable<Instance>::create<ArrowButton, Adorn*, std::string, SDLKey, Controller::ControllerType, DataModel*>(Adorn*, std::string, SDLKey, Controller::ControllerType, DataModel*);
// Deleter::operator() 00405e30 (Instance::predelete(obj) 0055b770, then delete obj) waits on the core v8tree/Instance.h
// declaring `static void predelete(Instance*)` (header proposal; not declared in the native header yet).
