// 0041ec30 ??$create@VSpecialShape@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VSpecialShape@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/SpecialShape.h"
#include "util/Object.h"

template boost::shared_ptr<RBX::SpecialShape> RBX::Creatable<RBX::Instance>::create<RBX::SpecialShape>();

// 0041ecb0 ?create@Creator@?$FactoryProduct@VSpecialShape@RBX@@VInstance@2@$1?sSpecialShape@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject: explicit template instantiation (template_instances.py, byte-proved standalone)

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::SpecialShape, RBX::Instance, RBX::sSpecialShape>::Creator::create() const;

// 0057ffc0 ??$create@VHole@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VHole@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Feature.h"

template boost::shared_ptr<RBX::Hole> RBX::Creatable<RBX::Instance>::create<RBX::Hole>();

// 0057f310: explicit instantiation of the class the body at 0057f310 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "v8datamodel/Selection.h"
#include "v8datamodel/ModelInstance.h"

template class RBX::FilteredSelection<class RBX::ModelInstance>;

#include "v8datamodel/Sky.h"

// INFERRED: Static initialization generates the target atexit destructor.
RBX::Reflection::BoundProp<RBX::TextureId, 1> RBX::Sky::prop_SkyRt(
    "SkyboxRt",
    "Appearance",
    &RBX::Sky::skyRt,
    RBX::Reflection::PropertyDescriptor::STANDARD
);

// 2008-06 native DataModel::DataModel() 0057b9f0 (inactive) and Creatable<Instance>::create<DataModel> 0057c080.
// Evidence (2008 disassembly; the 2007 donor DataModel.cpp:40 is the same shape): VerbContainer(NULL) at +0x1c8, the
// workspace member (+0x204) created from `this` (create<Workspace> 00576ff0), two GuiRoot creates (0057 7090, +0x21c/+0x224,
// folded with other create<> bodies), guiTarget 0 (+0x22c), forceArrowCursor = 1 (+0x230), uiMessage string (+0x234),
// dirty/renderEnabled 0 (+0x258/+0x259), mutex = shared_ptr(new boost::recursive_mutex) (+0x25c/+0x260), then setName("Level").
// INFERRED: member names/order follow native-headers/v8datamodel/DataModel.h.
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "gui/Gui.h"

namespace RBX
{
	DataModel::DataModel()
		: VerbContainer(NULL),
		  workspace(Creatable<Instance>::create<Workspace>(this)),
		  guiRoot(Creatable<Instance>::create<GuiRoot>()),
		  guiHooks(Creatable<Instance>::create<GuiRoot>()),
		  guiTarget(NULL),
		  forceArrowCursor(true),
		  drawId(0),   // 0057bb3a stores 0 at +0x250 (drawId; tempMetric is +0x254, see 0057a1fa); 2007 donor DataModel.cpp:715
		  dirty(false),
		  renderEnabled(false),
		  mutex(new boost::recursive_mutex)
	{
		setName("Level");
	}
}

// 0057c080: Creatable<Instance>::create<DataModel>() (malloc(0x264), DataModel(), shared_ptr with the Creatable deleter)
template boost::shared_ptr<RBX::DataModel> RBX::Creatable<RBX::Instance>::create<RBX::DataModel>();

// 004d8c90: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/Name.h"

namespace RBX {

template boost::shared_ptr<Sky> Creatable<Instance>::create<Sky>();

}

// 0057b040: real name from the identity registry; body byte-proved against the native headers (named lane)

namespace RBX {

void __thiscall DataModel::onDescendentAdded(Instance* instance)
{
	ServiceProvider::onDescendentAdded(instance);
	setDirty(true);
}

}

// INFERRED: RBX::Workspace::sub_005a0e30 (placeholder name for 005a0e30 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8world/World.h"

void RBX::Workspace::sub_005a0e30()
{
    world->update();
}
