// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Workspace.h"
#include "util/MovementKeys.h"
#include "tool/NullTool.h"
#include "tool/ToolsArrow.h"
#include "Network/Players.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Flag.h"
#include "humanoid/Humanoid2008.h"
#include "v8xml/SerializerV2.h"
#include "v8datamodel/Selection.h"
#include "tool/DecalTool.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/Stats.h"

namespace RBX
{
	bool MovementKeys::sub_005a0160() const // 005a0160
	{
		return w || s || a || d;
	}

	bool MovementKeys::any() const // 005a0190
	{
		return up || down || left || right || w || s || a || d || space;
	}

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
			if (model && !Humanoid::modelIsCharacter(model) && !model->findFirstChildOfType<PartInstance>() &&
			    !model->findFirstChildOfType<ModelInstance>())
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
	void Workspace::handleFallenParts(const G3D::Array<boost::shared_ptr<PartInstance> >& fallenParts)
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
	void Workspace::makeJoints(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > instances)
	{
		std::for_each(instances->begin(), instances->end(), &wrapper2<true>);
	}

	// @005a24d0 ?breakJoints@Workspace
	void Workspace::breakJoints(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > instances)
	{
		std::for_each(instances->begin(), instances->end(), &wrapper2<false>);
	}

	Workspace::Workspace(IDataState* dataState)
	    : VerbContainer(NULL),
	      dataState(dataState),
	      unknown0x3cc(NULL),
	      cameraTemplate(Creatable::create<Camera>()),
	      unknown0x410(0.0),
	      unknown0x418(0.0),
	      unknown0x420(0.0),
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
		// (members past +0xb8 are off by 0xc); the hookup is profiling-only and dereferenced a null there.
		// world->getProfileWorldStep().parent = profileWorkspaceStepInner.get();
		profileWorkspaceAssemble->parent = profileWorkspaceStep.get();
		profileRunServiceStepped->parent = profileWorkspaceStep.get();
		profileRunServiceHeartbeat->parent = profileWorkspaceStep.get();
	}

	// @005a28c0 ??1Workspace@RBX@@UAE@XZ (support row here; counted by workspace-lifetime-profiler-notifier-variant.json)
	Workspace::~Workspace() {}

	// @005a05d0 ?insertItems@Workspace
	void Workspace::insertItems(XmlElement* root, std::vector<boost::shared_ptr<Instance> >& instances,
	    InsertMode insertMode, PromptMode promptMode)
	{
		SerializerV2 serializer;
		serializer.loadInstances(root, instances);

		if (instances.size() > 0)
			insertInstances(instances, this, insertMode, promptMode);
	}

	// 005a3540
	void Workspace::insertContent(ContentId contentId, std::vector<boost::shared_ptr<Instance> >& items,
	    InsertMode insertMode, PromptMode promptMode)
	{
		std::auto_ptr<std::istream> stream = ServiceProvider::create<ContentProvider>(this)->getContent(contentId);

		TextXmlParser machine(stream->rdbuf());
		std::auto_ptr<XmlElement> root = machine.parse();

		SerializerV2().loadInstances(root.get(), items);
		if (items.size() > 0)
			insertInstances(items, this, insertMode, promptMode);
	}

	// 005a36e0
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
			    boost::bind(
			        &ScriptContext::addScript, scriptContext, boost::bind(&boost::shared_ptr<Script>::get, _1)));
		}
	}

	// (external linkage there); declared here only, the 2008 insertContent below calls it out of line.
	void append(const boost::shared_ptr<Instance>& item, std::vector<boost::shared_ptr<Instance> >* values);

	// 005a39d0
	boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > Workspace::insertContent(ContentId contentId)
	{
		std::vector<boost::shared_ptr<Instance> > items;
		insertContent(contentId, items, INSERT_TO_TREE, SUPPRESS_PROMPTS);

		boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > values(
		    new std::vector<boost::shared_ptr<Instance> >());

		std::for_each(items.begin(), items.end(), boost::bind(&append, _1, values.get()));
		return values;
	}

	// @005a0660 ?render2d@Workspace
	void Workspace::render2d(Adorn* adorn)
	{
		// INFERRED: target body reads currentCommand directly; accessor adds an assert absent from original code.
		currentCommand.get()->render2d(adorn);
		render2dItems(adorn);
	}
}

// 005a0e40
template G3D::Array<boost::shared_ptr<RBX::PartInstance> >::~Array();

// 005a31b0
template boost::shared_ptr<RBX::Flag> RBX::Creatable<RBX::Instance>::create<RBX::Flag>();
// 005a0930
template const RBX::Reflection::RefType& RBX::Reflection::RefType::singleton<RBX::ModelInstance*>();

// 005a23f0
template struct boost::detail::function::function_obj_invoker0<
    boost::_bi::bind_t<double, boost::_mfi::cmf0<double, RBX::Workspace>,
        boost::_bi::list1<boost::_bi::value<const RBX::Workspace*> > >,
    double>;

template struct boost::detail::function::function_obj_invoker0<
    boost::_bi::bind_t<double, double (*)(RBX::Profiling::CodeProfiler*),
        boost::_bi::list1<boost::_bi::value<RBX::Profiling::CodeProfiler*> > >,
    double>;
template struct boost::detail::function::function_obj_invoker0<
    boost::_bi::bind_t<int, boost::_mfi::cmf1<int, RBX::World, RBX::IWorldStage::MetricType>,
        boost::_bi::list2<boost::_bi::value<const RBX::World*>, boost::_bi::value<RBX::IWorldStage::MetricType> > >,
    int>;
template struct boost::detail::function::functor_manager<
    boost::_bi::bind_t<int, boost::_mfi::cmf1<int, RBX::World, RBX::IWorldStage::MetricType>,
        boost::_bi::list2<boost::_bi::value<const RBX::World*>, boost::_bi::value<RBX::IWorldStage::MetricType> > >,
    std::allocator<boost::function_base> >;

namespace RBX
{
	// INFERRED: 005a05c0, name chosen from the function's behavior, body byte-proved
	Camera* Workspace::getCurrentCamera() const
	{
		// mov eax, dword ptr [ecx + 0x3fc]   ; currentCamera (shared_ptr<Camera>) px, a real field at +0x3fc
		// ret
		return currentCamera.get();
	}

	void Workspace::reset()
	{
		isSimulating = false; // stop() 005a0260, inlined
		getCamera()->autoMode();
		world->reset();
	}
}

#define NATIVE_WORKSPACE_STATSCREATE_PENDING

namespace RBX
{
	GuiResponse Workspace::process(const GuiEvent& event)
	{
		if (event.eventType >= UIEvent::MOUSE_RIGHT_BUTTON_DOWN && event.eventType <= UIEvent::MOUSE_IDLE)
		{
			idleMouseEvent = event;
			idleMouseEvent.eventType = UIEvent::MOUSE_IDLE;
		}
		switch (event.eventType)
		{
		case 12:
		case 13:
			raiseDrawChanged();
			{
				UserInputBase* userInput = event.userInput;
				inMouselookMode = false;
				userInput->setWrapMode(UserInputBase::WRAP_AUTO);
			}
			break;
		case UIEvent::MOUSE_RIGHT_BUTTON_UP: {
			UserInputBase* userInput = event.userInput;
			inMouselookMode = false;
			userInput->setWrapMode(UserInputBase::WRAP_AUTO);
		}
		break;
		case UIEvent::KEY_DOWN:
			currentCommand->onPeekKeyDown(event);
			if (!currentCommand->captured())
				return GuiResponse::notUsed();
			setMouseCommand(currentCommand->onKeyDown(event));
			break;
		case UIEvent::MOUSE_RIGHT_BUTTON_DOWN: {
			UserInputBase* userInput = event.userInput;
			inMouselookMode = true;
			userInput->setWrapMode(UserInputBase::WRAP_CENTER);
		}
		break;
		case UIEvent::MOUSE_LEFT_BUTTON_DOWN:
			if (!currentCommand->captured())
				setMouseCommand(currentCommand->onMouseDown(event));
			break;
		case UIEvent::MOUSE_MOVE:
			if (currentCommand->captured())
				currentCommand->onMouseMove(event);
			else
				currentCommand->onMouseHover(event);
			break;
		case UIEvent::MOUSE_DELTA:
			if (currentCommand->captured())
				currentCommand->onMouseDelta(event);
			break;
		case UIEvent::MOUSE_LEFT_BUTTON_UP:
			setMouseCommand(currentCommand->onMouseUp(event));
			break;
		default:
			return GuiResponse::notUsed();
		}

		Workspace* t = currentCommand->captured() ? this : NULL;

		return GuiResponse::used(t);
	}

	void Workspace::setInMouselookMode(bool value)
	{
		if (ControllerService* controllerService = ServiceProvider::find<ControllerService>(this))
		{
			if (UserInputBase* userInput = controllerService->getHardwareDevice())
			{
				if (value)
				{
					userInput->centerCursor();
					userInput->setWrapMode(UserInputBase::WRAP_CENTER);
				}
				else if (!inMouselookMode)
				{
					userInput->setWrapMode(UserInputBase::WRAP_AUTO);
				}
			}
		}
	}

	void Workspace::onEvent(const RunService*, Heartbeat)
	{
		onMovingHeartbeat();

		if (idleMouseEvent.eventType == UIEvent::MOUSE_IDLE)
			currentCommand->onMouseIdle(idleMouseEvent);

		if (!Network::Players::findLocalCharacter(this))
		{
			if (ControllerService* controllerService = ServiceProvider::find<ControllerService>(this))
			{
				if (UserInputBase* userInput = controllerService->getHardwareDevice())
				{
					MovementKeys keys;
					userInput->getMovementKeys(keys);
					if (keys.any())
						getCamera()->moveWithKeys(keys, unknown0x3cc++);
					else
						unknown0x3cc = 0;
				}
			}
		}
	}

	// INFERRED: render3dAdorn's `if (sel)` is a direct createService(true) 00581cc0 call (no out-of-line conversion);
	template<>
	inline ServiceClient<Selection>::operator Selection*()
	{
		return createService(true);
	}

	void Workspace::setImageServerView(const G3D::Rect2D& viewPortRect)
	{
		verifyCamera();

		HopperBin* superHack = NULL;

		for (size_t i = 0; i < numChildren(); i++)
		{
			HopperBin* hopperBin = dynamic_cast<HopperBin*>(getChild(i));
			ILocation* location = dynamic_cast<ILocation*>(getChild(i));
			IRenderable* renderable = dynamic_cast<IRenderable*>(getChild(i));

			if (location && renderable)
			{
				G3D::CoordinateFrame modelCoord = location->getLocation();
				getCamera()->setImageServerViewNoLerp(modelCoord, viewPortRect);
			}

			if (hopperBin)
				superHack = hopperBin;
		}

		if (superHack)
			superHack->setParent(ServiceProvider::create<StarterPackService>(this));

		imageServerViewHack = (imageServerViewHack <= 0);
	}

	static void DrawAdorn(boost::shared_ptr<Instance> wsi, Adorn* adorn, SelectState selectState, Workspace* workspace)
	{
		if (IRenderable* ir = dynamic_cast<IRenderable*>(wsi.get()))
		{
			if (workspace->contains(wsi.get()))
				ir->render3dSelect(adorn, selectState);
		}
	}

	void Workspace::render3dAdorn(Adorn* adorn)
	{
		verifyCamera();

		viewPort = adorn->getViewport();

		ServiceClient<Selection> sel(this);
		if (sel)
			std::for_each(sel->selection->begin(), sel->selection->end(),
			    boost::bind(&DrawAdorn, _1, adorn, SELECT_NORMAL, this));

		render3dAdornItems(adorn);

		if (showWorldCoord)
		{
			adorn->setObjectToWorldMatrix(G3D::CoordinateFrame());
			adorn->axes(G3D::Color3::red(), G3D::Color3::green(), G3D::Color3::blue(), 50.0f);
		}

		if (showHashGrid)
		{
			adorn->setObjectToWorldMatrix(G3D::CoordinateFrame());
			adorn->box(G3D::AABox(G3D::Vector3(28, 4, 12), G3D::Vector3(32, 8, 16)),
			    G3D::Color4(1.0f, 0.2f, 0.2f, 0.5f), G3D::Color4::zero());
		}
	}

	// @005a3d40 (205 B; INFERRED name startDecalDrag, later Roblox
	void Workspace::startDecalDrag(Decal* decal)
	{
		ServiceClient<Selection> selection(this);
		if (decal)
			selection->setSelection(decal);
		setMouseCommand(new DecalTool(this, decal));
	}

#ifdef NATIVE_WORKSPACE_STATSCREATE_PENDING
	void Workspace::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider)
		{
			Notifier<RunService, Heartbeat>::disconnect(oldProvider->find<RunService>(), this);

			if (statsItem)
			{
				statsItem->setParent(NULL);
				statsItem.reset();
			}
		}

		if (newProvider)
		{
			scriptContext = newProvider->create<ScriptContext>();

			RunService* runService = newProvider->find<RunService>();
			Notifier<RunService, Heartbeat>::connect(runService, this);

			if (Stats::StatsService* stats = newProvider->create<Stats::StatsService>())
			{
				statsItem = Creatable<Instance>::create<WorkspaceStatsItem>(this, world.get(), runService);
				statsItem->setParent(stats);
			}
		}
	}
#endif // NATIVE_WORKSPACE_STATSCREATE_PENDING
}

namespace RBX
{
	namespace Stats
	{
		template<>
		Item* Item::createChildItem<float>(const char* name, boost::function0<float> f)
		{
			boost::shared_ptr<Instance> item =
			    Creatable<Instance>::create<TypedStatsItem<float>, boost::function0<float> >(f);
			Instance* p = item.get();
			{
				std::string s(name);
				p->setName(s);
			}
			p->setParent(this);
			return static_cast<Item*>(p);
		}

		template<>
		Item* Item::createChildItem<double>(const char* name, boost::function0<double> f)
		{
			boost::shared_ptr<Instance> item =
			    Creatable<Instance>::create<TypedStatsItem<double>, boost::function0<double> >(f);
			Instance* p = item.get();
			{
				std::string s(name);
				p->setName(s);
			}
			p->setParent(this);
			return static_cast<Item*>(p);
		}

	}
}
