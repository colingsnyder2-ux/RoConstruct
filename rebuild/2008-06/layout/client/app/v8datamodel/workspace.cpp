// 2008-06 native RBX::Workspace members (inactive), original unit v8datamodel/Workspace.cpp, 005a01e0..005a66af in
// the application range 005a0000..005ac000. Built against the committed native v8datamodel/Workspace.h (read-only).
// Verified by tests/record_native_app_unit5a0_2008.py (receipt app-unit5a0-2008-working.json).
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/MouseCommand.h"
#include "tool/NullTool.h"
#include "tool/ToolsArrow.h"
#include "v8datamodel/PVInstance.h"
#include "v8datamodel/PartInstance.h"
#include "Network/Players.h"
#include "script/Script.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Flag.h"
#include "humanoid/Humanoid.h"
#include "v8world/World.h"
#include "v8xml/SerializerV2.h"
#include "v8xml/XmlSerializer.h"

namespace RBX
{
	// @005a01e0 ?askAddChild@Workspace
	bool Workspace::askAddChild(const Instance* instance) const
	{
		return dynamic_cast<const IRenderable*>(instance) != NULL;
	}

	// @005a0210 ?getGCamera@Workspace
	const G3D::GCamera& Workspace::getGCamera() const
	{
		return getCamera()->getGCamera();
	}

	// @005a0220 ?onWrapMouse@Workspace
	void Workspace::onWrapMouse(const G3D::Vector2& wrapMouseDelta)
	{
		getCamera()->onWrapMouse(wrapMouseDelta);
	}

	// @005a0240 ?zoomToExtents@Workspace
	void Workspace::zoomToExtents()
	{
		getCamera()->zoomExtents(viewPort);
	}

	// @005a0260 ?stop@Workspace
	void Workspace::stop()
	{
		isSimulating = false;
		getCamera()->autoMode();
	}

	// @005a0280 ?newNullTool@RBX
	MouseCommand* newNullTool(Workspace* workspace)
	{
		return new NewNullTool(workspace);
	}

	// @005a05a0 ?getCamera@Workspace
	Camera* Workspace::getCamera() const
	{
		return currentCamera ? currentCamera.get() : cameraTemplate.get();
	}

	// @005a0610 ?setNullMouseCommand@Workspace
	void Workspace::setNullMouseCommand()
	{
		stickyCommand.reset();
		currentCommand.reset(newNullTool(this));
	}

	// @005a0530 ?getMyWorkspaceFast@Workspace
	Workspace* Workspace::getMyWorkspaceFast(const Instance* context)
	{
		Instance* parent = context->getParent();
		Instance* parent2 = parent->getParent();
		while (parent2->getParent())
		{
			parent = parent2;
			parent2 = parent2->getParent();
		}
		return static_cast<Workspace*>(parent);
	}

	// @005a0560 ?getMyWorldFast@Workspace
	World* Workspace::getMyWorldFast(const Instance* context)
	{
		return getMyWorkspaceFast(context)->getWorld();
	}

	// @005a2730 ?setDefaultMouseCommand@Workspace
	void Workspace::setDefaultMouseCommand()
	{
		stickyCommand.reset();
		setMouseCommand(NULL);
	}

	// @005a27c0 ?releaseScript@Workspace
	void Workspace::releaseScript(Script* script)
	{
		pendingScripts.erase(script);
	}

	// @005a3380 ?findWorkspace@Workspace
	Workspace* Workspace::findWorkspace(const Instance* context)
	{
		return ServiceProvider::find<Workspace>(context);
	}

	// @005a3390 ?getWorldIfInWorkspace@Workspace
	World* Workspace::getWorldIfInWorkspace(const Instance* context)
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(context);
		if (workspace && (context == workspace || context->isDescendentOf(workspace)))
			return workspace->getWorld();
		else
			return NULL;
	}

	// @005a33d0 ?contextInWorkspace@Workspace
	bool Workspace::contextInWorkspace(const Instance* context)
	{
		return getWorkspaceIfInWorkspace(context) != NULL;
	}

	// @005a3410 ?getWorkspaceIfInWorkspace@Workspace
	Workspace* Workspace::getWorkspaceIfInWorkspace(const Instance* context)
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(context);
		if (workspace && (context == workspace || context->isDescendentOf(workspace)))
			return workspace;
		else
			return NULL;
	}

	// @005a0740 ?scriptShouldRun@Workspace
	IScriptOwner* Workspace::scriptShouldRun(Script* script)
	{
		bool shouldRun;
		if (dynamic_cast<LocalScript*>(script) == NULL)
		{
			shouldRun = Network::Players::backendProcessing(this, true);
		}
		else
		{
			ModelInstance* character = Network::Players::findLocalCharacter(this);
			shouldRun = character && script->isDescendentOf(character);
		}
		return shouldRun ? this : NULL;
	}

	// @005a1b90 ?onChildChanged@Workspace
	void Workspace::onChildChanged(Instance* instance, const PropertyChanged& event)
	{
		Instance::onChildChanged(instance, event);
		raiseDrawChanged();
	}

	// @005a1bc0 ?onDescendentRemoving@Workspace
	void Workspace::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		IRenderable* renderable = dynamic_cast<IRenderable*>(instance.get());
		if (renderable)
			onRemoving(renderable);

		RootInstance::onDescendentRemoving(instance);
		raiseDrawChanged();
	}

	// @005a1c20 ?onDescendentAdded@Workspace
	void Workspace::onDescendentAdded(Instance* instance)
	{
		RootInstance::onDescendentAdded(instance);
		raiseDrawChanged();

		IRenderable* renderable = dynamic_cast<IRenderable*>(instance);
		if (renderable)
			onAdded(renderable);

		PVInstance* pvInstance = dynamic_cast<PVInstance*>(instance);
		if (pvInstance && pvInstance->getLegacyOffset())
		{
			pvInstance->legacyTraverseState(G3D::CoordinateFrame());
			pvInstance->clearLegacyOffset();
			if (legacyOffset)
				legacyOffset.reset();
		}
	}

	// @005a1fc0 ?setMouseCommand@Workspace
	void Workspace::setMouseCommand(MouseCommand* newMouseCommand)
	{
		if (!newMouseCommand)
		{
			if (!stickyCommand.get() || (newMouseCommand = stickyCommand->isSticky(), !newMouseCommand))
			{
				if (!Network::Players::findLocalPlayer(this))
					newMouseCommand = new ArrowTool(this);
				else
					newMouseCommand = newNullTool(this);
			}
		}

		if (newMouseCommand != currentCommand.get())
		{
			currentCommand.reset(newMouseCommand);

			MouseCommand* sticky = newMouseCommand->isSticky();
			if (sticky)
				stickyCommand.reset(sticky);

			Notifier<Workspace, ToolChanged>::raise(ToolChanged());
		}
	}
	// @005a1ce0 ?clearEmptiedModels@RBX
	void clearEmptiedModels(boost::shared_ptr<Instance> test, Instance* parent)
	{
		if (test.get() != parent)
		{
			ModelInstance* model = dynamic_cast<ModelInstance*>(test.get());
			if (model && !Humanoid::modelIsCharacter(model) && !model->findFirstChildOfType<PartInstance>() && !model->findFirstChildOfType<ModelInstance>())
			{
				boost::shared_ptr<Instance> oldParent = shared_from(model->getParent());
				model->setParent(NULL);
				clearEmptiedModels(oldParent, parent);
			}

			Flag* flag = dynamic_cast<Flag*>(test.get());
			if (flag && !flag->findFirstChildOfType<PartInstance>())
			{
				boost::shared_ptr<Instance> oldParent = shared_from(flag->getParent());
				flag->setParent(NULL);
				clearEmptiedModels(oldParent, parent);
			}
		}
	}

	// @005a1e80 ?handleFallenParts@Workspace
	void Workspace::handleFallenParts(const G3D::Array<boost::shared_ptr<PartInstance>>& fallenParts)
	{
		for (int i = 0; i < fallenParts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = fallenParts[i];

			boost::shared_ptr<Instance> oldParent = shared_from(part->getParent());
			part->setParent(NULL);
			clearEmptiedModels(oldParent, this);
		}
	}

	// @005a2760 ?runScript@Workspace
	void Workspace::runScript(Script* script, ScriptContext* context)
	{
		if (Network::Players::backendProcessing(this, true) && !isSimulating)
			pendingScripts.insert(script);
		else
			context->addScript(script);
	}

	// @005a0d90 ?findTopInstance@Workspace
	Instance* Workspace::findTopInstance(Instance* instance)
	{
		Instance* workspace = instance->getParent();
		Instance* data = workspace->getParent();
		while (data->getParent())
		{
			workspace = data;
			data = data->getParent();
		}
		while (instance->getParent() != workspace)
			instance = instance->getParent();
		return instance;
	}

	// @005a0de0 ?joinAllHack@Workspace
	void Workspace::joinAllHack()
	{
		world->joinAll();
	}

	template<bool isJoin>
	static void wrapper(Instance* instance)
	{
		PartInstance* part = dynamic_cast<PartInstance*>(instance);
		if (part)
		{
			if (isJoin)
				part->join();
			else
				part->destroyJoints();
		}
		else
		{
			instance->for_eachChild(&wrapper<isJoin>);
		}
	}

	template<bool isJoin>
	static void wrapper2(boost::shared_ptr<Instance> instance)
	{
		wrapper<isJoin>(instance.get());
	}

	// @005a2420 ?makeJoints@Workspace
	void Workspace::makeJoints(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance>>> instances)
	{
		std::for_each(instances->begin(), instances->end(), &wrapper2<true>);
	}

	// @005a24d0 ?breakJoints@Workspace
	void Workspace::breakJoints(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance>>> instances)
	{
		std::for_each(instances->begin(), instances->end(), &wrapper2<false>);
	}

	// @005a4d90 ??0Workspace@RBX@@QAE@PAVIDataState@1@@Z: not a row of this unit (counted by
	// workspace-lifetime-profiler-notifier-variant.json). Defined here so that the unit emits the Workspace vtables,
	// their inline virtuals and adjustor thunks and the NonFactoryProduct / DescribedNonCreatable constructors, as the
	// original unit does. Same body as native-classes/WorkspaceLifetime.cpp.
	Workspace::Workspace(IDataState* dataState)
		: VerbContainer(NULL),
		  dataState(dataState),
		  unknown0x3cc(NULL),
		  cameraTemplate(Creatable::create<Camera>()),
		  unknown0x410(0.0), unknown0x418(0.0), unknown0x420(0.0),
		  profileWorkspaceStep(new Profiling::CodeProfiler("DataModel Step")),
		  profileWorkspaceStepInner(new Profiling::CodeProfiler("Workspace Step")),
		  profileWorkspaceAssemble(new Profiling::CodeProfiler("Workspace Assemble")),
		  profileRunServiceStepped(new Profiling::CodeProfiler("RunService Stepped")),
		  profileRunServiceHeartbeat(new Profiling::CodeProfiler("RunService Heartbeat")),
		  arrowCameraControls(false),
		  inMouselookMode(false),
		  isSimulating(false),
		  scriptContext(NULL),
		  imageServerViewHack(0)
	{
		RBXASSERT(dataState);

		setName("Workspace");

		profileWorkspaceStepInner->parent = profileWorkspaceStep.get();
		// PARKED (donor-free boot): the World profiler member is at a different offset in the exe than this unit's World.h assumes
		// (members past +0xb8 are off by 0xc); the hookup is profiling-only and dereferenced a null there.
		// world->getProfileWorldStep().parent = profileWorkspaceStepInner.get();
		profileWorkspaceAssemble->parent = profileWorkspaceStep.get();
		profileRunServiceStepped->parent = profileWorkspaceStep.get();
		profileRunServiceHeartbeat->parent = profileWorkspaceStep.get();
	}

	// @005a28c0 ??1Workspace@RBX@@UAE@XZ (support row here; counted by workspace-lifetime-profiler-notifier-variant.json)
	Workspace::~Workspace()
	{
	}

	// @005a05d0 ?insertItems@Workspace
	void Workspace::insertItems(XmlElement* root, std::vector<boost::shared_ptr<Instance>>& instances, InsertMode insertMode, PromptMode promptMode)
	{
		SerializerV2 serializer;
		serializer.loadInstances(root, instances);

		if (instances.size() > 0)
			insertInstances(instances, this, insertMode, promptMode);
	}

	// 005a3540 (placeholder func_005a3540, `ret 0x2c`: ContentId by value 0x20 + items + insertMode + promptMode; caller
	// 005a39d0): ServiceProvider::create<ContentProvider> 00465210, getContent 00561f20, TextXmlParser 00415350 on the
	// stream's rdbuf, parse 0058f6c0, SerializerV2::loadInstances 00593250, insertInstances 005911d0, ~XmlElement
	// 00413a70, ~TextXmlParser 004147c0. Statement shape of the 2007 analog, which reads the ContentProvider singleton
	// instead of the service.
	void Workspace::insertContent(ContentId contentId, std::vector<boost::shared_ptr<Instance>>& items, InsertMode insertMode, PromptMode promptMode)
	{
		std::auto_ptr<std::istream> stream = ServiceProvider::create<ContentProvider>(this)->getContent(contentId);

		TextXmlParser machine(stream->rdbuf());
		std::auto_ptr<XmlElement> root = machine.parse();

		SerializerV2().loadInstances(root.get(), items);
		if (items.size() > 0)
			insertInstances(items, this, insertMode, promptMode);
	}

	// 005a36e0 (placeholder func_005a36e0): isSimulating +0x3d0, getCamera through the ICameraOwner subobject +0x288,
	// Camera::alwaysMode 005cc000, scriptContext +0x3f4, pendingScripts +0x3d4 copied into a vector of shared_from
	// 00618a40 (push_back 00420110), cleared, then std::for_each 005a2800 (placeholder func_005a2800) of
	// ScriptContext::addScript 005b06c0 over shared_ptr<Script>::get (0071f210). Statement shape of the 2007 analog.
	void Workspace::start()
	{
		isSimulating = true;
		getCamera()->alwaysMode();

		if (scriptContext)
		{
			std::vector<boost::shared_ptr<Script> > startScripts;

			std::set<Script*>::const_iterator iter = pendingScripts.begin();
			std::set<Script*>::const_iterator end = pendingScripts.end();
			while (iter != end)
			{
				startScripts.push_back(shared_from(*iter));
				++iter;
			}

			pendingScripts.clear();

			std::for_each(startScripts.begin(), startScripts.end(),
				boost::bind(&ScriptContext::addScript, scriptContext, boost::bind(&boost::shared_ptr<Script>::get, _1)));
		}
	}

	// 005a36d0 ?append@RBX@@YAXABV?$shared_ptr@VInstance@RBX@@@boost@@PAV?$vector@...@std@@@Z: the donor file helper
	// (openrbx Workspace.cpp `static void append`). Its body is defined in native-classes/Inferred_005a36d0.cpp
	// (external linkage there); declared here only, the 2008 insertContent below calls it out of line.
	void append(const boost::shared_ptr<Instance>& item, std::vector<boost::shared_ptr<Instance> >* values);

	// 005a39d0 (414 B, `ret 0x24`, registry placeholder func_005a39d0): the "InsertContent" reflection target (static
	// initializer 007f4d73 pushes it into BoundFuncDesc ctor 005a4420). Calls insertContent(contentId, items, 1, 1)
	// 005a3540, new vector (0x18, 004293d0), shared_ptr ctor 0049a6c0, then append 005a36d0 per item. Statement shape
	// of the 2007 analog (openrbx Workspace.cpp 0x005b7650).
	boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > Workspace::insertContent(ContentId contentId)
	{
		std::vector<boost::shared_ptr<Instance> > items;
		insertContent(contentId, items, INSERT_TO_TREE, SUPPRESS_PROMPTS);

		boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > values(new std::vector<boost::shared_ptr<Instance> >());

		std::for_each(items.begin(), items.end(), boost::bind(&append, _1, values.get()));
		return values;
	}

	// @005a0660 ?render2d@Workspace
	void Workspace::render2d(Adorn* adorn)
	{
		getCurrentMouseCommand()->render2d(adorn);
		render2dItems(adorn);
	}
}
// template rows emitted in this unit (address hints for the probe):
// @005a1530 ?raise@?$Notifier@VWorkspace@RBX@@VToolChanged@2@@RBX@@IBEXVToolChanged@2@@Z
// @005a16b0 ??$findFirstChildOfType@VPartInstance@RBX@@@Instance@RBX@@QBEPAVPartInstance@1@XZ
// @005a1750 ??$findFirstChildOfType@VModelInstance@RBX@@@Instance@RBX@@QBEPAVModelInstance@1@XZ
// @005a1910 ??$wrapper@$00@RBX
// @005a1950 ??$wrapper@$0A@@RBX
// @005a2290 ??$wrapper2@$00@RBX
// @005a2330 ??$wrapper2@$0A@@RBX
// @005a4280 ??0?$DescribedNonCreatable@VWorkspace@RBX
// @005a3b70 ?classDescriptor@?$Described@VWorkspace@RBX
// @005a07b0 ??0?$NonFactoryProduct@VRootInstance@RBX
// @005a17f0 ?getClassName@?$NonFactoryProduct@VRootInstance@RBX

// 005a0e40 (placeholder func_005a0e40, 113 B): G3D::Array<shared_ptr<PartInstance> >::~Array (8-byte elements: each
// shared_ptr released, System::alignedFree 00507d20, data / num / numAllocated zeroed), emitted after joinAllHack
// 005a0de0 for the three part Arrays of Workspace::step 005a2580 (005a26cb / 005a26f6 / 005a2707 and its unwind
// funclets 007d2a40..007d2a58). step itself stays out: the 2008 body takes two arguments (`ret 8`) where the read-only
// Workspace.h declares step(float).
template G3D::Array<boost::shared_ptr<RBX::PartInstance> >::~Array();

// 005a31b0 (122 B, placeholder func_005a31b0): Creatable<Instance>::create<Flag>(): malloc 0x298, Flag::Flag 00619820
// with the most-derived flag (push 1), shared_ptr<Flag>(p, Deleter) 005a3100. Only caller the FactoryProduct<Flag>
// Creator::create 005a3230 (vtable 00833ac0, RTTI .?AVCreator@?$FactoryProduct@VFlag@RBX@@...), which sits in this
// unit's range: the original Workspace.cpp emitted the Flag creator COMDATs (it includes v8datamodel/Flag.h).
template boost::shared_ptr<RBX::Flag> RBX::Creatable<RBX::Instance>::create<RBX::Flag>();
// 005a0930 ??$singleton@PAVModelInstance@RBX@@@RefType@Reflection@RBX@@SAABV012@XZ (registry name): the function-local
// static RefType at 00976a58 (guard 00976a68), Type constructor 004897a0 ("Object", typeid(RefType) 00934d40, "Ref"),
// vtable 0082144c, atexit 007fe0a0. Its static and guard sit between the other Workspace-unit statics.
template const RBX::Reflection::RefType& RBX::Reflection::RefType::singleton<RBX::ModelInstance*>();

// 005a23f0 (registry placeholder func_005a23f0): the invoker of boost::function0<double> over
// bind(&Workspace::<double getter> const, const Workspace*): the boost::function vtable 00833908 {manager 005a1380, invoker
// 005a23f0}, stored by function0<double>::assign_to 005a2860 (the manager compares typeid 0094ba80
// `bind_t<double, cmf0<double, Workspace>, list1<value<const Workspace*> > >`). Its real users are the WorkspaceStatsItem
// constructor 005a5c90 child items (FPS ...) of this unit (005a6509 .. 005a65e7 call 005a2860), not recovered yet
// (stats/WorkspaceStatsItem.h), so the template instance is emitted by explicit instantiation. The member pointer call
// goes through the Workspace virtual base pointer at +0x134.
#include <boost/function.hpp>
#include <boost/bind.hpp>

template struct boost::detail::function::function_obj_invoker0<boost::_bi::bind_t<double, boost::_mfi::cmf0<double, RBX::Workspace>, boost::_bi::list1<boost::_bi::value<const RBX::Workspace*> > >, double>;

// Batch 51: the two sibling invokers of the same WorkspaceStatsItem constructor 005a5c90, identified by the typeids
// their managers compare (boost::function vtables {manager, invoker}):
//   005a19e0 (vtable 008338d8 {005a11c0, 005a19e0}, typeid 0094b730
//     `bind_t<double, double (*)(Profiling::CodeProfiler*), list1<value<Profiling::CodeProfiler*> > >`): the "FPS"
//     child item, donor Workspace.cpp `boost::bind(&getFPS, workspace->profileWorkspaceStep.get())` (bound at 005a5d87
//     with Workspace +0x428 and the free function 005a02e0). Body: forward the bound pointer, tail-jump the function.
//   005a23d0 (vtable 008338f8 {005a12e0, 005a23d0}, typeid 0094b940
//     `bind_t<int, cmf1<int, World, IWorldStage::MetricType>, list2<value<const World*>, value<MetricType> > >`): the
//     "CtctStageCtcts" .. "MaxTreeDepth" items, `boost::bind(&World::getMetric, world, IWorldStage::...)` (function0<int>
//     constructor 005a2f50, called at 005a60e9 / 005a613b / 005a618d / 005a61df).
#include "util/Profiling.h"

template struct boost::detail::function::function_obj_invoker0<boost::_bi::bind_t<double, double (*)(RBX::Profiling::CodeProfiler*), boost::_bi::list1<boost::_bi::value<RBX::Profiling::CodeProfiler*> > >, double>;
template struct boost::detail::function::function_obj_invoker0<boost::_bi::bind_t<int, boost::_mfi::cmf1<int, RBX::World, RBX::IWorldStage::MetricType>, boost::_bi::list2<boost::_bi::value<const RBX::World*>, boost::_bi::value<RBX::IWorldStage::MetricType> > >, int>;
template struct boost::detail::function::functor_manager<boost::_bi::bind_t<int, boost::_mfi::cmf1<int, RBX::World, RBX::IWorldStage::MetricType>, boost::_bi::list2<boost::_bi::value<const RBX::World*>, boost::_bi::value<RBX::IWorldStage::MetricType> > >, std::allocator<boost::function_base> >;

#include "v8datamodel/DataModel.h"
#include "tool/MegaDragger.h"
#include "tool/AxisMoveTool.h"
#include "tool/AxisMoveGrid.h"
#include "StandardVerbs.h"

namespace RBX {
char sAxisMoveTool[] = "AxisMove";
AxisMoveTool::AxisMoveTool(Workspace* w) : Named<ArrowToolBase, sAxisMoveTool>(w), cursor("ArrowCursor"), dragging(false) {}
template<> MouseCommand* TToolVerb<AxisMoveTool, RunStateVerb>::newMouseCommand() {
    return new AxisMoveTool(dataModel->getWorkspace());
}
template<> const Name& Named<ArrowToolBase, sAxisMoveTool>::getName() const { return NativeToolName<AxisMoveTool>::get(); }
}

#include "tool/ModelTools.h"

namespace RBX {
template<> MouseCommand* TToolVerb<AnchorTool, RunStateVerb>::newMouseCommand()
{
    return new AnchorTool(dataModel->getWorkspace());
}

template<> MouseCommand* TToolVerb<LockTool, RunStateVerb>::newMouseCommand()
{
    return new LockTool(dataModel->getWorkspace());
}
}

#include "v8datamodel/ToolsPart.h"

namespace RBX {
template<> MouseCommand* TToolVerb<FillTool, RunStateVerb>::newMouseCommand() { return new FillTool(dataModel->getWorkspace()); }
template<> MouseCommand* TToolVerb<DropperTool, RunStateVerb>::newMouseCommand() { return new DropperTool(dataModel->getWorkspace()); }
template<> MouseCommand* TToolVerb<ModelSetPrimaryPartTool, RunStateVerb>::newMouseCommand() { return new ModelSetPrimaryPartTool(dataModel->getWorkspace()); }
}

#include "tool/SurfaceTool.h"

namespace RBX {
SurfaceTool::SurfaceTool(Workspace* workspace) : MouseCommand(workspace), surface(NULL) {}
}

#undef _RELEASEASSERT
#include "tool/SurfaceTools.h"

namespace RBX {
#define RBX_SURFACE_FACTORY(T) \
template<> MouseCommand* TToolVerb<T, RunStateVerb>::newMouseCommand() { return new T(dataModel->getWorkspace()); } \
template<> const Name& Named<SurfaceTool, s##T>::getName() const { return NativeToolName<T>::get(); }
RBX_SURFACE_FACTORY(GlueTool)
RBX_SURFACE_FACTORY(WeldTool)
RBX_SURFACE_FACTORY(StudsTool)
RBX_SURFACE_FACTORY(InletTool)
RBX_SURFACE_FACTORY(HingeTool)
RBX_SURFACE_FACTORY(RightMotorTool)
RBX_SURFACE_FACTORY(LeftMotorTool)
RBX_SURFACE_FACTORY(OscillateMotorTool)
#undef RBX_SURFACE_FACTORY
}

#undef _RELEASEASSERT
#include "tool/BasicMouseTools.h"
#include "tool/FlatTool.h"

namespace RBX {
template<> MouseCommand* TToolVerb<CloneTool, RunStateVerb>::newMouseCommand() { return new CloneTool(dataModel->getWorkspace()); }
template<> MouseCommand* TToolVerb<FlatTool, RunStateVerb>::newMouseCommand() { return new FlatTool(dataModel->getWorkspace()); }
template<> MouseCommand* TToolVerb<GameTool, RunStateVerb>::newMouseCommand() { return new GameTool(dataModel->getWorkspace()); }
template<> MouseCommand* TToolVerb<GrabTool, RunStateVerb>::newMouseCommand() { return new GrabTool(dataModel->getWorkspace()); }
template<> MouseCommand* TToolVerb<HammerTool, RunStateVerb>::newMouseCommand() { return new HammerTool(dataModel->getWorkspace()); }
template<> MouseCommand* TToolVerb<LaserTool, RunStateVerb>::newMouseCommand() { return new LaserTool(dataModel->getWorkspace()); }
}

#include "v8datamodel/ModelInstance.h"

namespace RBX {

extern template boost::shared_ptr<ModelInstance> Creatable<Instance>::create<ModelInstance>();

boost::shared_ptr<ModelInstance> Workspace::group(std::vector<boost::shared_ptr<Instance> >::const_iterator first,
                                                   std::vector<boost::shared_ptr<Instance> >::const_iterator last) {
    boost::shared_ptr<ModelInstance> result = Creatable<Instance>::create<ModelInstance>();
    result->setParent(this);
    for (; first != last; ++first) (*first)->setParent(result.get());
    return result;
}

}

#include "v8datamodel/Selection.h"

namespace RBX {

void Workspace::selectAll()
{
    ServiceClient<Selection> selection(this);
    selection->clearSelection();
    for (unsigned int i = 0; i < numChildren(); ++i) {
        Instance* child = getChild(i);
        if (dynamic_cast<IRenderable*>(child) && !PartInstance::getLocked(child))
            selection->addToSelection(child);
    }
}

}

#undef _RELEASEASSERT
// 2008-06 native rows of the v8datamodel/Workspace.cpp unit inside the application range 005a4000..005a8000
// (inactive). Verified by tests/record_native_app_unit5a4.py (receipt app-unit5a4-working.json). Built against the
// committed native v8datamodel/Workspace.h, v8datamodel/Camera.h and reflection/*.h, all read-only.
//
// Evidence: the static initializers 007f4d60 / 007f4da0 / 007f4de0 / 007f4e20 / 007f4e60 / 007f4ea0 of this unit
// construct one reflection descriptor each, in this order, with the member-function address as an immediate:
//   "InsertContent" (arg "url")      insertContent 005a39d0      BoundFuncDesc<..., 1> ctor 005a4420
//   "MakeJoints" (arg "objects")     makeJoints 005a2420         BoundFuncDesc<..., 1> ctor 005a46a0
//   "BreakJoints" (arg "objects")    breakJoints 005a24d0        (same instantiation)
//   "SetPhysicsThrottleEnabled"      (arg "value", ICF-folded pointer 0070bdf0) BoundFuncDesc<void(bool), 1> 005a4860
//   "ZoomToExtents"                  zoomToExtents 005a0240      BoundFuncDesc<void(), 0> ctor 005a4a00
//   "CurrentCamera" (category "Data") RefPropDescriptor<Workspace, Camera> ctor 005a3be0, object 009769d8
// Each BoundFuncDesc stores the 12-byte member pointer at +0x38..+0x40 (Workspace has virtual bases; the call adjusts
// through the vbtable at Workspace+0x134). setCamera 005a5200 compares with currentCamera (+0x3fc), assigns
// shared_from(value) and raises the CurrentCamera property (push 009769d8; Instance::raisePropertyChanged 0040db00);
// the 2008 body does not reparent the old camera (the donor does).

namespace RBX
{
	// rows: ctor 005a4420, execute 005a45b0, call<shared_ptr<const Instances> > 005a44d0
	static Reflection::BoundFuncDesc<Workspace, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(ContentId), 1> func_insertContent(&Workspace::insertContent, "InsertContent", "url", Reflection::FunctionDescriptor::AnyCaller);
	// rows: ctor 005a46a0 (execute 005a4750 is a near miss, see the receipt)
	static Reflection::BoundFuncDesc<Workspace, void(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >), 1> func_makeJoints(&Workspace::makeJoints, "MakeJoints", "objects", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<Workspace, void(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >), 1> func_breakJoints(&Workspace::breakJoints, "BreakJoints", "objects", Reflection::FunctionDescriptor::AnyCaller);
	// rows: ctor 005a4860, execute 005a4910
	static Reflection::BoundFuncDesc<Workspace, void(bool), 1> func_setPhysicsThrottleEnabled(&Workspace::setThrottleEnabled, "SetPhysicsThrottleEnabled", "value", Reflection::FunctionDescriptor::AnyCaller);
	// rows: ctor 005a4a00, execute 005a4a80
	static Reflection::BoundFuncDesc<Workspace, void(), 0> func_zoomToExtents(&Workspace::zoomToExtents, "ZoomToExtents", Reflection::FunctionDescriptor::AnyCaller);

	// ctor 005a3be0 (app-unit5a0's range; support body here, not counted)
	Reflection::RefPropDescriptor<Workspace, Camera> currentCameraProxyProp("CurrentCamera", "Data", &Workspace::getCamera, &Workspace::setCamera, Reflection::PropertyDescriptor::STANDARD);

	// @005a5200 ?setCamera@Workspace@RBX@@QAEXPAVCamera@2@@Z
	void Workspace::setCamera(Camera* value)
	{
		if (value != currentCamera.get())
		{
			currentCamera = shared_from(value);
			raisePropertyChanged(currentCameraProxyProp);
		}
	}
}

namespace RBX {
namespace Profiling {
class Profiler;
class CodeProfiler;
}
}

// INFERRED: Bound function and argument occupy offsets 0 and 4.
struct BoundFunction {
    double (__cdecl *function)(const RBX::Profiling::Profiler*);
    RBX::Profiling::CodeProfiler* argument;
};

extern "C" double __cdecl fn_005a19e0(BoundFunction* f)
{
    return f->function(reinterpret_cast<const RBX::Profiling::Profiler*>(f->argument));
}

#include <afxwin.h>
#include <algorithm>
#include "CWorkspace.h"

void __cdecl collectSelection(XmlElement* root, boost::shared_ptr<RBX::Instance> instance);

std::auto_ptr<XmlElement> CWorkspace::writeXmlSelection() {
    std::auto_ptr<XmlElement> result(SerializerV2::newRootElement());
    RBX::DataModel::Lock lock(dataModel);
    RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(dataModel ? dataModel->getWorkspace() : 0);
    std::for_each(selection->selection->begin(), selection->selection->end(), boost::bind(&collectSelection, result.get(), _1));
    return result;
}

void __cdecl collectSelection(XmlElement* root, boost::shared_ptr<RBX::Instance> instance) {
    if (XmlElement* node = instance->write())
        root->addChild(node);
}

// INFERRED: sub_005a1910 (placeholder name for 005a1910 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8tree/Instance.h"
#include "V8DataModel/PartInstance.h"

void __cdecl sub_005a1910(RBX::Instance* instance)
{
    if (RBX::PartInstance* part = dynamic_cast<RBX::PartInstance*>(instance))
        part->join();
    else
        instance->for_eachChild(&sub_005a1910);
}

#include "v8datamodel/Surface.h"
#include "util/Sound.h"

namespace RBX {
#define RBX_SURFACE_CURSOR(Class, Cursor) \
const std::string Class::getCursorName() const { return Cursor; } \
MouseCommand* Class::isSticky() const { return new Class(workspace); }

RBX_SURFACE_CURSOR(GlueTool, "GlueCursor")
void GlueTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->flat(); surface->setSurfaceType(GLUE); surface->getPartInstance()->join(); ServiceProvider::create<Soundscape::SoundService>(reinterpret_cast<Instance*>(workspace))->playSound(PING_SOUND); }
RBX_SURFACE_CURSOR(WeldTool, "WeldCursor")
void WeldTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->flat(); surface->setSurfaceType(WELD); surface->getPartInstance()->join(); ServiceProvider::create<Soundscape::SoundService>(reinterpret_cast<Instance*>(workspace))->playSound(PING_SOUND); }
RBX_SURFACE_CURSOR(StudsTool, "StudsCursor")
void StudsTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->flat(); surface->setSurfaceType(STUDS); surface->getPartInstance()->join(); ServiceProvider::create<Soundscape::SoundService>(reinterpret_cast<Instance*>(workspace))->playSound(PING_SOUND); }
RBX_SURFACE_CURSOR(InletTool, "InletCursor")
void InletTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->flat(); surface->setSurfaceType(INLET); surface->getPartInstance()->join(); ServiceProvider::create<Soundscape::SoundService>(reinterpret_cast<Instance*>(workspace))->playSound(PING_SOUND); }
RBX_SURFACE_CURSOR(HingeTool, "HingeCursor")
void HingeTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->setSurfaceType(ROTATE); surface->setSurfaceInput(Controller::NO_INPUT); surface->setParamA(0.0f); surface->setParamB(0.0f); surface->getPartInstance()->join(); }
#undef RBX_SURFACE_CURSOR

#define RBX_MOTOR_TOOL(Class, Input) \
const std::string Class::getCursorName() const { return "MotorCursor"; } \
MouseCommand* Class::isSticky() const { return NULL; } \
void Class::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->setSurfaceType(ROTATE_V); surface->setSurfaceInput(Input); surface->setParamA(-0.1f); surface->setParamB(0.1f); surface->getPartInstance()->join(); }
RBX_MOTOR_TOOL(RightMotorTool, Controller::RIGHT_TRACK_INPUT)
RBX_MOTOR_TOOL(LeftMotorTool, Controller::LEFT_TRACK_INPUT)
RBX_MOTOR_TOOL(OscillateMotorTool, Controller::SIN_INPUT)
#undef RBX_MOTOR_TOOL
}

#include <afxdisp.h>

extern void __cdecl reportWorkspaceStatus(unsigned short, const char*);

void __cdecl reportWorkspaceHResult(int severity, HRESULT code, const char* file, int line) {
    COleException error;
    char buffer[1024];
    error.m_sc = code;
    error.COleException::GetErrorMessage(buffer, 1024, 0);
    CStringA message;
    message.Format("HRESULT = %d: %s\n%s(%d)", code, buffer, file, line);
    reportWorkspaceStatus((unsigned short)severity, message);
}
