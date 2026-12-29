// Workspace.cpp
// Workspace: world stepping, camera, mouse commands, input, 3D adornments, COM errors and stats.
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
#include "WorkspaceSiteChecks.h"
#include "v8tree/ServiceFind.h"
#include "v8tree/InstanceAncestry.h"
#include "v8kernel/Kernel.h"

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
}

#include "v8datamodel/DataModel.h"
#include "tool/AxisMoveTool.h"

namespace RBX
{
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

#include "v8datamodel/ChangeHistoryService.h"

// INFERRED: names from BoundFuncDesc N=0 registrations at 007f40b0 ("GetCanUndo",
#include <string>
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/HistoryRecord.h"
#include "v8tree/Instance.h"
#include "security/SecurityContext.h"
#include <boost/bind.hpp>
#include <algorithm>
#include <deque>
#include <stdexcept>
#include "v8datamodel/Lighting.h"
#include "DHTMLWindowService.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/SpecialShape.h"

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
}
