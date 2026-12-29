// Workspace.cpp
// Workspace service, surfaces, history, verbs, and Lua ScriptContext.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Workspace.h"
#include "StandardVerbs.h"
#include "tool/ModelTools.h"
#include "v8world/SleepStage.h"
#include "v8datamodel/ToolsPart.h"
#include "tool/SurfaceTools.h"
#include "tool/BasicMouseTools.h"
#include "tool/FlatTool.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/GameSettings.h"
#include "tool/NullTool.h"
#include "tool/ResizeTool.h"
#include "tool/ShootTools.h"
#include <afxdisp.h>
#include "util/Http.h"
#include "v8datamodel/UserController.h"
#include "Network/Players.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Flag.h"
#include "humanoid/Humanoid.h"
#include "v8xml/SerializerV2.h"
#include "tool/DecalTool.h"
#include "v8datamodel/JointsService.h"
#include "v8tree/ServiceFind.h"
#include "v8tree/InstanceAncestry.h"
#include "v8kernel/Kernel.h"
#include "v8datamodel/DataModel.h"
#include "tool/AxisMoveTool.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/HistoryRecord.h"
#include "v8datamodel/Lighting.h"
#include "DHTMLWindowService.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/DebugSettings.h"
#include "RenderLib/RenderSpecData.h"
#include "util/Sound.h"
#include "CRenderSettings.h"
#include "GlobalSettingsValues.h"
#include <setupapi.h>
#include <G3D/RegistryUtil.h>
#include "util/FileSystem.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/Explosion.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"

namespace RBX
{
	static Reflection::BoundFuncDesc<Workspace,
	    boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(ContentId), 1>
	    func_insertContent(
	        &Workspace::insertContent, "InsertContent", "url", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<Workspace,
	    void(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >), 1>
	    func_makeJoints(&Workspace::makeJoints, "MakeJoints", "objects", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<Workspace,
	    void(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >), 1>
	    func_breakJoints(&Workspace::breakJoints, "BreakJoints", "objects", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<Workspace, void(bool), 1> func_setPhysicsThrottleEnabled(
	    &Workspace::setThrottleEnabled, "SetPhysicsThrottleEnabled", "value",
	    Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<Workspace, void(), 0> func_zoomToExtents(
	    &Workspace::zoomToExtents, "ZoomToExtents", Reflection::FunctionDescriptor::AnyCaller);

	Reflection::RefPropDescriptor<Workspace, Camera> currentCameraProxyProp("CurrentCamera", "Data",
	    &Workspace::getCurrentCamera, &Workspace::setCamera, Reflection::PropertyDescriptor::STANDARD);

	// Sets the current camera and notifies on change.
	void Workspace::setCamera(Camera* value)
	{
		if (value != currentCamera.get())
		{
			currentCamera = shared_from(value);
			raisePropertyChanged(currentCameraProxyProp);
		}
	}

#define RBX_SURFACE_NAME(T) \
	template <> \
	const Name& Named<SurfaceTool, s##T>::getName() const \
	{ \
		return NativeToolName<T>::get(); \
	}
	RBX_SURFACE_NAME(GlueTool)
	RBX_SURFACE_NAME(WeldTool)
	RBX_SURFACE_NAME(StudsTool)
	RBX_SURFACE_NAME(InletTool)
	RBX_SURFACE_NAME(HingeTool)
	RBX_SURFACE_NAME(RightMotorTool)
	RBX_SURFACE_NAME(LeftMotorTool)
	RBX_SURFACE_NAME(OscillateMotorTool)

	// Selects every visible, unlocked child of the workspace.
	void Workspace::selectAll()
	{
		ServiceClient<Selection> selection(this);
		selection->clearSelection();
		for (unsigned int i = 0; i < numChildren(); ++i)
		{
			Instance* child = getChild(i);
			if (dynamic_cast<IRenderable*>(child) && !PartInstance::getLocked(child))
				selection->addToSelection(child);
		}
	}
}

// Sets the hardware cursor to the one wanted by the current mouse command.
void RBX::Workspace::setCursor(Adorn* adorn)
{
	UserInputBase* userInput = ServiceProvider::create<ControllerService>(this)->getHardwareDevice();
	if (userInput)
		userInput->setCursorId(adorn, getCurrentMouseCommand()->getCursorId());
}

// INFERRED: destroyJointsInTreeShared (name for 005a2330 chosen from the function's behavior)

namespace RBX
{
	template <int N>
	void __cdecl wrapper(Instance* instance);

	// Breaks joints on a part, or recurses into the children of anything else.
	template <int N>
	void __cdecl wrapper(Instance* instance)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
			part->destroyJoints();
		else
			instance->for_eachChild(&wrapper<N>);
	}

	// Breaks all joints in a tree held by shared pointer.
	void __cdecl destroyJointsInTreeShared(boost::shared_ptr<Instance> instance)
	{
		Instance* raw = instance.get();
		PartInstance* part = dynamic_cast<PartInstance*>(raw);
		if (part)
			part->destroyJoints();
		else
			raw->for_eachChild(&wrapper<1>);
	}

	// INFERRED: destroyJointsInTree (name for 005a1950 chosen from the function's behavior)

	// Breaks all joints on every part in a tree.
	void destroyJointsInTree(Instance* instance)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
			part->destroyJoints();
		else
			instance->for_eachChild(&destroyJointsInTree);
	}

	// Steps the physics world, then reports touches and handles parts that fell out of the world.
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

	void Workspace::setThrottleEnabled(bool) {}

	void append(const boost::shared_ptr<Instance>& item, std::vector<boost::shared_ptr<Instance> >* values)
	{
		values->push_back(item);
	}

	// Makes sure the current camera lives in the workspace, finding or creating one if not.
	void Workspace::verifyCamera()
	{
		if (currentCamera)
		{
			if (isAncestorOf(currentCamera.get()))
				return;
		}
		boost::shared_ptr<Camera> camera = shared_from(findFirstDescendantOfType<Camera>());
		if (!camera)
		{
			camera = boost::shared_polymorphic_downcast<Camera>(
			    cameraTemplate->clone()); // exe 005a1680 = shared_polymorphic_downcast<Camera,Instance>
			camera->setParent(this);
		}
		setCamera(camera.get());
	}

	template <>
	template <>
	boost::shared_ptr<Selection> Creatable<Instance>::create<Selection>();

	// Named<...>::getName for the tool classes.

	template <>
	const Name& Named<MouseCommand, sCloneTool>::getName() const
	{
		return NativeToolName<CloneTool>::get();
	}
	template <>
	const Name& Named<SurfaceTool, sFlatTool>::getName() const
	{
		return NativeToolName<FlatTool>::get();
	}
	template <>
	const Name& Named<MouseCommand, sGameTool>::getName() const
	{
		return NativeToolName<GameTool>::get();
	}
	template <>
	const Name& Named<MouseCommand, sGrabTool>::getName() const
	{
		return NativeToolName<GrabTool>::get();
	}

	template <>
	const Name& Named<MouseCommand, sHammerTool>::getName() const
	{
		return NativeToolName<HammerTool>::get();
	}
	template <>
	const Name& Named<MouseCommand, sLaserTool>::getName() const
	{
		return NativeToolName<LaserTool>::get();
	}
	template <>
	const Name& Named<SurfaceTool, sModelSetFrontTool>::getName() const
	{
		return NativeToolName<ModelSetFrontTool>::get();
	}
	template <>
	const Name& Named<ModelTool, sAnchorTool>::getName() const
	{
		return NativeToolName<AnchorTool>::get();
	}
	template <>
	const Name& Named<ModelTool, sLockTool>::getName() const
	{
		return NativeToolName<LockTool>::get();
	}

	template <>
	const Name& Named<ArrowToolBase, sArrowTool>::getName() const
	{
		return NativeToolName<ArrowTool>::get();
	}
	template <>
	const Name& Named<ArrowToolBase, sResizeTool>::getName() const
	{
		return NativeToolName<ResizeTool>::get();
	}
	template <>
	const Name& Named<ShootTool, sRocketTool>::getName() const
	{
		return NativeToolName<RocketTool>::get();
	}
	template <>
	const Name& Named<ShootTool, sSlingshotTool>::getName() const
	{
		return NativeToolName<SlingshotTool>::get();
	}
	template boost::shared_ptr<Workspace> shared_from<Workspace>(Workspace*);

	char sWorkspace[] = "Workspace";

	template <>
	const Name& NonFactoryProduct<RootInstance, sWorkspace>::getClassName() const
	{
		return className();
	}

	bool MovementKeys::anyASDW() const
	{
		return w || s || a || d;
	}

	bool MovementKeys::any() const
	{
		return up || down || left || right || w || s || a || d || space;
	}

	bool Workspace::askAddChild(const Instance* instance) const
	{
		return dynamic_cast<const IRenderable*>(instance) != NULL;
	}

	const G3D::GCamera& Workspace::getGCamera() const
	{
		return getCamera()->getGCamera();
	}

	void Workspace::onWrapMouse(const G3D::Vector2& wrapMouseDelta)
	{
		getCamera()->onWrapMouse(wrapMouseDelta);
	}

	void Workspace::zoomToExtents()
	{
		getCamera()->zoomExtents(viewPort);
	}

	void Workspace::stop()
	{
		isSimulating = false;
		getCamera()->autoMode();
	}

	MouseCommand* newNullTool(Workspace* workspace)
	{
		return new NewNullTool(workspace);
	}

	Camera* Workspace::getCamera() const
	{
		return currentCamera ? currentCamera.get() : cameraTemplate.get();
	}

	void Workspace::setNullMouseCommand()
	{
		stickyCommand.reset();
		currentCommand.reset(newNullTool(this));
	}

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

	World* Workspace::getMyWorldFast(const Instance* context)
	{
		return getMyWorkspaceFast(context)->getWorld();
	}

	void Workspace::setDefaultMouseCommand()
	{
		stickyCommand.reset();
		setMouseCommand(NULL);
	}

	void Workspace::releaseScript(Script* script)
	{
		pendingScripts.erase(script);
	}

	Workspace* Workspace::findWorkspace(const Instance* context)
	{
		return ServiceProvider::find<Workspace>(context);
	}

	World* Workspace::getWorldIfInWorkspace(const Instance* context)
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(context);
		if (workspace && (context == workspace || context->isDescendentOf(workspace)))
			return workspace->getWorld();
		else
			return NULL;
	}

	bool Workspace::contextInWorkspace(const Instance* context)
	{
		return getWorkspaceIfInWorkspace(context) != NULL;
	}

	Workspace* Workspace::getWorkspaceIfInWorkspace(const Instance* context)
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(context);
		if (workspace && (context == workspace || context->isDescendentOf(workspace)))
			return workspace;
		else
			return NULL;
	}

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

	void Workspace::onChildChanged(Instance* instance, const PropertyChanged& event)
	{
		Instance::onChildChanged(instance, event);
		raiseDrawChanged();
	}

	void Workspace::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		IRenderable* renderable = dynamic_cast<IRenderable*>(instance.get());
		if (renderable)
			onRemoving(renderable);

		RootInstance::onDescendentRemoving(instance);
		raiseDrawChanged();
	}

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

	void Workspace::runScript(Script* script, ScriptContext* context)
	{
		if (Network::Players::backendProcessing(this, true) && !isSimulating)
			pendingScripts.insert(script);
		else
			context->addScript(script);
	}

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

	void Workspace::joinAllHack()
	{
		world->joinAll();
	}

	// Joins or unjoins a part, or recurses into children.
	template <bool isJoin>
	static void wsJoinWrapper(Instance* instance)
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
			instance->for_eachChild(&wsJoinWrapper<isJoin>);
		}
	}

	template <bool isJoin>
	static void wrapper2(boost::shared_ptr<Instance> instance)
	{
		wrapper<isJoin>(instance.get());
	}

	void Workspace::makeJoints(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > instances)
	{
		std::for_each(instances->begin(), instances->end(), &wrapper2<true>);
	}

	void Workspace::breakJoints(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > instances)
	{
		std::for_each(instances->begin(), instances->end(), &wrapper2<false>);
	}

	// Creates the camera and profiling items and names the workspace.
	Workspace::Workspace(IDataState* dataState)
	    : VerbContainer(NULL),
	      dataState(dataState),
	      movementKeyRepeatCount(0),
	      cameraTemplate(Creatable::create<Camera>()),
	      exeLoadTime(0.0),
	      exeParseTime(0.0),
	      exeJoinTime(0.0),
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
		world->getProfileWorldStep().parent = profileWorkspaceStepInner.get();
		profileWorkspaceAssemble->parent = profileWorkspaceStep.get();
		profileRunServiceStepped->parent = profileWorkspaceStep.get();
		profileRunServiceHeartbeat->parent = profileWorkspaceStep.get();
	}

	Workspace::~Workspace() {}

	void Workspace::insertItems(XmlElement* root, std::vector<boost::shared_ptr<Instance> >& instances,
	    InsertMode insertMode, PromptMode promptMode)
	{
		SerializerV2 serializer;
		serializer.loadInstances(root, instances);

		if (instances.size() > 0)
			insertInstances(instances, this, insertMode, promptMode);
	}

	// Downloads a model by content id, parses it and inserts its instances into the workspace.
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

	// Starts simulation, switching the camera mode and running the scripts that were waiting.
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

	// Inserts a model by content id and returns the list of inserted instances.
	boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > Workspace::insertContent(ContentId contentId)
	{
		std::vector<boost::shared_ptr<Instance> > items;
		insertContent(contentId, items, INSERT_TO_TREE, SUPPRESS_PROMPTS);

		boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > values(
		    new std::vector<boost::shared_ptr<Instance> >());

		std::for_each(items.begin(), items.end(), boost::bind(&append, _1, values.get()));
		return values;
	}

	// Draws the current mouse command's overlay and the workspace's 2D items.
	void Workspace::render2d(Adorn* adorn)
	{
		// INFERRED: target body reads currentCommand directly; accessor adds an assert absent from original code.
		currentCommand.get()->render2d(adorn);
		render2dItems(adorn);
	}

	// INFERRED: 005a05c0, name chosen from the function's behavior
	Camera* Workspace::getCurrentCamera() const
	{
		return currentCamera.get();
	}

	// Stops simulating, returns the camera to automatic mode and resets the world.
	void Workspace::reset()
	{
		isSimulating = false; // stop() 005a0260, inlined
		getCamera()->autoMode();
		world->reset();
	}

	// Routes keyboard and mouse events to mouselook and the current mouse command.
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
			case UIEvent::MOUSE_RIGHT_BUTTON_UP:
			{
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
			case UIEvent::MOUSE_RIGHT_BUTTON_DOWN:
			{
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

		Workspace* captor = currentCommand->captured() ? this : NULL;

		return GuiResponse::used(captor);
	}

	// Centres and locks the cursor for mouselook, or releases it.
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

	// Per heartbeat: updates moving objects, idle mouse and free camera input.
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
						getCamera()->moveWithKeys(keys, movementKeyRepeatCount++);
					else
						movementKeyRepeatCount = 0;
				}
			}
		}
	}

	// INFERRED: render3dAdorn's `if (sel)` is a direct createService(true) 00581cc0 call (no out-of-line conversion);
	template <>
	inline ServiceClient<Selection>::operator Selection*()
	{
		return createService(true);
	}

	// Frames the camera on the place contents for server-side thumbnail rendering.
	void Workspace::setImageServerView(const G3D::Rect2D& viewPortRect)
	{
		verifyCamera();

		HopperBin* starterHopperBin = NULL;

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
				starterHopperBin = hopperBin;
		}

		if (starterHopperBin)
			starterHopperBin->setParent(ServiceProvider::create<StarterPackService>(this));

		imageServerViewHack = (imageServerViewHack <= 0);
	}

	// Draws the selection outline for a selected object in this workspace.
	static void DrawAdorn(boost::shared_ptr<Instance> wsi, Adorn* adorn, SelectState selectState, Workspace* workspace)
	{
		if (IRenderable* ir = dynamic_cast<IRenderable*>(wsi.get()))
		{
			if (workspace->contains(wsi.get()))
				ir->render3dSelect(adorn, selectState);
		}
	}

	// Draws selection outlines, adornments and the optional world axes.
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

	// Selects the decal and switches to the decal placement tool.
	// INFERRED: name startDecalDrag.
	void Workspace::startDecalDrag(Decal* decal)
	{
		ServiceClient<Selection> selection(this);
		if (decal)
			selection->setSelection(decal);
		setMouseCommand(new DecalTool(this, decal));
	}

	// Moves heartbeat listeners and the stats item when the service provider changes.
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
}

void RBX::Workspace::update()
{
	world->update();
}

namespace RBX
{
	extern double profilerWindow;

	double statsFPS(Profiling::CodeProfiler* p)
	{
		return p->getData(profilerWindow).getActualFPS();
	}

	// Builds the statistics tree of frame rate, CPU, world and physics counters.
	WorkspaceStatsItem::WorkspaceStatsItem(const Workspace* workspace, const World* world, const RunService* runService)
	{
		setName("Workspace");
		createChildItem<double>("FPS", boost::bind(&statsFPS, workspace->profileWorkspaceStep.get()));
		createChildItem<float>("Environment Speed %", boost::bind(&World::getThrottlePercentage, world));
		createChildItem<double>("Physics CPU %", boost::bind(&RunService::getPhysicsCpuPercent, runService));
		createChildItem<double>("Render CPU %", boost::bind(&RunService::getRenderCpuPercent, runService));
		createChildItem<double>("Ui CPU %", boost::bind(&RunService::getUiCpuPercent, runService));
		createChildItem<double>("Idle CPU %", boost::bind(&RunService::getIdleCpuPercent, runService));
		Stats::Item* pDataModelStep = createBoundChildItem(*workspace->profileWorkspaceStep);
		Stats::Item* pWorkspaceStep = pDataModelStep->createBoundChildItem(*workspace->profileWorkspaceStepInner);
		Stats::Item* pWorldStep = pWorkspaceStep->createBoundChildItem(*world->profilingWorldStep);
		pWorldStep->createBoundChildItem(*world->profilingAssemblyStep);
		pWorldStep->createBoundChildItem(*world->profilingUiStep);
		pWorldStep->createBoundChildItem(*world->profilingBroadphase);
		pWorldStep->createBoundChildItem(*world->getSleepStage()->profilingWake);
		pWorldStep->createBoundChildItem(*world->getSleepStage()->profilingCollision);
		pWorldStep->createBoundChildItem(*world->getSleepStage()->profilingSleep);
		pWorldStep->createBoundChildItem(*world->getKernel().profilingKernel);
		pDataModelStep->createBoundChildItem(*workspace->profileWorkspaceAssemble);
		pDataModelStep->createBoundChildItem(*workspace->profileRunServiceStepped);
		pDataModelStep->createBoundChildItem(*workspace->profileRunServiceHeartbeat);
		Stats::Item* w = createChildItem("World");
		w->createChildItem<int>("Primitives", boost::bind(&World::getNumPrimitives, world));
		w->createChildItem<int>("Joints", boost::bind(&World::getNumJoints, world));
		w->createChildItem<int>("Contacts", boost::bind(&World::getNumContacts, world));
		Stats::Item* contacts = createChildItem("Contacts");
		contacts->createChildItem<int>(
		    "CtctStageCtcts", boost::bind(&World::getMetric, world, IWorldStage::NUM_CONTACTSTAGE_CONTACTS));
		contacts->createChildItem<int>(
		    "SteppingCtcts", boost::bind(&World::getMetric, world, IWorldStage::NUM_STEPPING_CONTACTS));
		contacts->createChildItem<int>(
		    "TouchingCtcts", boost::bind(&World::getMetric, world, IWorldStage::NUM_TOUCHING_CONTACTS));
		contacts->createChildItem<int>(
		    "MaxTreeDepth", boost::bind(&World::getMetric, world, IWorldStage::MAX_TREE_DEPTH));
		contacts->createChildItem<int>("# link(p)", boost::bind(&World::getNumLinkCalls, world));
		contacts->createChildItem<int>("Hash Nodes Out", boost::bind(&World::getNumHashNodes, world));
		contacts->createChildItem<int>("Max Bucket Size", boost::bind(&World::getMaxBucketSize, world));
		Stats::Item* kernelItem = createChildItem("Kernel");
		const Kernel* kernel = &world->getKernel();
		kernelItem->createChildItem<int>("SolverIterations", boost::bind(&Kernel::solverIterations, kernel));
		kernelItem->createChildItem<int>("MatrixSize", boost::bind(&Kernel::matrixSize, kernel));
		kernelItem->createChildItem<int>("Bodies", boost::bind(&Kernel::numBodies, kernel));
		kernelItem->createChildItem<int>("Constraints", boost::bind(&Kernel::numConnectors, kernel));
		kernelItem->createChildItem<int>("Points", boost::bind(&Kernel::numPoints, kernel));
		Stats::Item* file = createChildItem("File Operations");
		file->createChildItem<double>("Total Load Time", boost::bind(&Workspace::getTotalLoadTime, workspace));
		file->createChildItem<double>("SyncHttpGet Time", boost::bind(&Workspace::getSyncHttpGetTime, workspace));
		file->createChildItem<double>("XML Load Time", boost::bind(&Workspace::getXmlLoadTime, workspace));
		file->createChildItem<double>("Join All Time", boost::bind(&Workspace::getJoinAllTime, workspace));
	}

	// Toggles the tool: clears it if active, otherwise installs a new one.
	template <class Tool, class Base>
	void TToolVerb<Tool, Base>::doIt(IDataState*)
	{
		if (isChecked())
			dataModel->getWorkspace()->setNullMouseCommand();
		else
			dataModel->getWorkspace()->setMouseCommand(newMouseCommand());
	}

	// True when the current mouse command is this tool.
	template <class Tool, class Base>
	bool TToolVerb<Tool, Base>::isChecked() const
	{
		MouseCommand* command = dataModel->getWorkspace()->getCurrentMouseCommand();
		if (command)
			return typeid(Tool) == typeid(*command);
		return false;
	}

	template <class Tool, class Base>
	MouseCommand* TToolVerb<Tool, Base>::newMouseCommand()
	{
		return new Tool(dataModel->getWorkspace());
	}

	StandardVerbs::StandardVerbs(DataModel* dm)
	    : playDelete(dm),
	      deleteSelection(dm),
	      selectAll(dm),
	      group(dm),
	      ungroup(dm),
	      weld(dm),
	      snap(dm),
	      duplicate(dm),
	      attach(dm),
	      track(dm),
	      follow(dm),
	      watch(dm),
	      anchor(dm),
	      translucent(dm),
	      canCollide(dm),
	      canNotSelect(dm),
	      allCanSelect(dm),
	      moveUpPlate(dm),
	      moveUpBrick(dm),
	      moveDown(dm),
	      rotate(dm),
	      tilt(dm),
	      primaryController(dm),
	      secondaryController(dm),
	      clearStarterpack(dm),
	      clearBackpack(dm),
	      run(dm),
	      stop(dm),
	      reset(dm),
	      firstPerson(dm),
	      stats(dm),
	      forceAssertion(dm),
	      engineStats(dm),
	      join(dm),
	      toolArrow(dm),
	      toolResize(dm),
	      toolAxisMove(dm),
	      toolFlat(dm),
	      toolGlue(dm),
	      toolWeld(dm),
	      toolStuds(dm),
	      toolInlet(dm),
	      toolHinge(dm),
	      toolRightMotor(dm),
	      toolLeftMotor(dm),
	      toolOscillateMotor(dm),
	      toolModelSetFront(dm),
	      toolModelSetPrimaryPart(dm),
	      toolAnchor(dm),
	      toolLock(dm),
	      toolFill(dm),
	      toolDropper(dm),
	      toolNull(dm),
	      toolGame(dm),
	      toolGrab(dm),
	      toolClone(dm),
	      toolHammer(dm),
	      toolSlingshot(dm),
	      toolRocket(dm),
	      toolLaser(dm)
	{
	}
}

// INFERRED: names from BoundFuncDesc N=0 registrations at 007f40b0 ("GetCanUndo",

// Returns whether undo is possible and the name of the step.
RBX::Reflection::Tuple RBX::ChangeHistoryService::getCanUndo()
{
	std::string text;
	if (enabled && queryUnplay(text, 0))
	{
		RBX::Reflection::Tuple values(2);
		bool flag = true;
		values.values[0] = flag;
		values.values[1].set(text);
		return values;
	}
	else
	{
		RBX::Reflection::Tuple values(1);
		bool flag = false;
		values.values[0] = flag;
		return values;
	}
}

// Returns whether redo is possible and the name of the step.
RBX::Reflection::Tuple RBX::ChangeHistoryService::getCanRedo()
{
	std::string text;
	if (enabled && queryPlay(text, 0))
	{
		RBX::Reflection::Tuple values(2);
		bool flag = true;
		values.values[0] = flag;
		values.values[1].set(text);
		return values;
	}
	else
	{
		RBX::Reflection::Tuple values(1);
		bool flag = false;
		values.values[0] = flag;
		return values;
	}
}

// INFERRED: object names (not in the binary).
namespace RBX
{
	static Reflection::BoundFuncDesc<ChangeHistoryService, Reflection::Tuple(), 0> desc_GetCanUndo(
	    &ChangeHistoryService::getCanUndo, "GetCanUndo", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<ChangeHistoryService, Reflection::Tuple(), 0> desc_GetCanRedo(
	    &ChangeHistoryService::getCanRedo, "GetCanRedo", Reflection::FunctionDescriptor::AnyCaller);
}

// INFERRED: RBX::ChangeHistoryService::setWaypoint (INFERRED name for 0058c540 from its body)

void RBX::ChangeHistoryService::setWaypoint(std::string name)
{
	commit(name.c_str());
}

typedef std::pair<const RBX::Reflection::PropertyDescriptor*, RBX::Reflection::Value> HistoryPropertyArg;

template <>
inline RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator&
RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator::operator++()
{
	++iter;
	return *this;
}

static RBX::HistoryItem* findHistoryItem(RBX::HistoryRecord* record, RBX::Instance* instance)
{
	RBX::HistoryRecord::iterator it = record->find(instance);
	return it != record->end() ? &it->second : NULL;
}

RBX::HistoryItem::HistoryItem(ChangeHistoryService* owner, boost::shared_ptr<Instance> instance)
    : service(owner), object(instance), kind(0)
{
}

// Returns the record's entry for an instance, creating it if needed.
RBX::HistoryItem* RBX::HistoryRecord::get(boost::shared_ptr<Instance> instance)
{
	iterator it = find(instance.get());
	if (it == end())
		it = insert(std::pair<Instance*, HistoryItem>(instance.get(), HistoryItem(service, instance))).first;
	return &it->second;
}

RBX::HistoryRecord::HistoryRecord(ChangeHistoryService* owner) : service(owner) {}

// Saves a property's current value unless it is read or write only.
void RBX::HistoryItem::captureProperty(const Reflection::PropertyDescriptor* property)
{
	if (property->isReadOnly())
		return;
	if (property->isWriteOnly())
		return;
	Reflection::Value value;
	property->getVariant(object.get(), value);
	const Reflection::PropertyDescriptor* key = property;
	properties[key] = value;
}

// Clears saved state and marks the instance as removed.
void RBX::HistoryItem::reset()
{
	parent.reset();
	properties.clear();
	kind = kind == 1 ? 0 : 3;
}

// Records a changed property and updates the entry's change kind.
void RBX::HistoryItem::update(const Reflection::PropertyDescriptor* property)
{
	captureProperty(property);
	if (kind != 1)
	{
		kind = 2;
		return;
	}
	if (property == &Instance::propParent)
		parent = shared_from(object->getParent());
}

// Snapshots all properties and the parent of a newly added instance.
void RBX::HistoryItem::captureAll()
{
	std::for_each(object->properties_begin(), object->properties_end(), boost::bind(&HistoryItem::capture, this, _1));
	parent = shared_from(object->getParent());
	kind = 1;
}

// Saves one property, except the parent.
void RBX::HistoryItem::capture(const Reflection::Property& property)
{
	const Reflection::PropertyDescriptor* descriptor = &property.getDescriptor();
	if (descriptor != &Instance::propParent)
		captureProperty(descriptor);
}

// Redoes this change by reapplying saved values or parent.
void RBX::HistoryItem::play()
{
	switch (kind)
	{
		case 1:
			std::for_each(properties.begin(), properties.end(), boost::bind(&HistoryItem::applyProperty, this, _1));
			object->setParent(parent.get());
			break;
		case 2:
			std::for_each(properties.begin(), properties.end(), boost::bind(&HistoryItem::applyProperty, this, _1));
			break;
		case 3:
			object->setParent(NULL);
			break;
	}
}

// Finds an instance's entry in a record, or null.
static RBX::HistoryItem* lookup(RBX::HistoryRecord* record, RBX::Instance* object)
{
	RBX::HistoryRecord::iterator it = record->find(object);
	if (it == record->end())
		return NULL;
	return &it->second;
}

// Undoes this change using values from earlier history records.
void RBX::HistoryItem::unplay()
{
	std::deque<HistoryItem*> pending;
	std::list<HistoryRecord*>::iterator it = service->backward;
	while (it != service->history.begin())
	{
		--it;
		HistoryItem* item = lookup(*it, object.get());
		if (item)
		{
			if (item->kind == 1)
			{
				item->play();
				break;
			}
			pending.push_back(item);
		}
	}
	while (!pending.empty())
	{
		pending.back()->play();
		pending.pop_back();
	}
}

void RBX::HistoryItem::applyProperty(const HistoryPropertyArg& property)
{
	property.first->setVariant(object.get(), property.second);
}

// Restores one property to its latest earlier recorded value.
void RBX::HistoryItem::unplayProperty(const HistoryPropertyArg& property)
{
	bool isParent = property.first == &Instance::propParent;
	std::list<HistoryRecord*>::iterator it = service->backward;
	while (it != service->history.begin())
	{
		--it;
		HistoryItem* item = findHistoryItem(*it, object.get());
		if (item)
		{
			std::map<const Reflection::PropertyDescriptor*, Reflection::Value>::iterator found =
			    item->properties.find(property.first);
			if (found != item->properties.end())
			{
				std::pair<const Reflection::PropertyDescriptor* const, Reflection::Value> value = *found;
				value.first->setVariant(item->object.get(), value.second);
				return;
			}
			if (isParent && item->kind == 1)
			{
				object->setParent(item->parent.get());
				return;
			}
		}
	}
}

void RBX::HistoryRecord::play()
{
	for (iterator it = begin(); it != end(); ++it)
		it->second.play();
}

// Undoes every change in this record.
void RBX::HistoryRecord::unplay()
{
	for (iterator it = begin(); it != end(); ++it)
	{
		HistoryItem& item = it->second;
		switch (item.kind)
		{
			case 1:
				item.object->setParent(NULL);
				break;
			case 2:
				std::for_each(item.properties.begin(), item.properties.end(),
				    boost::bind(&HistoryItem::unplayProperty, &item, _1));
				break;
			case 3:
				item.unplay();
				break;
		}
	}
}

RBX::HistoryItem::HistoryItem() : kind(0) {}

void RBX::HistoryItem::mergeProperty(const HistoryPropertyArg& property)
{
	properties[property.first] = property.second;
}

// Returns true if the record holds no effective changes.
bool RBX::HistoryRecord::empty()
{
	iterator last = end();
	for (iterator it = begin(); it != last; ++it)
	{
		if (it->second.kind != 0)
			return false;
	}
	return true;
}

// Folds a later record's changes into this one.
void RBX::HistoryRecord::merge(HistoryRecord* source)
{
	iterator last = source->end();
	for (iterator it = source->begin(); it != last; ++it)
	{
		const HistoryItem& value = it->second;
		HistoryItem* destination = findHistoryItem(this, value.object.get());
		if (destination)
		{
			if (value.kind == 3)
			{
				Instance* key = value.object.get();
				erase(find(key));
			}
			else
			{
				if (value.parent)
					destination->parent = value.parent;
				std::for_each(value.properties.begin(), value.properties.end(),
				    boost::bind(&HistoryItem::mergeProperty, destination, _1));
			}
		}
		else
		{
			Instance* key = value.object.get();
			(*this)[key] = value;
		}
	}
}

// Closes the current record as a named history step.
void RBX::ChangeHistoryService::commit(const char* name)
{
	if (enabled)
	{
		prepare();
		if (current && !current->empty())
		{
			current->name = name;
			history.push_back(current);
			forward = history.end();
			backward = --history.end(); // 0058c2c0 calls list iterator operator--
			current = new HistoryRecord(this);
		}
	}
}

// Drops redo steps and trims history to a small fixed number of records.
void RBX::ChangeHistoryService::prepare()
{
	if (enabled)
	{
		if (forward != history.end())
		{
			history.erase(forward, history.end());
			forward = history.end();
			backward = --history.end();
		}
		while (history.size() > 10)
			mergeFirst();
	}
}

// Merges the two oldest records into one.
void RBX::ChangeHistoryService::mergeFirst()
{
	std::list<HistoryRecord*>::iterator it = history.begin();
	++it;
	(*history.begin())->merge(*it);
	if (backward == it)
		--backward;
	if (forward == it)
		++forward;
	delete *it;
	history.erase(it);
}

namespace
{
	class RestoreFlag
	{
		bool& value;
		bool previous;

	public:
		explicit RestoreFlag(bool& flag) : value(flag), previous(flag)
		{
			value = true;
		}

		~RestoreFlag()
		{
			value = previous;
		}
	};
}

// Redoes the next step, erroring if disabled, busy or at the end.
void RBX::ChangeHistoryService::play()
{
	if (playing)
		throw std::runtime_error("ChangeHistoryService is currently playing");
	if (!enabled)
		throw std::runtime_error("ChangeHistoryService is disabled");
	if (forward == history.end())
		throw std::runtime_error("Attempt to play beyond change history");
	RestoreFlag restore(playing);
	(*forward)->play();
	backward = forward;
	++forward;
}

// Undoes the previous step, erroring if disabled, busy or at the start.
void RBX::ChangeHistoryService::unplay()
{
	if (playing)
		throw std::runtime_error("ChangeHistoryService is currently playing");
	if (!enabled)
		throw std::runtime_error("ChangeHistoryService is disabled");
	if (backward == history.begin())
		throw std::runtime_error("Attempt to unplay before the change history");
	RestoreFlag restore(playing);
	(*backward)->unplay();
	forward = backward;
	--backward;
}

// Returns the name of a redo step a given number ahead, if it exists.
bool RBX::ChangeHistoryService::queryPlay(std::string& result, int count)
{
	if (!enabled)
		return false;
	std::list<HistoryRecord*>::iterator it = forward;
	for (int i = 0; i < count; ++i)
	{
		if (it == history.end())
			return false;
		++it;
	}
	if (it == history.end())
		return false;
	result = (*it)->name;
	return true;
}

// Returns the name of an undo step a given number back, if it exists.
bool RBX::ChangeHistoryService::queryUnplay(std::string& result, int count)
{
	if (!enabled)
		return false;
	std::list<HistoryRecord*>::iterator it = backward;
	for (int i = 0; i < count; ++i)
	{
		if (it == history.begin())
			return false;
		--it;
	}
	if (it == history.end())
		return false;
	if (it == history.begin())
		return false;
	result = (*it)->name;
	return true;
}

namespace RBX
{
	template <>
	Reflection::ClassDescriptor& Reflection::Described<ChangeHistoryService, sChangeHistoryService,
	    FactoryProduct<ChangeHistoryService, Instance, sChangeHistoryService> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sChangeHistoryService);
		return descriptor;
	}

	// Walks up the parents to find the service provider and returns this service.
	template <>
	ChangeHistoryService* ServiceProvider::find<ChangeHistoryService>(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* service = dynamic_cast<const ServiceProvider*>(context))
				return service->find<ChangeHistoryService>();
			context = context->getParent();
		}
		return NULL;
	}

	// Commits a named history step if the service exists.
	void recordCameraHistory(const char* name, const Instance* context)
	{
		ChangeHistoryService* history = ServiceProvider::find<ChangeHistoryService>(context);
		if (history)
			history->commit(name);
	}
}

RBX::ChangeHistoryService::ChangeHistoryService()
    : DescribedCreatable<ChangeHistoryService, Instance, sChangeHistoryService>(RBX::sChangeHistoryService),
      current(NULL),
      playing(false),
      enabled(false)
{
}

RBX::ChangeHistoryService::~ChangeHistoryService()
{
	delete current;
}

// Captures a newly added instance into the current record.
void RBX::ChangeHistoryService::onHistoryAdded(boost::shared_ptr<Instance> instance)
{
	if (playing)
		return;
	if (instance.get() == this)
		return;
	if (dynamic_cast<Service*>(instance.get()))
		return;
	if (current)
		current->get(instance)->captureAll();
}

// Marks a removed instance in the current record.
void RBX::ChangeHistoryService::onHistoryRemoving(boost::shared_ptr<Instance> instance)
{
	if (playing)
		return;
	if (instance.get() == this)
		return;
	if (dynamic_cast<Service*>(instance.get()))
		return;
	if (current)
		current->get(instance)->reset();
}

void RBX::ChangeHistoryService::onHistoryChanged(
    boost::shared_ptr<Instance> instance, const Reflection::PropertyDescriptor* property)
{
	if (!playing && instance.get() != this && current)
		current->get(instance)->update(property);
}

typedef std::list<RBX::HistoryRecord*>::iterator HistoryIterator;

namespace std
{
	// Applies a deleter to each history record in a range.
	template <>
	__forceinline boost::checked_deleter<RBX::HistoryRecord> for_each(
	    HistoryIterator first, HistoryIterator last, boost::checked_deleter<RBX::HistoryRecord> deleter)
	{
		_Checked_iterator_base_helper<HistoryIterator>::_Checked_iterator_base_type begin(_CHECKED_BASE(first));
		_Checked_iterator_base_helper<HistoryIterator>::_Checked_iterator_base_type end(_CHECKED_BASE(last));
		for (; begin != end; ++begin)
			deleter(*begin);
		return deleter;
	}
}

// Deletes all history and starts a fresh current record.
void RBX::ChangeHistoryService::reset()
{
	if (current)
	{
		delete current;
		current = new HistoryRecord(this);
	}
	std::for_each(history.begin(), history.end(), boost::checked_deleter<HistoryRecord>());
	history.clear();
	forward = history.end();
	backward = history.begin();
}

// Enables or disables history recording, requiring admin permission.
void RBX::ChangeHistoryService::setEnabled(bool value)
{
	Security::Context::current().requirePermission(Security::Administrator, "ChangeHistoryService.enabled");
	if (value != enabled)
	{
		enabled = value;
		if (value)
			start();
		else
		{
			reset();
			connectionAdded.disconnect();
			connectionRemoved.disconnect();
			connectionChanged.disconnect();
		}
	}
}

// Disconnects from the old data model and hooks into the new one.
void RBX::ChangeHistoryService::onServiceProvider(
    const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
{
	if (oldProvider)
	{
		reset();
		connectionAdded.disconnect();
		connectionRemoved.disconnect();
		connectionChanged.disconnect();
		context = NULL;
	}
	if (newProvider)
		context = const_cast<ServiceProvider*>(newProvider);
}

// Snapshots the existing tree as the base history record.
void RBX::ChangeHistoryService::start()
{
	current = new HistoryRecord(this);
	forward = history.end();
	backward = history.begin();
	context->visitDescendents(boost::bind(&ChangeHistoryService::onHistoryAdded, this, _1));
	if (enabled)
	{
		commit("base");
		while (history.size() > 1)
			mergeFirst();
	}
	connectionAdded = Instance::event_descendentAdded.connect(
	    context, boost::bind(&ChangeHistoryService::onHistoryAdded, this, _1), 10);
	connectionRemoved = Instance::event_descendentRemoving.connect(
	    context, boost::bind(&ChangeHistoryService::onHistoryRemoving, this, _1), 10);
	connectionChanged = Instance::event_itemChanged.connect(
	    context, boost::bind(&ChangeHistoryService::onHistoryChanged, this, _1, _2), 10);
}

namespace RBX
{
	// Commits and merges everything into a single base record.
	void ChangeHistoryService::initializeBase()
	{
		if (enabled)
		{
			commit("base");
			while (history.size() > 1)
				mergeFirst();
		}
	}

	HistoryRecord::~HistoryRecord() {}

	HistoryItem::~HistoryItem() {}

	char sChangeHistoryService[] = "ChangeHistoryService";

	static Reflection::BoundFuncDesc<ChangeHistoryService, void(bool), 1> desc_SetEnabled(
	    &ChangeHistoryService::setEnabled, "SetEnabled", "state", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<ChangeHistoryService, void(std::string), 1> desc_SetWaypoint(
	    &ChangeHistoryService::setWaypoint, "SetWaypoint", "name", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<ChangeHistoryService, void(), 0> desc_Redo(
	    &ChangeHistoryService::play, "Redo", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<ChangeHistoryService, void(), 0> desc_Undo(
	    &ChangeHistoryService::unplay, "Undo", Reflection::FunctionDescriptor::AnyCaller);

 namespace Reflection { template<> inline const Type& Type::singleton<SurfaceType>() { return EnumDesc<SurfaceType>::singleton(); }

		// The same specialization as util/ControllerInputTypeType.h, which cannot be included here: its util/Controller.h
		// redefines the RBX::Controller that v8world/Controller.h already declares through PartInstance.h.
		template <>
		inline const Type& Type::singleton<Controller::InputType>()
		{
			return EnumDesc<Controller::InputType>::singleton();
		}

		// Casts a script value to a surface type or throws a cast error.
		template <>
		SurfaceType& Value::genericConvert<SurfaceType>()
		{
			SurfaceType* id = boost::any_cast<SurfaceType>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				boost::any_cast<std::string>(&value);
			}
			throw std::runtime_error(G3D::format(
			    "Unable to cast %s to %s", _type->tag.name.c_str(), Type::singleton<SurfaceType>().tag.name.c_str()));
		}

		// Casts a script value to a surface input type or throws a cast error.
		template <>
		Controller::InputType& Value::genericConvert<Controller::InputType>()
		{
			Controller::InputType* id = boost::any_cast<Controller::InputType>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				boost::any_cast<std::string>(&value);
			}
			throw std::runtime_error(G3D::format("Unable to cast %s to %s", _type->tag.name.c_str(),
			    Type::singleton<Controller::InputType>().tag.name.c_str()));
		}

		template <>
		SurfaceType& Value::convert<SurfaceType>()
		{
			return genericConvert<SurfaceType>();
		}

		template <>
		Controller::InputType& Value::convert<Controller::InputType>()
		{
			return genericConvert<Controller::InputType>();
		}
	}

	Surface& Surfaces::operator[](NormalId face)
	{
		switch (face)
		{
			case NORM_Y_NEG:
				return Bottom;
			case NORM_Z:
				return Back;
			case NORM_Z_NEG:
				return Front;
			case NORM_X:
				return Right;
			case NORM_X_NEG:
				return Left;
			default:
				return Top;
		}
	}

	template <NormalId id, typename Type, typename GetFunction, typename SetFunction>
	class SurfaceGetSet : public Reflection::TypedPropertyDescriptor<Type>::GetSet
	{
	private:
		GetFunction get;
		SetFunction set;

	public:
		SurfaceGetSet(GetFunction g, SetFunction s) : get(g), set(s) {}

		virtual bool isReadOnly() const
		{
			return false;
		}

		virtual bool isWriteOnly() const
		{
			return false;
		}

		virtual Type getValue(const Reflection::DescribedBase* instance) const
		{
			PartInstance* o = (PartInstance*)instance;
			return (o->getSurfaces()[id].*get)();
		}

		virtual void setValue(Reflection::DescribedBase* instance, const Type& value) const
		{
			PartInstance* o = (PartInstance*)instance;
			(o->getSurfaces()[id].*set)(value);
		}
	};

	template <NormalId id>
	class SurfaceDescriptor : public Reflection::PropertyDescriptor
	{
	public:
		SurfaceDescriptor(const char* name)
		    : PropertyDescriptor(
		          PartInstance::classDescriptor(), Reflection::Type::singleton<Surface>(), name, "Data", LEGACY)
		{
		}

		virtual bool isReadOnly() const
		{
			return false;
		}

		virtual bool isWriteOnly() const
		{
			return true;
		}

		virtual bool equalValues(const Reflection::DescribedBase* a, const Reflection::DescribedBase* b) const
		{
			return false;
		}

		virtual void getVariant(const Reflection::DescribedBase* instance, Reflection::Value& value) const
		{
			throw std::runtime_error("SurfaceDescriptor::set not implemented");
		}

		virtual void setVariant(Reflection::DescribedBase* instance, const Reflection::Value& value) const
		{
			throw std::runtime_error("SurfaceDescriptor::get not implemented");
		}

		virtual bool hasStringValue() const
		{
			return false;
		}

		virtual std::string getStringValue(const Reflection::DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}

		virtual bool setStringValue(Reflection::DescribedBase* instance, const std::string& text) const
		{
			return PropertyDescriptor::setStringValue(instance, text);
		}

		virtual void readValue(
		    Reflection::DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			static_cast<PartInstance*>(instance)->getSurfaces()[id].readValue(element, binder);
		}

		virtual void writeValue(const Reflection::DescribedBase* instance, XmlElement* element) const {}
	};

	template <NormalId id, typename Type>
	class SurfacePropDescriptor : public Reflection::TypedPropertyDescriptor<Type>
	{
	public:
		template <typename GetFunction, typename SetFunction>
		SurfacePropDescriptor(
		    const char* name, const char* category, GetFunction get, SetFunction set, Functionality flags)
		    : Reflection::TypedPropertyDescriptor<Type>::TypedPropertyDescriptor(PartInstance::classDescriptor(), name,
		          category,
		          std::auto_ptr<Reflection::TypedPropertyDescriptor<Type>::GetSet>(
		              new SurfaceGetSet<id, Type, GetFunction, SetFunction>(get, set)),
		          flags)
		{
		}
	};

	template <NormalId id, typename Enum>
	class SurfaceEnumPropDescriptor : public Reflection::EnumPropertyDescriptor
	{
	private:
		std::auto_ptr<typename Reflection::TypedPropertyDescriptor<Enum>::GetSet> getset;

	public:
		template <typename GetFunction, typename SetFunction>
		SurfaceEnumPropDescriptor(
		    const char* name, const char* category, GetFunction get, SetFunction set, Functionality flags)
		    : EnumPropertyDescriptor(
		          PartInstance::classDescriptor(), Reflection::EnumDesc<Enum>::singleton(), name, category, flags),
		      getset(new SurfaceGetSet<id, Enum, GetFunction, SetFunction>(get, set))
		{
		}

		// Read and write permissions come from the getset.
		virtual bool isReadOnly() const
		{
			return getset->isReadOnly();
		}

		virtual bool isWriteOnly() const
		{
			return getset->isWriteOnly();
		}

		virtual void getVariant(const Reflection::DescribedBase* instance, Reflection::Value& value) const
		{
			value = getset->getValue(instance);
		}

		virtual void setVariant(Reflection::DescribedBase*, const Reflection::Value&) const;

		Enum getValue(const Reflection::DescribedBase* object) const
		{
			return getset->getValue(object);
		}

		void setValue(Reflection::DescribedBase* object, Enum value) const
		{
			getset->setValue(object, value);
		}

		virtual bool equalValues(const Reflection::DescribedBase* a, const Reflection::DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		virtual bool hasStringValue() const
		{
			return true;
		}

		virtual std::string getStringValue(const Reflection::DescribedBase* instance) const
		{
			return Reflection::EnumDesc<Enum>::singleton().convertToString(getValue(instance));
		}

		// Parses an enum name and sets the property.
		virtual bool setStringValue(Reflection::DescribedBase* instance, const std::string& text) const
		{
			Enum val;
			if (Reflection::EnumDesc<Enum>::singleton().convertToValue(Name::lookup(text.c_str()), val))
			{
				getset->setValue(instance, val);
				return true;
			}
			return false;
		}

		virtual void writeValue(const Reflection::DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		// Loads an enum property from XML, accepting either its name or number.
		virtual void readValue(Reflection::DescribedBase* instance, const XmlElement* element, IReferenceBinder&) const
		{
			if (!element->isXsiNil())
			{
				if (element->isValueType<std::string>())
				{
					std::string text;
					if (element->getValue(text))
					{
						Enum val;
						if (Reflection::EnumDesc<Enum>::singleton().convertToValue(Name::lookup(text.c_str()), val))
						{
							getset->setValue(instance, val);
							return;
						}
					}
				}
				int value;
				if (element->getValue(value))
					getset->setValue(instance, (Enum)value);
			}
		}

		virtual unsigned getIndexValue(const Reflection::DescribedBase* instance) const
		{
			return Reflection::EnumDesc<Enum>::singleton().convertToIndex(getValue(instance));
		}

		// Sets the property from an enum item's position in its list.
		virtual bool setIndexValue(Reflection::DescribedBase* instance, unsigned index) const
		{
			Enum val;
			if (Reflection::EnumDesc<Enum>::singleton().convertToValue(index, val))
			{
				getset->setValue(instance, val);
				return true;
			}
			return false;
		}

		// INFERRED: slots 16/17 (original 18-slot vtable; same pair as EnumPropDescriptor): 005edb80/005ee550
		// getEnumItem, 005ee970/005ee860 setStringValue(Name)
		virtual const Reflection::EnumDescriptor::Item* getEnumItem(const Reflection::DescribedBase* instance) const
		{
			return Reflection::EnumDesc<Enum>::singleton().convertToItem(getValue(instance));
		}

		// Sets the property from an interned enum name.
		virtual bool setStringValue(Reflection::DescribedBase* instance, const Name& name) const
		{
			Enum val;
			if (Reflection::EnumDesc<Enum>::singleton().convertToValue(name, val))
			{
				getset->setValue(instance, val);
				return true;
			}
			return false;
		}

		virtual int getEnumValue(const Reflection::DescribedBase* instance) const
		{
			return getValue(instance);
		}

		// Sets the property from a number if it is a valid enum value.
		virtual bool setEnumValue(Reflection::DescribedBase* instance, int intValue) const
		{
			if (Reflection::EnumDesc<Enum>::singleton().isValue(intValue))
			{
				setValue(instance, (Enum)intValue);
				return true;
			}
			return false;
		}
	};

	template <NormalId id, typename Enum>
	void SurfaceEnumPropDescriptor<id, Enum>::setVariant(
	    Reflection::DescribedBase* instance, const Reflection::Value& value) const
	{
		getset->setValue(instance, value.get<Enum>());
	}

	// Write-only legacy properties that load old per-face elements. The side names do not match the NormalId face names.
	static SurfaceDescriptor<NORM_Y> desc_LegacyTop("Top");
	static SurfaceDescriptor<NORM_Y_NEG> desc_LegacyBottom("Bottom");
	static SurfaceDescriptor<NORM_X_NEG> desc_LegacyLeft("Back");
	static SurfaceDescriptor<NORM_X> desc_LegacyRight("Front");
	static SurfaceDescriptor<NORM_Z_NEG> desc_LegacyFront("Right");
	static SurfaceDescriptor<NORM_Z> desc_LegacyBack("Left");
	static SurfaceEnumPropDescriptor<NORM_Y, SurfaceType> desc_TopType("TopSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Y, Controller::InputType> desc_TopSurfaceInput("TopSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y, float> desc_TopParamA("TopParamA", "Surface Inputs", &Surface::getParamA,
	    &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y, float> desc_TopParamB("TopParamB", "Surface Inputs", &Surface::getParamB,
	    &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Y_NEG, SurfaceType> desc_BottomType("BottomSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Y_NEG, Controller::InputType> desc_BottomSurfaceInput("BottomSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y_NEG, float> desc_BottomParamA("BottomParamA", "Surface Inputs",
	    &Surface::getParamA, &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Y_NEG, float> desc_BottomParamB("BottomParamB", "Surface Inputs",
	    &Surface::getParamB, &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X_NEG, SurfaceType> desc_LeftType("LeftSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X_NEG, Controller::InputType> desc_LeftSurfaceInput("LeftSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X_NEG, float> desc_LeftParamA("LeftParamA", "Surface Inputs", &Surface::getParamA,
	    &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X_NEG, float> desc_LeftParamB("LeftParamB", "Surface Inputs", &Surface::getParamB,
	    &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X, SurfaceType> desc_RightType("RightSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_X, Controller::InputType> desc_RightSurfaceInput("RightSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X, float> desc_RightParamA("RightParamA", "Surface Inputs", &Surface::getParamA,
	    &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_X, float> desc_RightParamB("RightParamB", "Surface Inputs", &Surface::getParamB,
	    &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z_NEG, SurfaceType> desc_FrontType("FrontSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z_NEG, Controller::InputType> desc_FrontSurfaceInput("FrontSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z_NEG, float> desc_FrontParamA("FrontParamA", "Surface Inputs",
	    &Surface::getParamA, &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z_NEG, float> desc_FrontParamB("FrontParamB", "Surface Inputs",
	    &Surface::getParamB, &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z, SurfaceType> desc_BackType("BackSurface", "Surface",
	    &Surface::getSurfaceType, &Surface::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
	static SurfaceEnumPropDescriptor<NORM_Z, Controller::InputType> desc_BackSurfaceInput("BackSurfaceInput",
	    "Surface Inputs", &Surface::getInput, &Surface::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z, float> desc_BackParamA("BackParamA", "Surface Inputs", &Surface::getParamA,
	    &Surface::setParamA, Reflection::PropertyDescriptor::STANDARD);
	static SurfacePropDescriptor<NORM_Z, float> desc_BackParamB("BackParamB", "Surface Inputs", &Surface::getParamB,
	    &Surface::setParamB, Reflection::PropertyDescriptor::STANDARD);

	// Returns true if the property is one of the six surface type properties.
	bool Surfaces::isSurfaceDescriptor(const Reflection::PropertyDescriptor& descriptor)
	{
		if (&descriptor == &desc_TopType)
			return true;
		if (&descriptor == &desc_BottomType)
			return true;
		if (&descriptor == &desc_LeftType)
			return true;
		if (&descriptor == &desc_RightType)
			return true;
		if (&descriptor == &desc_FrontType)
			return true;
		if (&descriptor == &desc_BackType)
			return true;
		return false;
	}

	// Returns the surface type property descriptor for the given face.
	const Reflection::PropertyDescriptor& Surfaces::getSurfaceType(NormalId face) const
	{
		switch (face)
		{
			case NORM_Y_NEG:
				return desc_BottomType;
			case NORM_Z:
				return desc_BackType;
			case NORM_Z_NEG:
				return desc_FrontType;
			case NORM_X:
				return desc_RightType;
			case NORM_X_NEG:
				return desc_LeftType;
			default:
			case NORM_Y:
				return desc_TopType;
		}
	}

	// Returns the surface input property descriptor for the given face.
	const Reflection::PropertyDescriptor& Surfaces::getSurfaceInput(NormalId face) const
	{
		switch (face)
		{
			case NORM_Y_NEG:
				return desc_BottomSurfaceInput;
			case NORM_Z:
				return desc_BackSurfaceInput;
			case NORM_Z_NEG:
				return desc_FrontSurfaceInput;
			case NORM_X:
				return desc_RightSurfaceInput;
			case NORM_X_NEG:
				return desc_LeftSurfaceInput;
			default:
			case NORM_Y:
				return desc_TopSurfaceInput;
		}
	}

	// Returns the first surface parameter property descriptor for the given face.
	const Reflection::PropertyDescriptor& Surfaces::getParamA(NormalId face) const
	{
		switch (face)
		{
			case NORM_Y_NEG:
				return desc_BottomParamA;
			case NORM_Z:
				return desc_BackParamA;
			case NORM_Z_NEG:
				return desc_FrontParamA;
			case NORM_X:
				return desc_RightParamA;
			case NORM_X_NEG:
				return desc_LeftParamA;
			default:
			case NORM_Y:
				return desc_TopParamA;
		}
	}

	// Returns the second surface parameter property descriptor for the given face.
	const Reflection::PropertyDescriptor& Surfaces::getParamB(NormalId face) const
	{
		switch (face)
		{
			case NORM_Y_NEG:
				return desc_BottomParamB;
			case NORM_Z:
				return desc_BackParamB;
			case NORM_Z_NEG:
				return desc_FrontParamB;
			case NORM_X:
				return desc_RightParamB;
			case NORM_X_NEG:
				return desc_LeftParamB;
			default:
			case NORM_Y:
				return desc_TopParamB;
		}
	}

	Surfaces::Surfaces(PartInstance* partInstance)
	    : Top(partInstance, NORM_Y),
	      Bottom(partInstance, NORM_Y_NEG),
	      Left(partInstance, NORM_X_NEG),
	      Right(partInstance, NORM_X),
	      Front(partInstance, NORM_Z_NEG),
	      Back(partInstance, NORM_Z)
	{
	}

	const bool Surfaces::isStandardPart() const
	{
		return Bottom.getSurfaceType() == INLET && Front.getSurfaceType() == NO_SURFACE &&
		    Back.getSurfaceType() == NO_SURFACE && Left.getSurfaceType() == NO_SURFACE &&
		    Right.getSurfaceType() == NO_SURFACE;
	}

	namespace Reflection
	{
		template <>
		const Type& Type::singleton<Surface>()
		{
			static Type type("Surface", typeid(Surface), "Complex");
			return type;
		}

		// INFERRED: stand-in, no exe counterpart.
		template <>
		const Type& Type::singleton<Tuple>()
		{
			static Type type("Tuple", typeid(Tuple), "Complex");
			return type;
		}

		// INFERRED: stand-in, no exe counterpart.
		template <>
		const Type& Type::singleton<PartInstance::FormFactor>()
		{
			static Type type("FormFactor", typeid(PartInstance::FormFactor), "Enum");
			return type;
		}
	}

	template <>
	bool StringConverter<SurfaceType>::convertToValue(const std::string& text, SurfaceType& value)
	{
		return Reflection::EnumDesc<SurfaceType>::singleton().convertToValue(text, value);
	}

	template <>
	std::string StringConverter<SurfaceType>::convertToString(const SurfaceType& value)
	{
		return Reflection::EnumDesc<SurfaceType>::singleton().convertToString(value);
	}

	template <>
	bool StringConverter<Controller::InputType>::convertToValue(const std::string& text, Controller::InputType& value)
	{
		return Reflection::EnumDesc<Controller::InputType>::singleton().convertToValue(text, value);
	}

	template <>
	std::string StringConverter<Controller::InputType>::convertToString(const Controller::InputType& value)
	{
		return Reflection::EnumDesc<Controller::InputType>::singleton().convertToString(value);
	}

	extern const char sPVInstance[] = "PVInstance";

	Reflection::PropDescriptor<PVInstance, G3D::CoordinateFrame> desc_CoordFrame(
	    "CoordinateFrame", "Data", NULL, &PVInstance::setPVGridOffsetLegacy, Reflection::PropertyDescriptor::LEGACY);
	Reflection::PropDescriptor<PVInstance, bool> prop_ControllerFlagShown("ControllerFlagShown", "Appearance",
	    &PVInstance::getShowControllerFlag, &PVInstance::setShowControllerFlag,
	    Reflection::PropertyDescriptor::STANDARD);

	const Reflection::EnumPropDescriptor<PVInstance, Controller::ControllerType> PVInstance::prop_ControllerType(
	    "Controller", "Behavior", &PVInstance::getControllerType, &PVInstance::setControllerType,
	    Reflection::PropertyDescriptor::STANDARD);

#pragma warning(push)
#pragma warning(disable : 4355) // 'this' : used in base member initializer list

	PVInstance::PVInstance(const char* name)
	    : Base(name),
	      IsControllable(this, &PVInstance::computeIsControllable),
	      IsTopFlag(this, &PVInstance::computeIsTopFlag),
	      TopPVController(this, &PVInstance::computeTopPVController),
	      controllerType(Controller::NO_CONTROLLER),
	      showControllerFlag(true),
	      legacyOffset(NULL)
	{
	}

#pragma warning(pop)

	bool PVInstance::computeIsTopFlag() const
	{
		if (!IsControllable.getValue() || controllerType == Controller::NO_CONTROLLER)
			return false;

		if (isTopLevelPVInstance())
			return true;

		return static_cast<const PVInstance*>(getParent())->getTopPVController()->getControllerType() ==
		       Controller::NO_CONTROLLER;
	}

	void PVInstance::setPVGridOffsetLegacy(const G3D::CoordinateFrame& _offset)
	{
		if (!legacyOffset)
		{
			legacyOffset.reset(new G3D::CoordinateFrame());
			*legacyOffset = _offset;
		}
	}

	// Works out which controller applies, inheriting the parent's unless overridden.
	G3D::ReferenceCountedPointer<Controller> PVInstance::computeTopPVController() const
	{
		if (!isTopLevelPVInstance())
		{
			G3D::ReferenceCountedPointer<Controller> parentController =
			    static_cast<const PVInstance*>(getParent())->TopPVController;

			if (parentController.notNull() && parentController->getControllerType() != Controller::NO_CONTROLLER)
			{
				if (!parentController->isUserController())
					return parentController.getPointer();
			}
		}

		ControllerService* service = ServiceProvider::create<ControllerService>(this);
		return service ? service->getController(getControllerType(), this) : G3D::ReferenceCountedPointer<Controller>();
	}

	// Toggles showing the controller flag and reports the property change.
	void PVInstance::setShowControllerFlag(bool _showControllerFlag)
	{
		if (showControllerFlag != _showControllerFlag)
		{
			showControllerFlag = _showControllerFlag;
			raisePropertyChanged(prop_ControllerFlagShown);
		}
	}

	void PVInstance::moveToPoint(G3D::Vector3 point)
	{
		Workspace* workspace = Workspace::findWorkspace(this);
		if (workspace)
			workspace->moveToPoint(this, point);
	}

	void PVInstance::clearLegacyOffset()
	{
		legacyOffset.reset();

		for (size_t i = 0; i < numChildren(); ++i)
		{
			PVInstance* pvChild = dynamic_cast<PVInstance*>(getChild(i));
			if (pvChild)
				pvChild->clearLegacyOffset();
		}
	}

	// A "Feature" element whose name attribute is "Part" or "Item".
	void PVInstance::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
	{
		if (propertyElement->getTag() == "Feature")
		{
			const Name* name = NULL;
			propertyElement->findAttributeValue(name_name, name);

			if (*name == "Part")
			{
				readProperties(propertyElement, binder);
				return;
			}
			if (*name == "Item")
			{
				readProperties(propertyElement, binder);
				return;
			}
		}

		Instance::readProperty(propertyElement, binder);
	}

	// Marks this object and all its PV ancestors dirty after a descendant's controller changes.
	void PVInstance::onChildControllerChanged()
	{
		dirtyAll();

		PVInstance* pvParent = queryTypedParent<PVInstance>();
		if (pvParent)
			pvParent->onChildControllerChanged();
	}

	// Marks this object and all its PV descendants dirty after an ancestor's controller changes.
	void PVInstance::onParentControllerChanged()
	{
		dirtyAll();

		for (size_t i = 0; i < numChildren(); ++i)
		{
			PVInstance* pvChild = dynamic_cast<PVInstance*>(getChild(i));
			if (pvChild)
				pvChild->onParentControllerChanged();
		}
	}

	// Marks cached controller and top-level flags stale.
	void PVInstance::dirtyAll()
	{
		TopPVController.setDirty();
		IsControllable.setDirty();
		IsTopFlag.setDirty();
	}

	void PVInstance::onDescendentAdded(Instance* instance)
	{
		Instance::onDescendentAdded(instance);

		dirtyAll();
	}

	void PVInstance::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		dirtyAll();

		Instance::onDescendentRemoving(instance);
	}

	// Returns true if any direct child is a controllable object.
	bool PVInstance::computeIsControllable() const
	{
		for (size_t i = 0; i < numChildren(); ++i)
		{
			const IControllable* controllableChild = dynamic_cast<const IControllable*>(getChild(i));
			if (controllableChild)
			{
				if (controllableChild->isControllable())
					return true;
			}
		}

		return false;
	}

	// Refreshes controller state for a newly added PV child.
	void PVInstance::onChildAdded(Instance* instance)
	{
		PVInstance* pvInstance = dynamic_cast<PVInstance*>(instance);
		if (pvInstance)
		{
			pvInstance->onChildControllerChanged();
			pvInstance->onParentControllerChanged();
		}
	}

	// Refreshes controller state on a child being removed.
	void PVInstance::onChildRemoving(Instance* instance)
	{
		PVInstance* pvInstance = dynamic_cast<PVInstance*>(instance);
		if (pvInstance)
		{
			pvInstance->onChildControllerChanged();
			pvInstance->onParentControllerChanged();
		}
	}

	void PVInstance::renderCoordinateFrame(Adorn* adorn)
	{
		adorn->setObjectToWorldMatrix(getLocation());
		adorn->axes(G3D::Color3::red(), G3D::Color3::green(), G3D::Color3::blue(), 10.0f);
	}

	// Passes an extents change up to the PV parent.
	void PVInstance::onExtentsChanged() const
	{
		const PVInstance* pvParent = queryTypedParent<PVInstance>();
		if (pvParent)
			pvParent->onExtentsChanged();
	}

	void PVInstance::setControllerType(Controller::ControllerType _control)
	{
		if (controllerType != _control)
		{
			controllerType = _control;
			onChildControllerChanged();
			onParentControllerChanged();
			raisePropertyChanged(prop_ControllerType);
		}
	}

	// empty body; member teardown gives it: legacyOffset (scoped_ptr +0x19c), TopPVController (+0x170), then
	// Instance::~Instance 0055a540. INFERRED: no explicit statements needed.
	PVInstance::~PVInstance() {}

	// Walks up to the outermost placeable parent.
	PVInstance* PVInstance::getTopLevelPVParent()
	{
		PVInstance* part = this;
		while (!part->isTopLevelPVInstance())
			part = static_cast<PVInstance*>(part->getParent());
		return part;
	}

	extern Reflection::PropDescriptor<DebugSettings, bool> prop_ShowWorldCoords;
	extern Reflection::PropDescriptor<DebugSettings, bool> prop_30FpsThrottle;
	extern Reflection::PropDescriptor<DebugSettings, bool> prop_DistributedPhysics;

	// INFERRED: process-wide settings read by these accessors.

	double DebugSettings::getProfilerWindow() const
	{
		return profilerWindow;
	}

	double DebugSettings::getProfilerBucketTimeSpan() const
	{
		return profilerBucketTimeSpan;
	}

	bool DebugSettings::getDistributedPhysics() const
	{
		return distributedPhysics;
	}

	bool DebugSettings::get30FpsThrottle() const
	{
		return throttleAt30Fps;
	}

	void DebugSettings::setProfilerWindow(double value)
	{
		profilerWindow = std::max(value, 0.001);
	}

	void DebugSettings::setProfilerBucketTimeSpan(double value)
	{
		profilerBucketTimeSpan = std::max(value, 0.001);
	}

	// Toggles drawing of world coordinate frames and reports the property change.
	void DebugSettings::setShowWorldCoordinateFrames(bool value)
	{
		if (value != Workspace::showWorldCoord)
		{
			Workspace::showWorldCoord = value;
			raisePropertyChanged(prop_ShowWorldCoords);
		}
	}

	// Toggles distributed physics and reports the property change.
	void DebugSettings::setDistributedPhysics(bool value)
	{
		if (value != distributedPhysics)
		{
			distributedPhysics = value;
			raisePropertyChanged(prop_DistributedPhysics);
		}
	}

	// Toggles the 30 fps throttle and reports the property change.
	void DebugSettings::set30FpsThrottle(bool value)
	{
		if (value != throttleAt30Fps)
		{
			throttleAt30Fps = value;
			raisePropertyChanged(prop_30FpsThrottle);
		}
	}

	const char sDebugSettings[] = "DebugSettings";

	// Registers the error reporting mode names.
	Reflection::EnumDesc<DebugSettings::ErrorReporting>::EnumDesc()
	    : EnumDescriptor("ErrorReporting", typeid(DebugSettings::ErrorReporting))
	{
		addPair(DebugSettings::DontReport, "DontReport");
		addPair(DebugSettings::Prompt, "Prompt");
		addPair(DebugSettings::Report, "Report");
	}

	// Registers the physics throttle mode names.
	Reflection::EnumDesc<World::EThrottle>::EnumDesc()
	    : EnumDescriptor("EnviromentalPhysicsThrottle", typeid(World::EThrottle))
	{
		addPair(World::DefaultAuto, "DefaultAuto");
		addPair(World::Disabled, "Disabled");
		addPair(World::Random, "Random");
		addPair(World::Always, "Always");
	}

	Reflection::EnumDesc<Debugable::AssertAction>::EnumDesc()
	    : EnumDescriptor("AssertAction", typeid(Debugable::AssertAction))
	{
		addPair(Debugable::CrashOnAssert, "CrashOnAssert");
		addPair(Debugable::IgnoreAssert, "IgnoreAssert");
	}

	static Reflection::PropDescriptor<DebugSettings, float> prop_ShaderModel(
	    "ShaderModel", "Profile", &DebugSettings::shaderModel, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_VideoMemory(
	    "VideoMemory", "Profile", &DebugSettings::videoMemory, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_CpuSpeed(
	    "CpuSpeed", "Profile", &DebugSettings::cpuSpeed, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_CpuCount(
	    "CpuCount", "Profile", &DebugSettings::cpuCount, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_OsPlatformId(
	    "OsPlatformId", "Profile", &DebugSettings::osPlatformId, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_OsVer(
	    "OsVer", "Profile", &DebugSettings::osVer, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_SystemProductName("SystemProductName", "Profile",
	    &DebugSettings::systemProductName, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_GlVendor(
	    "GlVendor", "Profile", &DebugSettings::glVendor, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_GfxCard(
	    "GfxCard", "Profile", &DebugSettings::gfxcard, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_CPU(
	    "CPU", "Profile", &DebugSettings::cpu, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_RAM(
	    "RAM", "Profile", &DebugSettings::ram, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_Resolution(
	    "Resolution", "Profile", &DebugSettings::resolution, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_SoundWarnings(
	    "SoundWarnings", "Errors", &DebugSettings::soundWarnings, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_StackTracingEnabled("stackTracingEnabled", "Scripts",
	    &DebugSettings::stackTracingEnabled, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_IoEnabled(
	    "ioEnabled", "Scripts", &DebugSettings::ioEnabled, Reflection::PropertyDescriptor::STREAMING);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowAnchors("ShowAnchors", "Display",
	    &DebugSettings::getShowAnchoredParts, &DebugSettings::setShowAnchoredParts,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowPartCoords("ShowPartCoords", "Display",
	    &DebugSettings::getShowPartCoordinateFrames, &DebugSettings::setShowPartCoordinateFrames,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowUnalignedParts("ShowUnalignedParts", "Display",
	    &DebugSettings::getShowUnalignedParts, &DebugSettings::setShowUnalignedParts,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowModelCoords("ShowModelCoords", "Display",
	    &DebugSettings::getShowModelCoordinateFrames, &DebugSettings::setShowModelCoordinateFrames,
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<DebugSettings, bool> prop_ShowWorldCoords("ShowWorldCoords", "Display",
	    &DebugSettings::getShowWorldCoordinateFrames, &DebugSettings::setShowWorldCoordinateFrames,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<DebugSettings, World::EThrottle> prop_PhysicsEnviromentalThrottle(
	    "PhysicsEnviromentalThrottle", "Throttle", &DebugSettings::getEnvironmentalThrottle,
	    &DebugSettings::setEnvironmentalThrottle, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<DebugSettings, bool> prop_30FpsThrottle("30FpsThrottle", "Throttle",
	    &DebugSettings::get30FpsThrottle, &DebugSettings::set30FpsThrottle, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<DebugSettings, bool> prop_DistributedPhysics("DistributedPhysics", "Throttle",
	    &DebugSettings::getDistributedPhysics, &DebugSettings::setDistributedPhysics,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, double> prop_ProfilerWindow("ProfilerWindow", "Profiling",
	    &DebugSettings::getProfilerWindow, &DebugSettings::setProfilerWindow, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, double> prop_ProfilerBucketTimeSpan("ProfilerBucketTimeSpan",
	    "Profiling", &DebugSettings::getProfilerBucketTimeSpan, &DebugSettings::setProfilerBucketTimeSpan,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ValidatingDebug("ValidatingDebug", "Errors",
	    &DebugSettings::getValidatingDebug, &DebugSettings::setValidatingDebug,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<DebugSettings, Debugable::AssertAction> prop_AssertAction("AssertAction",
	    "Errors", &DebugSettings::getAssertAction, &DebugSettings::setAssertAction,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<DebugSettings, DebugSettings::ErrorReporting> prop_ErrorReporting(
	    "errorReporting", "Errors", &DebugSettings::getErrorReporting, &DebugSettings::setErrorReporting,
	    Reflection::PropertyDescriptor::STANDARD);

	DebugSettings::DebugSettings()
	    : stackTracingEnabled(true),
	      ioEnabled(false),
	      soundWarnings(false),
	      errorReporting(Prompt)
	{
		setName("Diagnostics");
	}

	bool DebugSettings::getValidatingDebug() const
	{
		return Debugable::validatingDebug;
	}

	Debugable::AssertAction DebugSettings::getAssertAction() const
	{
		return Debugable::assertAction;
	}

	bool DebugSettings::getShowAnchoredParts() const
	{
		return PartInstance::showAnchoredParts;
	}

	bool DebugSettings::getShowUnalignedParts() const
	{
		return PartInstance::showUnalignedParts;
	}

	bool DebugSettings::getShowPartCoordinateFrames() const
	{
		return PartInstance::showPartCoord;
	}

	bool DebugSettings::getShowModelCoordinateFrames() const
	{
		return ModelInstance::showModelCoord;
	}

	// Toggles highlighting of anchored parts.
	void DebugSettings::setShowAnchoredParts(bool value)
	{
		if (value != PartInstance::showAnchoredParts)
		{
			PartInstance::showAnchoredParts = value;
			raisePropertyChanged(prop_ShowAnchors);
		}
	}

	// Toggles highlighting of unaligned parts (the shipped code reports ShowPartCoords, not ShowUnalignedParts).
	void DebugSettings::setShowUnalignedParts(bool value)
	{
		if (value != PartInstance::showUnalignedParts)
		{
			PartInstance::showUnalignedParts = value;
			raisePropertyChanged(prop_ShowPartCoords);
		}
	}

	// Toggles drawing of part coordinate frames.
	void DebugSettings::setShowPartCoordinateFrames(bool value)
	{
		if (value != PartInstance::showPartCoord)
		{
			PartInstance::showPartCoord = value;
			raisePropertyChanged(prop_ShowPartCoords);
		}
	}

	// Toggles drawing of model coordinate frames.
	void DebugSettings::setShowModelCoordinateFrames(bool value)
	{
		if (value != ModelInstance::showModelCoord)
		{
			ModelInstance::showModelCoord = value;
			raisePropertyChanged(prop_ShowModelCoords);
		}
	}

	// Toggles extra validation checks.
	void DebugSettings::setValidatingDebug(bool value)
	{
		if (value != Debugable::validatingDebug)
		{
			Debugable::validatingDebug = value;
			raisePropertyChanged(prop_ValidatingDebug);
		}
	}

	void DebugSettings::setAssertAction(Debugable::AssertAction value)
	{
		if (value != Debugable::assertAction)
		{
			Debugable::assertAction = value;
			raisePropertyChanged(prop_AssertAction);
		}
	}

	World::EThrottle DebugSettings::getEnvironmentalThrottle() const
	{
		return World::environmentalThrottle;
	}

	// Sets how physics is throttled.
	void DebugSettings::setEnvironmentalThrottle(World::EThrottle value)
	{
		if (value != World::environmentalThrottle)
		{
			World::environmentalThrottle = value;
			raisePropertyChanged(prop_PhysicsEnviromentalThrottle);
		}
	}

	// Sets how errors are reported.
	void DebugSettings::setErrorReporting(ErrorReporting value)
	{
		if (value != errorReporting)
		{
			errorReporting = value;
			raisePropertyChanged(prop_ErrorReporting);
		}
	}

	float DebugSettings::shaderModel() const
	{
		return Render::SpecData().shaderModel;
	}

	int DebugSettings::ram(void) const
	{
		return Render::SpecData().ram;
	}

	int DebugSettings::cpuSpeed() const
	{
		return Render::SpecData().CPUSpeed;
	}

	int DebugSettings::cpuCount() const
	{
		return Render::SpecData().cpuCount;
	}

	int DebugSettings::videoMemory() const
	{
		return Render::SpecData().videoMemory;
	}

	// Returns the graphics card name.
	std::string DebugSettings::gfxcard() const
	{
		DISPLAY_DEVICEA display;
		memset(&display, 0, sizeof(display));
		display.cb = sizeof(display);
		EnumDisplayDevicesA(NULL, 0, &display, 0);
		SP_CLASSIMAGELIST_DATA images;
		memset(&images, 0, sizeof(images));
		SetupDiDestroyClassImageList(&images);
		images = SP_CLASSIMAGELIST_DATA();
		images.cbSize = sizeof(images);
		SetupDiGetClassImageList(&images);
		SP_DEVINFO_DATA device = {0};
		char name[64] = {0};
		HDEVINFO devices = SetupDiGetClassDevsA(NULL, NULL, NULL, DIGCF_PROFILE | DIGCF_ALLCLASSES | DIGCF_PRESENT);
		if (devices == INVALID_HANDLE_VALUE)
			return "";
		short index = 0;
		device.cbSize = sizeof(device);
		while (SetupDiEnumDeviceInfo(devices, index, &device))
		{
			char className[MAX_PATH] = "";
			int imageIndex = 0;
			DWORD required;
			if (SetupDiGetDeviceRegistryPropertyA(
			        devices, &device, SPDRP_CLASS, NULL, reinterpret_cast<PBYTE>(className), sizeof(className) - 1, NULL) &&
			    SetupDiGetClassImageIndex(&images, &device.ClassGuid, &imageIndex) &&
			    SetupDiGetClassDescriptionA(&device.ClassGuid, className, MAX_PATH, &required))
			{
				if (SetupDiGetDeviceRegistryPropertyA(
				        devices, &device, SPDRP_FRIENDLYNAME, NULL, reinterpret_cast<PBYTE>(name), sizeof(name) - 1, NULL))
				{
					if (strcmp(name, display.DeviceString) == 0)
						break;
				}
				else if (SetupDiGetDeviceRegistryPropertyA(
				             devices, &device, SPDRP_DEVICEDESC, NULL, reinterpret_cast<PBYTE>(name), sizeof(name) - 1, NULL))
				{
					if (strcmp(name, display.DeviceString) == 0)
						break;
				}
			}
			++index;
		}
		std::string driverKey("unknown");
		char driver[64] = {0};
		device.cbSize = sizeof(device);
		if (SetupDiGetDeviceRegistryPropertyA(
		        devices, &device, SPDRP_DRIVER, NULL, reinterpret_cast<PBYTE>(driver), sizeof(driver) - 1, NULL))
			driverKey = driver;
		std::string version("?");
		G3D::RegistryUtil::readString(
		    "HKEY_LOCAL_MACHINE\\SYSTEM\\CurrentControlSet\\Control\\Class\\" + driverKey + "\\DriverVersion", version);
		return std::string(display.DeviceString) + " drv=" + version;
	}

	// Returns the computer's product name from the BIOS registry key.
	std::string DebugSettings::systemProductName() const
	{
		std::string name;
		if (G3D::RegistryUtil::readString(
		        "HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\BIOS\\SystemProductName", name))
			return name;
		else
			return "?";
	}

	// Returns the Windows platform ID.
	int DebugSettings::osPlatformId() const
	{
		OSVERSIONINFOA osvi;
		ZeroMemory((char*)&osvi + sizeof(DWORD), sizeof(OSVERSIONINFOA) - sizeof(DWORD));
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);

		GetVersionExA(&osvi);

		return osvi.dwPlatformId;
	}

	// Returns the Windows version as a dotted string.
	std::string DebugSettings::osVer() const
	{
		OSVERSIONINFOA osvi;
		ZeroMemory((char*)&osvi + sizeof(DWORD), sizeof(OSVERSIONINFOA) - sizeof(DWORD));
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);

		GetVersionExA(&osvi);

		return G3D::format(
		    "%d.%d.%d.%d", osvi.dwOSVersionInfoSize, osvi.dwMajorVersion, osvi.dwMinorVersion, osvi.dwBuildNumber);
	}

	bool DebugSettings::getShowWorldCoordinateFrames() const
	{
		return Workspace::showWorldCoord;
	}

	namespace Reflection
	{
		template<>
		std::string TypedPropertyDescriptor<double>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<double>::convertToString(getValue(instance));
		}

		// Parses text into a double property.
		template<>
		bool TypedPropertyDescriptor<double>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			double value;
			if (StringConverter<double>::convertToValue(text, value))
			{
				setValue(instance, value);
				return true;
			}
			return false;
		}
	}

// INFERRED: layout and callee signatures reconstructed from the disassembly.

	std::string DebugSettings::glVendor() const
	{
		return Render::SpecData().glVendor;
	}

	std::string DebugSettings::cpu() const
	{
		return Render::SpecData().cpu;
	}

	std::string DebugSettings::resolution() const
	{
		return Render::SpecData().resolution;
	}

	const char sGlobalSettings[] = "GlobalSettings";

	// Returns the path of the settings file in the user's application data folder.
	static std::string getSettingsFileName()
	{
		std::string result = FileSystem::getUserAppDataDirectory(true, NULL);
		if (result.size() > 0)
			result += "\\GlobalSettings7.xml";
		return result;
	}

	ServiceProvider::ServiceProvider() {}

	// INFERRED: shared_ptr control block (0x14 bytes: vtable, both counts 1, ptr = arg1). INFERRED: arg2 is the unused
	// Creatable<Instance>::Deleter.

	// Template members util/Object.h only declares.

	void GlobalSettings::eraseSettingsStore()
	{
		::DeleteFileA(getSettingsFileName().c_str());
	}

	// Reads the settings file, if present, into the settings tree.
	void GlobalSettings::loadState()
	{
		std::string fileName = getSettingsFileName();
		if (fileName.empty())
			return;
		try
		{
			std::ifstream stream(fileName.c_str(), std::ios_base::in | std::ios_base::binary);
			TextXmlParser parser(stream.rdbuf());
			std::auto_ptr<XmlElement> root(parser.parse());
			boost::recursive_mutex::scoped_lock lock(mutex);
			MergeBinder binder;
			readChildren(root.get(), binder);
			binder.resolveRefs();
		}
		catch (std::exception& e)
		{
			StandardOut::singleton()->print(MESSAGE_INFO, "Exception thrown in loadState %s", e.what());
		}
	}

	// Writes the settings tree to the settings file.
	void GlobalSettings::saveState()
	{
		std::string fileName = getSettingsFileName();
		if (fileName.empty())
			return;
		std::auto_ptr<XmlElement> root(SerializerV2::newRootElement());
		writeChildren(root.get());
		std::ofstream stream(fileName.c_str(), std::ios_base::out | std::ios_base::binary);
		TextXmlWriter writer(stream);
		writer.serialize(root.get());
	}

	// Returns the one shared settings object, creating it on first use.
	boost::shared_ptr<GlobalSettings> GlobalSettings::singleton()
	{
		boost::recursive_mutex::scoped_lock lock(mutex);
		static boost::shared_ptr<GlobalSettings> sing = Creatable<Instance>::create<GlobalSettings>();
		return sing;
	}

	MergeBinder::MergeBinder() {}

	boost::recursive_mutex GlobalSettings::mutex;

	bool distributedPhysics = false;
	bool throttleAt30Fps = true;
	double profilerBucketTimeSpan = 0.01;
	double profilerWindow = 3.0;
	long instanceCount = 0;
	bool shadowsEnabled = false;          // 0096de64 (.bss; INFERRED name, ViewBase.h)
	int spatialHashLevels = 4;            // 009625a8 (.data, initial 4; INFERRED name, SpatialHash.h)
	int renderMode = 0;                   // INFERRED: address unknown, zero-initialised

	namespace ViewNew
	{
		bool useBevels = true;
		bool buildingBevel = false;
		float currentBevel = 0.0f;
	}

	namespace RenderNew
	{
		bool shadeGroupCreated = false; // INFERRED: address unknown, zero-initialised
	}

	const char sGameSettings[] = "GameSettings";

	// the 2008 item names itself after its class and refuses a second instance.

	// Creates the item on first use and parents it to the GlobalSettings service; the constructor publishes it through
	// sing.

	static Reflection::BoundProp<bool, 1> prop_FunnyPhysics(
	    "FunnyPhysics", "Debug", &GameSettings::funnyPhysics, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_ChatHistory(
	    "ChatHistory", "Online", &GameSettings::chatHistory, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_ChatScrollLength(
	    "ChatScrollLength", "Online", &GameSettings::chatScrollLength, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_SoundEnabled(
	    "SoundEnabled", "Sound", &GameSettings::soundEnabled, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_SoftwareSound(
	    "SoftwareSound", "Sound", &GameSettings::softwareSound, Reflection::PropertyDescriptor::STANDARD);

	GameSettings::GameSettings()
	    : chatHistory(50),
	      chatScrollLength(5),
	      soundEnabled(true),
	      softwareSound(false),
	      funnyPhysics(false)
	{
		setName("Game Options");
	}

	char sVisit[] = "Visit";

	// INFERRED: security value 4 is pushed by the initializers 007f5ba0 / 007f5bd0 / 007f5c00; function.h names only 0 and
	// 1.
	static Reflection::BoundFuncDesc<Visit, void(std::string), 1> UploadUrlFunction(
	    &Visit::setUploadUrl, "SetUploadUrl", "url", (Reflection::FunctionDescriptor::Security)4);
	static Reflection::BoundFuncDesc<Visit, std::string(void), 0> getUploadUrl(
	    &Visit::getUploadUrl, "GetUploadUrl", (Reflection::FunctionDescriptor::Security)4);
	static Reflection::BoundFuncDesc<Visit, void(std::string, int), 2> desc_setPing(
	    &Visit::setPing, "SetPing", "pingUrl", "interval", (Reflection::FunctionDescriptor::Security)4);

	namespace
	{
		// INFERRED: file-local mirror of the Http layout; the original inlines its constructor and destructor.
		struct PingHttp
		{
			std::string url;
			std::string extra;

			PingHttp(const std::string& u) : url(u), extra() {}
		};
	}

	// Fetches the URL, ignoring failures, sleeps for the interval and asks to run again.
	worker_thread::work_result Visit::ping(std::string url, int interval)
	{
		try
		{
			std::string message;
			PingHttp h(url);
			reinterpret_cast<Http*>(&h)->get(message);
		}
		catch (...)
		{
			// INFERRED: the 2008 handler is an empty catch(...) that resumes at 005c464b (no failure message)
		}

		boost::xtime xt;
		boost::xtime_get(&xt, boost::TIME_UTC);

		xt.sec += interval;

		boost::thread::sleep(xt);

		return worker_thread::more;
	}

	// Template members the shared headers only declare.

	Visit::Visit() : uploadUrl("NoVisit")
	{
		setName("Visit");
	}

	Visit::~Visit() {}

	// Starts the ping thread for the URL, or stops it when the URL is empty.
	void Visit::setPing(std::string url, int interval)
	{
		if (url != "")
		{
			pingThread.reset(new worker_thread(boost::bind(&Visit::ping, url, interval), "rbx_visit"));
		}
		else
		{
			pingThread.reset();
		}
	}
}

#include "lua/lua.hpp"
#include "lualib.h"
#include "script/LuaSignalBridge.h"
#include "script/LuaEnumBridge.h"
#include "reflection/Metadata.h"
#include "lobject.h"
#include "script/LuaArguments.h"
#include "util/AssociationTimeStamp.h"
#include "Network/API.h"

namespace RBX
{
	char sScriptContext[] = "ScriptContext";

	XmlElement* ScriptContext::write()
	{
		return NULL;
	}

	namespace Lua
	{
		// Returns the Lua string at an index or throws "String expected".
		const char* safe_lua_tostring(lua_State* thread, int index)
		{
			const char* value = lua_tolstring(thread, index, 0);
			if (!value)
			{
				std::string message("String expected");
				throw std::runtime_error(message);
			}
			return value;
		}
	}

	// Fetches the owning ScriptContext stored in the Lua state's globals.
	inline ScriptContext& ScriptContext::getContext(lua_State* thread)
	{
		lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_SCRIPTCONTEXT);
		lua_gettable(thread, LUA_GLOBALSINDEX);
		ScriptContext* context = static_cast<ScriptContext*>(lua_touserdata(thread, -1));
		lua_pop(thread, 1);
		return *context;
	}

	int ScriptContext::time(lua_State* L)
	{
		lua_pushnumber(L, getContext(L).runService->gameTime());
		return 1;
	}

	// Lua printidentity(): prints the current security identity, with an optional prefix.
	int ScriptContext::printidentity(lua_State* L)
	{
		if (lua_isstring(L, -1))
			StandardOut::singleton()->print(
			    MESSAGE_OUTPUT, "%s %d", lua_tostring(L, -1), Security::Context::current().identity);
		else
			StandardOut::singleton()->print(
			    MESSAGE_OUTPUT, "Current identity is %d", Security::Context::current().identity);
		return 0;
	}

	// Lua dofile(): administrator only; loads a content file and runs it.
	int ScriptContext::dofile(lua_State* thread)
	{
		Security::Context::current().requirePermission(Security::Administrator, "dofile");
		const char* path = luaL_optstring(thread, 1, 0);
		int top = lua_gettop(thread);
		ContentId id(path);
		const std::string& file = ServiceProvider::create<ContentProvider>(&getContext(thread))->getFile(id);
		if (luaL_loadfile(thread, file.c_str()) != 0)
			lua_error(thread);
		lua_call(thread, 0, LUA_MULTRET);
		return lua_gettop(thread) - top;
	}

	// Resumes a Lua thread under its identity, refusing game scripts once execution has timed out.
	ScriptContext::Result ScriptContext::resume(lua_State* thread, int narg)
	{
		int n;
		{
			ScriptImpersonator impersonate(thread);
			if (exeState)
			{
				if (Security::Context::current().identity == Security::GameScript)
					throw std::runtime_error("Game script timout");
			}
			n = lua_resume(thread, narg);
		}

		switch (n)
		{
			case 0:
				return Success;

			case 1:
				if (!RobloxExtraSpace::get(thread)->yieldCaptured)
					yieldEvent->queueWaiter(thread);

				return Yield;

			default:
				reportError(thread);
				return Error;
		}
	}
}

// Returns the Lua thread count kept just before the global state, or zero if not open.
unsigned int RBX::ScriptContext::getThreadCount() const
{
	void* p = globalState;
	if (p != 0)
	{
		return **(int**)((char*)p - 0xc);
	}
	return 0;
}

namespace RBX
{
	// Calls a Lua function reference with pushed arguments and collects its results.
	void ScriptContext::call(const Lua::FunctionRef& f,
	    boost::function1<unsigned int, lua_State*, std::allocator<boost::function_base> > pushArguments,
	    boost::function2<void, lua_State*, unsigned int, std::allocator<boost::function_base> > readResults)
	{
		if (f.empty())
			throw std::runtime_error("Cannot call a nil function");
		Lua::lua_pushfunction(f.thread(), f);
		resume(f.thread(), pushArguments, readResults);
	}
}

using namespace RBX;

// Records a script and starts it unless it is disabled.
void ScriptContext::addScript(Script* script)
{
	if (scripts.insert(script).second == true)
	{
		if (!script->isDisabled())
			startScript(shared_from(script));
	}
}

// Starts a script's code in a new thread, or queues it while code or scripting is unavailable.
void ScriptContext::startScript(boost::shared_ptr<Script> script)
{
	if (scriptsDisabled)
	{
		pendingScripts.push_back(script);
		return;
	}

	boost::shared_ptr<const std::string> code = script->requestCode();

	if (!code)
	{
		pendingScripts.push_back(script);
		return;
	}

	openState();
	lua_State* thread = lua_newthread(globalState);

	if (!thread)
	{
		throw std::runtime_error(G3D::format("Unable to create a new thread for %s", script->getName().c_str()));
	}

	Lua::ScopedPopper popper(globalState, 1);

	// INFERRED: inline copy of ScriptContext::sandboxThread
	lua_newtable(thread);
	lua_newtable(thread);
	lua_pushliteral(thread, "__index");
	lua_pushvalue(thread, LUA_GLOBALSINDEX);
	lua_settable(thread, -3);
	lua_setmetatable(thread, -2);
	lua_replace(thread, LUA_GLOBALSINDEX);
	setThreadIdentity(thread, Security::GameScript);

	script->assoc.get<Lua::ThreadRef::NodePtr>() = Lua::ThreadRef::Node::create(thread);

	Lua::ObjectBridge::push(thread, script);
	lua_setfield(thread, LUA_GLOBALSINDEX, "script");

	std::string name = std::string("=") + script->getFullName();

	int loadResult = luaL_loadbuffer(thread, code->c_str(), code->length(), name.c_str());
	if (loadResult)
	{
		StandardOut::singleton()->print(MESSAGE_ERROR, Lua::tostringOrEmpty(thread, -1));
		lua_pop(thread, 1);
	}
	else
	{
		resume(thread, 0);
	}

	lua_settop(thread, 0);
}

namespace RBX
{
	Reflection::BoundProp<bool, true> ScriptContext::propScriptsDisabled("ScriptsDisabled", "State",
	    &ScriptContext::scriptsDisabled, &ScriptContext::onChangedScriptEnabled, Reflection::PropertyDescriptor::UI);
	static Reflection::BoundFuncDesc<ScriptContext, void(double), 1> func_SetTimeout(
	    &ScriptContext::setTimeout, "SetTimeout", "seconds", Reflection::FunctionDescriptor::AnyCaller);
}

RBX::ScriptContext::ScriptContext()
    : globalState(NULL),
      scripts(std::less<Script*>()),
      nextPendingScripts(boost::posix_time::second_clock::local_time()),
      scriptsDisabled(false),
      exeTime0(0),
      exeTime1(0),
      exeState(0)
{
	setName("Script Context");
}

RBX::ScriptContext::~ScriptContext() {}

namespace RBX
{
	// Lua stats(): returns the Stats service after a permission check.
	int ScriptContext::stats(lua_State* L)
	{
		Security::Context::current().requirePermission((Security::Permissions)1, "Stats");
		lua_pushlightuserdata(L, RBX_LUA_GLOBAL_SCRIPTCONTEXT);
		lua_gettable(L, LUA_GLOBALSINDEX);
		Instance* instance = (Instance*)lua_touserdata(L, -1);
		lua_pop(L, 1);
		Lua::SharedPtrBridge<Reflection::DescribedBase>::push(
		    L, shared_from(ServiceProvider::create<Stats::StatsService>(instance)));
		return 1;
	}
}

struct S;

int __cdecl invoke(S* s, int x)
{
	return (*reinterpret_cast<int(__cdecl**)(int)>(s))(x);
}

using namespace RBX::Lua;
using namespace RBX::Reflection;
using namespace RBX::Soundscape;

template <>
inline bool RBX::Reflection::TypedPropertyDescriptor<int>::equalValues(
    const RBX::Reflection::DescribedBase* a, const RBX::Reflection::DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

// a lot of stack space gets wasted for some reason

// INFERRED: the body at 0x49eef0 only runs the Network::Peer base constructor and stores vtable

namespace R = RBX::Reflection;

namespace RBX
{
	template <>
	template <>
	inline boost::shared_ptr<Reflection::Metadata::Properties>
	Creatable<Instance>::create<Reflection::Metadata::Properties>()
	{
		return boost::shared_ptr<Reflection::Metadata::Properties>(new Reflection::Metadata::Properties(), Deleter());
	}

	// Lua loadfile(): administrator only; compiles a content file and returns it or nil and an error.
	int ScriptContext::loadfile(lua_State* thread)
	{
		Security::Context::current().requirePermission(Security::Administrator, "loadfile");
		ContentId id(Lua::safe_lua_tostring(thread, -1));
		const std::string& file = ServiceProvider::create<ContentProvider>(&getContext(thread))->getFile(id);
		int results;
		if (luaL_loadfile(thread, file.c_str()) == 0)
			results = 1;
		else
		{
			lua_pushnil(thread);
			lua_insert(thread, -2);
			results = 2;
		}
		return results;
	}
}

// Gives a thread its own globals table that falls back to the shared globals.
void ScriptContext::sandboxThread(lua_State* thread)
{
	lua_newtable(thread);
	lua_newtable(thread);
	lua_pushliteral(thread, "__index");
	lua_pushvalue(thread, LUA_GLOBALSINDEX);
	lua_settable(thread, -3);
	lua_setmetatable(thread, -2);
	lua_replace(thread, LUA_GLOBALSINDEX);
}

int ScriptContext::tick(lua_State* L)
{
	lua_pushnumber(L, G3D::System::getTick());
	return 1;
}

// Lua delay(): schedules a function to run after the given number of seconds.
int ScriptContext::delay(lua_State* thread)
{
	if (lua_gettop(thread) < 2)
		throw std::runtime_error("delay function requires 2 arguments");

	double timout = lua_tonumber(thread, 1);

	Lua::ThreadRef functor(lua_newthread(thread));

	lua_pushvalue(thread, 2);
	lua_xmove(thread, functor.thread(), 1);

	getContext(thread).yieldEvent->queueWaiter(functor.thread(), timout);

	lua_pop(thread, 1);
	return 0;
}

// Lua wait(): queues the current thread to resume later and yields it.
int ScriptContext::wait(lua_State* thread)
{
	double timout = lua_tonumber(thread, 1);
	getContext(thread).yieldEvent->queueWaiter(thread, timout);
	return lua_yield(thread, 0);
}

void ScriptContext::onEvent(const RunService* source, RunTransition event)
{
	if (globalState)
		lua_gc(globalState, LUA_GCCOLLECT, 0);
}

// INFERRED: 00976b78 is a file-scope long of this unit: the timeout hook 005ae230 errors while it is > 0
static long timedOutScripts;

// (INFERRED name onHook) on getContext(L) (inlined: lightuserdata 0x43, lua_gettable
void ScriptContext::scriptHook(lua_State* L, lua_Debug* ar)
{
	if (*static_cast<volatile long*>(&timedOutScripts) > 0)
		getContext(L).onHook(L, ar);
}

// Sets an xtime to the current time plus the given number of milliseconds.
// INFERRED: a file-local copy of boost 1.34 libs/thread/src/timeconv.inl to_time(int milliseconds, xtime&) (that
static inline void to_time(int milliseconds, boost::xtime& xt)
{
	boost::xtime_get(&xt, boost::TIME_UTC);
	xt.sec += (milliseconds / 1000);
	xt.nsec += ((milliseconds % 1000) * 1000000);
	if (xt.nsec >= static_cast<int>(1000000000))
	{
		++xt.sec;
		xt.nsec -= 1000000000;
	}
}

// Watchdog thread loop that flags a script as timed out once it runs past its time limit.
// INFERRED name: watchdog, the "ScriptContext Timeout" thread.
void ScriptContext::watchdog()
{
	double timeout = exeTime0;

	while (getParent())
	{
		{
			boost::mutex::scoped_lock lock(exeMutex);

			if (timeout > 0)
			{
				boost::xtime xt;
				to_time(std::max(1, static_cast<int>(timeout * 1010.0)), xt);
				exeCondition.timed_wait(lock, xt);
			}
			else
			{
				exeCondition.wait(lock);
			}
		}

		boost::mutex::scoped_lock lock(exeMutex);

		if (exeTime0 != 0)
		{
			timeout = exeTime1 - G3D::System::getLocalTime();

			if (timeout <= 0)
			{
				timeout = exeTime0;

				if (InterlockedExchange(reinterpret_cast<volatile long*>(&exeState), 1) == 0)
					InterlockedIncrement(&timedOutScripts);
			}
		}
		else
		{
			timeout = -1.0;
		}
	}
}

// Each heartbeat renews the script time limit and periodically starts pending scripts.
void ScriptContext::onEvent(const RunService* source, Heartbeat event)
{
	if (exeTime0 > 0)
		exeTime1 = G3D::System::getLocalTime() + exeTime0;

	if (InterlockedExchange(reinterpret_cast<volatile long*>(&exeState), 0) == 1)
		InterlockedDecrement(&timedOutScripts);

	boost::posix_time::ptime t(boost::posix_time::second_clock::local_time());

	if (t >= nextPendingScripts)
	{
		startPendingScripts();
		nextPendingScripts = boost::posix_time::second_clock::local_time() + boost::posix_time::seconds(1);
	}

	if (yieldEvent)
		yieldEvent->resume(event);

	if (globalState)
		lua_gc(globalState, LUA_GCSTEP, 1);
}

// Starts every queued script, unless scripts are disabled.
void ScriptContext::startPendingScripts()
{
	if (!scriptsDisabled)
	{
		std::vector<boost::shared_ptr<Script> > copy(pendingScripts);
		pendingScripts.erase(pendingScripts.begin(), pendingScripts.end());
		std::for_each(copy.begin(), copy.end(), boost::bind(&ScriptContext::startScript, this, _1));
	}
}

// Tags a thread with its security identity and opens extra libraries it is allowed to use.
void ScriptContext::setThreadIdentity(lua_State* thread, Security::Identities identity)
{
	lua_pushlightuserdata(thread, RBX_LUA_GLOBAL_IDENTITY);
	lua_pushinteger(thread, identity);
	lua_settable(thread, LUA_GLOBALSINDEX);

	if (DebugSettings::singleton().ioEnabled)
	{
		lua_pushcfunction(thread, luaopen_io);
		lua_pushstring(thread, LUA_IOLIBNAME);
		lua_call(thread, 1, 0);
	}

	lua_pushstring(thread, "settings");
	lua_pushcfunction(thread, ScriptContext::settings);
	lua_settable(thread, LUA_GLOBALSINDEX);
}

// Lua settings(): administrator only; returns the global settings object.
int ScriptContext::settings(lua_State* thread)
{
	Security::Context::current().requirePermission(Security::Administrator, "settings()");
	Lua::ObjectBridge::push(thread, GlobalSettings::singleton());
	return 1;
}

ScriptContext::ScriptImpersonator::ScriptImpersonator(lua_State* thread)
    : Security::Impersonator(getThreadIdentity(thread))
{
}

namespace RBX
{
	namespace Lua
	{
		// Formats an enum item as "Enum.Type.Name" for Lua tostring.
		template <>
		int Bridge<EnumDescriptorItemPtr, false>::on_tostring(const EnumDescriptorItemPtr& object, lua_State* L)
		{
			std::string name = G3D::format("Enum.%s.%s", object->owner.name.c_str(), object->name.c_str());
			lua_pushstring(L, name.c_str());
			return 1;
		}

		template <>
		int Bridge<AllEnumDescriptorsPtr, false>::on_tostring(const AllEnumDescriptorsPtr& object, lua_State* L)
		{
			lua_pushstring(L, "Enums");
			return 1;
		}

		template <>
		int Bridge<EnumDescriptorPtr, false>::on_tostring(const EnumDescriptorPtr& object, lua_State* L)
		{
			lua_pushstring(L, object->name.c_str());
			return 1;
		}
	}

	boost::function0<void> background_function(
	    const boost::function0<void>& threadfunc, const char* name, int priority);

	// Sets the script time limit and starts the watchdog thread when one is needed.
	void ScriptContext::setTimeout(double seconds)
	{
		boost::mutex::scoped_lock lock(exeMutex);

		exeTime0 = seconds;
		exeTime1 = (exeTime0 != 0) ? G3D::System::getLocalTime() + exeTime0 : 0.0;

		if (exeTime0 != 0)
		{
			if (!exeThread)
			{
				exeThread.reset(new boost::thread(background_function(
				    boost::bind(&ScriptContext::watchdog, shared_from(this)), "ScriptContext Timeout", 0)));

				if (globalState)
					lua_sethook(globalState, ScriptContext::scriptHook, LUA_MASKCOUNT, 1000);
			}
			else
			{
				exeCondition.notify_all();
			}
		}
	}
}

// Lua print(): joins the arguments with tostring and writes them to the output.
int ScriptContext::print(lua_State* L)
{
	std::string msg;
	int top = lua_gettop(L);

	lua_getglobal(L, "tostring");

	for (int i = 1; i <= top; i++)
	{
		if (i > 1)
			msg += ' ';

		lua_pushvalue(L, -1);
		lua_pushvalue(L, i);
		lua_call(L, 1, 1);

		const char* str = lua_tostring(L, -1);

		if (!str)
			throw std::runtime_error("'tostring' must return a string to 'print'");

		msg += str;

		if (i > 1)
			fputs("\t", stdout);

		lua_pop(L, 1);
	}

	StandardOut::singleton()->print(MESSAGE_OUTPUT, msg.c_str());

	return 0;
}

namespace R = RBX::Reflection;

namespace RBX
{
	// Lua debug hook that aborts game scripts once execution has timed out.
	void ScriptContext::onHook(lua_State* L, lua_Debug* ar)
	{
		if (exeState)
		{
			if (Security::Context::current().identity == Security::GameScript)
				throw std::runtime_error("Game script timout");
		}
	}
}

static int contextCount = 0;
bool vvvvv;

// Opens one Lua library by calling its loader with the library name.
static inline void _openLibInline(lua_State* L, lua_CFunction f, const char* name)
{
	lua_pushcfunction(L, f);
	lua_pushstring(L, name);
	lua_call(L, 1, 0);
}

// Lua panic handler: logs the error and crashes on purpose.
static int panic(lua_State* L)
{
	StandardOut::singleton()->print(MESSAGE_ERROR, "Unprotected error in call to Lua API (%s)\n", lua_tostring(L, -1));
	RBXCRASH();
	return 0;
}

// Creates the Lua state, loads libraries and installs the Roblox globals.
void ScriptContext::openState()
{
	if (!globalState)
	{
		// INFERRED: dead debug-API references kept by the original (target tests a global flag, then calls each with
		// NULLs)
		if (vvvvv)
		{
			lua_getstack(NULL, NULL, NULL);
			lua_getinfo(NULL, NULL, NULL);
			lua_getlocal(NULL, NULL, NULL);
			lua_setlocal(NULL, NULL, NULL);
			lua_getupvalue(NULL, NULL, NULL);
			lua_setupvalue(NULL, NULL, NULL);
			lua_sethook(NULL, NULL, NULL, NULL);
			lua_gethook(NULL);
			lua_gethookmask(NULL);
			lua_gethookcount(NULL);
		}

		allocator.reset(new LuaAllocator());
		lua_State* L = lua_newstate(LuaAllocator::alloc, allocator.get());
		globalState = L;
		if (!globalState)
			throw std::runtime_error("Failed to create Lua state");
		contextCount++;
		lua_atpanic(L, panic);
		lua_pushlightuserdata(globalState, RBX_LUA_GLOBAL_SCRIPTCONTEXT);
		lua_pushlightuserdata(globalState, this);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pop(globalState, luaopen_base(globalState));
		_openLibInline(globalState, luaopen_string, LUA_STRLIBNAME);
		_openLibInline(globalState, luaopen_math, LUA_MATHLIBNAME);
		_openLibInline(globalState, luaopen_table, LUA_TABLIBNAME);
		Lua::Enums::registerClass(globalState);
		Lua::Enum::registerClass(globalState);
		Lua::EnumItem::registerClass(globalState);
		Lua::ObjectBridge::registerClass(globalState);
		Lua::SignalBridge::registerClass(globalState);
		Lua::SignalConnectionBridge::registerClass(globalState);
		Lua::CoordinateFrameBridge::registerClass(globalState);
		Lua::Vector3Bridge::registerClass(globalState);
		Lua::Color3Bridge::registerClass(globalState);
		Lua::BrickColorBridge::registerClass(globalState);
		Lua::ThreadRef::NodeBridge::registerClass(globalState);
		Lua::Enums::registerClassLibrary(globalState);
		Lua::Enum::registerClassLibrary(globalState);
		Lua::EnumItem::registerClassLibrary(globalState);
		Lua::CoordinateFrameBridge::registerClassLibrary(globalState);
		Lua::Vector3Bridge::registerClassLibrary(globalState);
		Lua::Color3Bridge::registerClassLibrary(globalState);
		Lua::BrickColorBridge::registerClassLibrary(globalState);
		Lua::ObjectBridge::registerClassLibrary(globalState);
		Lua::ObjectBridge::registerInstanceClassLibrary(globalState);
		Lua::SignalBridge::registerClassLibrary(globalState);
		Lua::ThreadRef::Node::create(globalState);
		lua_pushstring(globalState, "game");
		Lua::ObjectBridge::push(globalState, getRootAncestor()->shared_from_this());
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "workspace");
		Lua::ObjectBridge::push(globalState, ServiceProvider::find<Workspace>(this)->shared_from_this());
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "shared");
		lua_newtable(globalState);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "print");
		lua_pushcfunction(globalState, ScriptContext::print);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "tick");
		lua_pushcfunction(globalState, ScriptContext::tick);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "time");
		lua_pushcfunction(globalState, ScriptContext::time);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "wait");
		lua_pushcfunction(globalState, ScriptContext::wait);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "delay");
		lua_pushcfunction(globalState, ScriptContext::delay);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "printidentity");
		lua_pushcfunction(globalState, ScriptContext::printidentity);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "dofile");
		lua_pushcfunction(globalState, ScriptContext::dofile);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "loadfile");
		lua_pushcfunction(globalState, ScriptContext::loadfile);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "stats");
		lua_pushcfunction(globalState, ScriptContext::stats);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		lua_pushstring(globalState, "version");
		lua_pushcfunction(globalState, getVersion);
		lua_settable(globalState, LUA_GLOBALSINDEX);
		Lua::Enums::declareAllEnums(globalState);
		yieldEvent.reset(new Lua::YieldingThreads(this));

		// INFERRED: target tests the member at +0x1cc (exeThread in script/ScriptContext.h) and calls lua_sethook(L,
		// hook 005ae230, LUA_MASKCOUNT, 1000)
		if (exeThread)
			lua_sethook(globalState, ScriptContext::scriptHook, LUA_MASKCOUNT, 1000);
	}
}

namespace RBX
{
	int getVersion(lua_State* L)
	{
		lua_pushstring(L, Network::API::version.c_str());
		return 1;
	}
}

void RBX::ScriptContext::onChangedScriptEnabled(const Reflection::PropertyDescriptor&)
{
	if (scriptsDisabled)
		startPendingScripts();
}

// INFERRED: caller (CRobloxTreeCtrl::OnLButtonDblClk) declares the result as shared_ptr<Instance>; Script* converts
// implicitly.

namespace RBX
{
	template <typename Associated>
	template <typename U>
	bool Association<Associated>::contains() const
	{
		return items.size() > AssociationItemIndex<Associated, U>::get(count()) &&
		    items[AssociationItemIndex<Associated, U>::get(count())] != NULL;
	}

	// Deletes the associated item of one type, if present.
	template <typename Associated>
	template <typename U>
	void Association<Associated>::remove()
	{
		if (items.size() > AssociationItemIndex<Associated, U>::get(count()))
		{
			delete items[AssociationItemIndex<Associated, U>::get(count())];
			items[AssociationItemIndex<Associated, U>::get(count())] = NULL;
		}
	}
}

// Releases all Lua thread references held for a script.
void ScriptContext::disassociateState(Script* script)
{
	Association<Instance>& assoc = script->assoc;

	if (assoc.contains<Lua::ThreadRef::NodePtr>())
	{
		assoc.get<Lua::ThreadRef::NodePtr>()->eraseAllRefs();
		assoc.remove<Lua::ThreadRef::NodePtr>();
	}
}

// INFERRED: the file-static context counter of the original ScriptContext unit (dword 00976b74; decremented by

// Tears down the Lua state, releasing every script and reference first.
void ScriptContext::closeState()
{
	if (globalState)
	{
		commandLineSandbox.reset();

		try
		{
			Lua::ThreadRef::Node::get(globalState)->eraseAllRefs();

			std::set<Script*> copy = scripts;
			std::for_each(copy.begin(), copy.end(), boost::bind(&ScriptContext::disassociateState, this, _1));

			yieldEvent.reset(NULL);
		}
		catch (std::exception& e)
		{
			StandardOut::singleton()->print(MESSAGE_ERROR, "Exception thrown while cleaning up Lua: %s", e.what());
		}

		lua_close(globalState);
		contextCount--;

		{
			size_t heapSize, heapCount, maxHeapSize, maxHeapCount;
			allocator->getHeapStats(heapSize, heapCount, maxHeapSize, maxHeapCount);
			allocator->clearHeapMax();

			if (contextCount == 0 && (heapSize > 0 || heapCount > 0))
				StandardOut::singleton()->print(
				    MESSAGE_ERROR, "Script memory leaks: %d bytes, %d blocks", heapSize, heapCount);
		}

		globalState = NULL;
	}
}

// Forgets a script, releasing its thread and removing it from the pending queue.
void ScriptContext::removeScript(Script* script)
{
	if (scripts.erase(script))
	{
		disassociateState(script);

		std::vector<boost::shared_ptr<Script> >::iterator it =
		    std::find(pendingScripts.begin(), pendingScripts.end(), shared_from(script));
		if (it != pendingScripts.end())
			pendingScripts.erase(it);
	}
}

// Logs a script error, with a stack trace when stack tracing is enabled.
void ScriptContext::reportError(lua_State* thread)
{
	lua_Debug ar;

	StandardOut::singleton()->print(MESSAGE_ERROR, "%s", lua_tostring(thread, -1));

	if (DebugSettings::singleton().stackTracingEnabled)
	{
		if (lua_getstack(thread, 0, &ar))
		{
			bool hasStack = false;
			int level = 0;
			do
			{
				if (!lua_getstack(thread, level++, &ar))
					break;

				if (lua_getinfo(thread, "nSlu", &ar) && ar.currentline >= 0)
				{
					hasStack = true;
					char source[0x40];
					luaO_chunkid(source, ar.source, 0x40);
					if (ar.name)
						StandardOut::singleton()->print(
						    MESSAGE_INFO, "%s, line %d - %s %s", source, ar.currentline, ar.namewhat, ar.name);
					else
						StandardOut::singleton()->print(MESSAGE_INFO, "%s, line %d", source, ar.currentline);
				}
			} while (level < 12);

			if (hasStack && level < 12)
				StandardOut::singleton()->print(MESSAGE_INFO, "   stack end");
		}
	}
	else
	{
		StandardOut::singleton()->print(MESSAGE_ERROR, "%s", lua_tostring(thread, -1));
	}
}

// Moves run-service listeners and the stats item when the context changes place.
void ScriptContext::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
{
	Notifier<RunService, RunTransition>::disconnect(runService, this);
	Notifier<RunService, Heartbeat>::disconnect(runService, this);

	if (oldProvider && !newProvider)
		closeState();

	if (statsItem)
	{
		statsItem->setParent(NULL);
		statsItem.reset();
	}

	RunService* newRunService;

	if (newProvider)
	{
		Stats::StatsService* statsService = newProvider->create<Stats::StatsService>();
		if (statsService)
		{
			statsItem = Creatable<Instance>::create<Stats::Item>("Lua");
			statsItem->setParent(statsService);
			statsItem->createBoundChildItem("disabled", scriptsDisabled);
			statsItem->createChildItem<int>("threads", boost::bind(&ScriptContext::getThreadCount, this));
		}

		newRunService = newProvider->create<RunService>();
	}
	else
	{
		newRunService = NULL;
	}

	runService = shared_from(newRunService);
	Notifier<RunService, RunTransition>::connect(runService, this);
	Notifier<RunService, Heartbeat>::connect(runService, this);
}

// Pushes each value of a collection onto the Lua stack and returns the count.
static size_t pushArguments(const Reflection::ValueCollection& arguments, lua_State* thread)
{
	size_t result = 0;
	for (Reflection::ValueCollection::const_iterator it = arguments.begin(), end = arguments.end(); it != end; ++it)
		result += Lua::LuaArguments2008::push(*it, thread);

	return result;
}

namespace RBX
{
	void readReturnValues(std::auto_ptr<std::vector<Reflection::Value> >& values, lua_State* L, unsigned int count);
}

// Runs script text in a new thread with arguments and returns its results.
std::auto_ptr<Reflection::ValueCollection> ScriptContext::executeInNewThread(
    Security::Identities identity, const char* script, const char* name, const Reflection::ValueCollection& arguments)
{
	std::auto_ptr<Reflection::ValueCollection> result;
	executeInNewThread(identity, script, name, boost::bind(&pushArguments, boost::cref(arguments), _1),
	    boost::bind(&readReturnValues, boost::ref(result), _1, _2));
	return result;
}

// INFERRED: 005b03b0 binds two trivial free functions, identical-code folded in the client: readResults 0047d410
static size_t pushNoArguments(lua_State*)
{
	return 0;
}

static void readNoResults(lua_State*, size_t) {}

void ScriptContext::executeInNewThread(Security::Identities identity, const char* script, const char* name)
{
	executeInNewThread(identity, script, name, boost::bind(&pushNoArguments, _1), boost::bind(&readNoResults, _1, _2));
}

// Pushes arguments, resumes the thread and hands the return values to a reader.
void ScriptContext::resume(lua_State* thread, PushArgumentsClosure pushArguments, ReadResultsClosure readResults)
{
	int top = lua_gettop(thread);

	int narg = pushArguments(thread);

	if (resume(thread, narg) != Error)
	{
		const int returnCount = lua_gettop(thread) - top + 1;

		try
		{
			readResults(thread, returnCount);
		}
		catch (...)
		{
			lua_pop(thread, returnCount);
			throw;
		}

		lua_pop(thread, returnCount);
	}
	else
	{
		std::string err = Lua::tostringOrEmpty(thread, -1);
		lua_settop(thread, 0);
		throw std::runtime_error(err);
	}
}

// Creates a thread for an identity, compiles the script into it and runs it.
void ScriptContext::executeInNewThread(Security::Identities identity, const char* script, const char* name,
    PushArgumentsClosure pushArguments, ReadResultsClosure readResults)
{
	openState();

	lua_State* L;
	lua_State* newThread;

	if (identity == Security::CmdLine)
	{
		if (commandLineSandbox.empty())
		{
			{
				Lua::ThreadRef threadRef(lua_newthread(globalState));
				commandLineSandbox = threadRef;
			}

			if (commandLineSandbox.empty())
				throw std::runtime_error("Unable to create trusted sandbox thread");

			sandboxThread(commandLineSandbox.thread());
			setThreadIdentity(commandLineSandbox.thread(), Security::CmdLine);
			lua_pop(globalState, 1);
		}

		L = commandLineSandbox.thread();
		newThread = lua_newthread(L);
	}
	else
	{
		L = globalState;
		newThread = lua_newthread(L);
		sandboxThread(newThread);
		setThreadIdentity(newThread, identity);
	}

	if (!newThread)
	{
		StandardOut::singleton()->print(MESSAGE_ERROR, "ScriptContext::execute: Unable to create a new thread");
		throw std::runtime_error("Unable to create a new thread");
	}

	Lua::ScopedPopper popper(L, 1);

	std::string sName("=");

	if (name)
		sName += name;
	else
		sName += "Script";

	if (luaL_loadbuffer(newThread, script, strlen(script), sName.c_str()))
	{
		std::string err = Lua::tostringOrEmpty(newThread, -1);
		lua_pop(newThread, 1);

		StandardOut::singleton()->print(MESSAGE_ERROR, err.c_str());
		throw std::runtime_error(err);
	}

	resume(newThread, pushArguments, readResults);
}

// Calls a Lua function with a value collection and returns its results.
std::auto_ptr<Reflection::ValueCollection> ScriptContext::call(
    const Lua::FunctionRef& function, const Reflection::ValueCollection& arguments)
{
	std::auto_ptr<Reflection::ValueCollection> result;
	call(function, boost::bind(&pushArguments, boost::cref(arguments), _1),
	    boost::bind(&readReturnValues, boost::ref(result), _1, _2));
	return result;
}

namespace RBX
{
	namespace Lua
	{
		int LuaArguments2008::push(const Reflection::Value& value, lua_State* const L)
		{
			if (value.isVoid())
				return 0;

			if (value.isType<int>())
			{
				lua_pushinteger(L, value.cast<int>());
				return 1;
			}
			if (value.isType<bool>())
			{
				lua_pushboolean(L, value.cast<bool>());
				return 1;
			}
			if (value.isType<float>())
			{
				lua_pushnumber(L, value.cast<float>());
				return 1;
			}
			if (value.isType<double>())
			{
				lua_pushnumber(L, value.cast<double>());
				return 1;
			}
			if (value.isType<FunctionRef>())
			{
				lua_pushfunction(L, value.cast<const FunctionRef&>());
				return 1;
			}
			if (value.isType<std::string>())
			{
				lua_pushstring(L, value.cast<const std::string&>().c_str());
				return 1;
			}
			if (value.isType<G3D::Vector3>())
			{
				Vector3Bridge::pushVector3(L, value.cast<const G3D::Vector3&>());
				return 1;
			}
			if (value.isType<G3D::CoordinateFrame>())
			{
				CoordinateFrameBridge::pushCoordinateFrame(L, value.cast<const G3D::CoordinateFrame&>());
				return 1;
			}
			if (value.isType<G3D::Color3>())
			{
				Color3Bridge::pushColor3(L, value.cast<const G3D::Color3&>());
				return 1;
			}
			if (value.isType<BrickColor>())
			{
				BrickColorBridge::pushNewObject(L, value.cast<const BrickColor&>());
				return 1;
			}
			if (value.isType<ContentId>())
			{
				lua_pushstring(L, value.cast<const ContentId&>().toString().c_str());
				return 1;
			}
			if (value.isType<boost::shared_ptr<Instance> >())
			{
				ObjectBridge::push(L, value.cast<const boost::shared_ptr<Instance> &>());
				return 1;
			}
			if (value.isType<boost::shared_ptr<Reflection::DescribedBase> >())
			{
				ObjectBridge::push(L, value.cast<const boost::shared_ptr<Reflection::DescribedBase> &>());
				return 1;
			}
			if (value.isType<Reflection::ValueCollection>())
			{
				const Reflection::ValueCollection& v = value.cast<const Reflection::ValueCollection&>();
				return pushTable(v.begin(), v.end(), L);
			}
			if (value.isType<Reflection::Tuple>())
			{
				const Reflection::Tuple& tuple = value.cast<const Reflection::Tuple&>();
				int count = 0;
				for (Reflection::ValueCollection::const_iterator it = tuple.values.begin(), end = tuple.values.end(); it != end; ++it)
					count += push(*it, L);
				return count;
			}
			if (value.isType<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >())
			{
				boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > v =
				    value.cast<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >();
				if (v)
					return pushTable(v->begin(), v->end(), L);
				lua_createtable(L, 0, 0);
				return 1;
			}
			return 0;
		}
	}
}
