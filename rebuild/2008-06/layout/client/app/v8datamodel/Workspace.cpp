// Workspace.cpp
// Workspace: world stepping, camera, mouse commands, input, 3D adornments, COM errors and stats.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#undef _RELEASEASSERT
#include "v8datamodel/Workspace.h"
#include "v8datamodel/DataModel.h"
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
#include "humanoid/Humanoid2008.h"
#include "v8xml/SerializerV2.h"
#include "tool/DecalTool.h"
#include "v8datamodel/PhysicsService.h"
#include "v8datamodel/JointsService.h"

namespace RBX
{
	// ctor 005a4420, execute 005a45b0, call<shared_ptr<const Instances> > 005a44d0
	static Reflection::BoundFuncDesc<Workspace, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(ContentId), 1> func_insertContent(&Workspace::insertContent, "InsertContent", "url", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<Workspace, void(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >), 1> func_makeJoints(&Workspace::makeJoints, "MakeJoints", "objects", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<Workspace, void(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >), 1> func_breakJoints(&Workspace::breakJoints, "BreakJoints", "objects", Reflection::FunctionDescriptor::AnyCaller);
	// ctor 005a4860, execute 005a4910
	static Reflection::BoundFuncDesc<Workspace, void(bool), 1> func_setPhysicsThrottleEnabled(&Workspace::setThrottleEnabled, "SetPhysicsThrottleEnabled", "value", Reflection::FunctionDescriptor::AnyCaller);
	// ctor 005a4a00, execute 005a4a80
	static Reflection::BoundFuncDesc<Workspace, void(), 0> func_zoomToExtents(&Workspace::zoomToExtents, "ZoomToExtents", Reflection::FunctionDescriptor::AnyCaller);

	// ctor 005a3be0
	Reflection::RefPropDescriptor<Workspace, Camera> currentCameraProxyProp("CurrentCamera", "Data", &Workspace::getCamera, &Workspace::setCamera, Reflection::PropertyDescriptor::STANDARD);

	// Sets the current camera and notifies on change.
	void Workspace::setCamera(Camera* value)
	{
		if (value != currentCamera.get())
		{
			currentCamera = shared_from(value);
			raisePropertyChanged(currentCameraProxyProp);
		}
	}

	// 005a0de0
}

#undef _RELEASEASSERT

namespace RBX {
#define RBX_SURFACE_NAME(T) \
template<> const Name& Named<SurfaceTool, s##T>::getName() const { return NativeToolName<T>::get(); }
	RBX_SURFACE_NAME(GlueTool)
	RBX_SURFACE_NAME(WeldTool)
	RBX_SURFACE_NAME(StudsTool)
	RBX_SURFACE_NAME(InletTool)
	RBX_SURFACE_NAME(HingeTool)
	RBX_SURFACE_NAME(RightMotorTool)
	RBX_SURFACE_NAME(LeftMotorTool)
	RBX_SURFACE_NAME(OscillateMotorTool)
#undef RBX_SURFACE_NAME

	extern template boost::shared_ptr<ModelInstance> Creatable<Instance>::create<ModelInstance>();

	boost::shared_ptr<ModelInstance> Workspace::group(std::vector<boost::shared_ptr<Instance> >::const_iterator first,
	                                                   std::vector<boost::shared_ptr<Instance> >::const_iterator last) {
	    boost::shared_ptr<ModelInstance> result = Creatable<Instance>::create<ModelInstance>();
	    result->setParent(this);
	    for (; first != last; ++first) (*first)->setParent(result.get());
	    return result;
	}

	// Selects every visible, unlocked child of the workspace.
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

namespace Profiling {
		class CodeProfiler;
}
}

// Sets the hardware cursor to the one wanted by the current mouse command.
// 005a38f0
void RBX::Workspace::setCursor(Adorn* adorn)
{
	UserInputBase* userInput = ServiceProvider::create<ControllerService>(this)->getHardwareDevice();
	if (userInput)
		userInput->setCursorId(adorn, getCurrentMouseCommand()->getCursorId());
}

// INFERRED: destroyJointsInTreeShared (name for 005a2330 chosen from the function's behavior)

namespace RBX {
	template<int N>
	void __cdecl wrapper(Instance* instance);

	// Breaks joints on a part, or recurses into the children of anything else.
	template<int N>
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

// 005a3cb0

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

	void __declspec(noinline) Workspace::setThrottleEnabled(bool)
	{
	}

	void append(const boost::shared_ptr<Instance>& item, std::vector<boost::shared_ptr<Instance> >* values)
	{
		values->push_back(item);
	}

	// Makes sure the current camera lives in the workspace, finding or creating one if not.
	void Workspace::verifyCamera()
	{
		if (currentCamera)
		{
			Instance* parent = currentCamera->getParent();
			if (parent == this || isAncestorOf(parent))
				return;
		}
		boost::shared_ptr<Camera> camera = shared_from(findFirstChildOfType<Camera>());
		if (!camera)
		{
			camera = boost::shared_polymorphic_downcast<Camera>(cameraTemplate->clone()); // exe 005a1680 = shared_polymorphic_downcast<Camera,Instance>
			camera->setParent(this);
		}
		setCamera(camera.get());
	}

	template<> template<> boost::shared_ptr<Selection> Creatable<Instance>::create<Selection>();

	// Named<...>::getName for the tool classes.

	template<> const Name& Named<MouseCommand, sCloneTool>::getName() const { return NativeToolName<CloneTool>::get(); }
	template<> const Name& Named<SurfaceTool, sFlatTool>::getName() const { return NativeToolName<FlatTool>::get(); }
	template<> const Name& Named<MouseCommand, sGameTool>::getName() const {
	    return NativeToolName<GameTool>::get();
	}
	template<> const Name& Named<MouseCommand, sGrabTool>::getName() const { return NativeToolName<GrabTool>::get(); }

	template<> const Name& Named<MouseCommand, sHammerTool>::getName() const { return NativeToolName<HammerTool>::get(); }
	template<> const Name& Named<MouseCommand, sLaserTool>::getName() const { return NativeToolName<LaserTool>::get(); }
	template<> const Name& Named<SurfaceTool, sModelSetFrontTool>::getName() const { return NativeToolName<ModelSetFrontTool>::get(); }
	template<> const Name& Named<ModelTool, sAnchorTool>::getName() const { return NativeToolName<AnchorTool>::get(); }
	template<> const Name& Named<ModelTool, sLockTool>::getName() const { return NativeToolName<LockTool>::get(); }

	template<> const Name& Named<ArrowToolBase, sArrowTool>::getName() const { return NativeToolName<ArrowTool>::get(); }  // 005a1830
	template<> const Name& Named<ArrowToolBase, sResizeTool>::getName() const {
	    return NativeToolName<ResizeTool>::get();
	}
	template<> const Name& Named<ShootTool,sRocketTool>::getName() const { return NativeToolName<RocketTool>::get(); }
	template<> const Name& Named<ShootTool,sSlingshotTool>::getName() const { return NativeToolName<SlingshotTool>::get(); }
	// isChecked: one template body, instantiated per tool.
	template<class Tool, class Base> bool TToolVerb<Tool, Base>::isChecked() const {
	    MouseCommand* command = this->dataModel->getWorkspace()->getCurrentMouseCommand();
	    if (command) return typeid(Tool) == typeid(*command);
	    return false;
	}

	template boost::shared_ptr<Workspace> shared_from<Workspace>(Workspace*);

	template boost::shared_ptr<WorkspaceStatsItem>
		Creatable<Instance>::create<WorkspaceStatsItem, Workspace*, World*, RunService*>(Workspace*, World*, RunService*);

	char sWorkspace[] = "Workspace";

	template<>
	const Name& NonFactoryProduct<RootInstance, sWorkspace>::getClassName() const
	{
		return className();
	}
}

namespace ATL
{
	HRESULT __stdcall AtlReportError(REFCLSID, const char*, DWORD, const char*, REFIID, HRESULT);
}

// Reports a COM error and throws it as an OLE exception.
__declspec(noreturn) void __cdecl raiseWorkspaceError(HRESULT hr, REFCLSID context)
{
	char buffer[1024];
	COleException* e = new COleException;
	e->m_sc = E_NOTIMPL;
	e->GetErrorMessage(buffer, 1024, 0);
	ATL::AtlReportError(context, buffer, 0, NULL, IID_NULL, hr);
	throw e;
}

extern void __cdecl reportWorkspaceStatus(unsigned short, const char*);

// Formats an HRESULT with file and line and sends it to the status log.
void __cdecl reportWorkspaceHResult(int severity, HRESULT code, const char* file, int line)
{
	COleException error;
	char buffer[1024];
	error.m_sc = code;
	error.COleException::GetErrorMessage(buffer, 1024, 0);
	CStringA message;
	message.Format("HRESULT = %d: %s\n%s(%d)", code, buffer, file, line);
	reportWorkspaceStatus((unsigned short)severity, message);
}

// Writes a status message to standard out at the matching severity.
void __cdecl reportWorkspaceStatus(unsigned short status, const char* message)
{
	switch (status)
	{
	case 0:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
		break;
	case 1:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "%s", message);
		break;
	case 4:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
		break;
	case 8:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
		break;
	case 16:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "%s", message);
		break;
	}
}

HRESULT validateWorkspaceSiteUrl(const wchar_t* url)
{
	return RBX::Http::trustCheck(CString(url)) ? S_OK : E_FAIL;
}

// Rejects URLs from the untrusted zone, then validates the site address.
HRESULT validateWorkspaceSiteZone(const wchar_t* url, DWORD zone)
{
	if (zone == URLZONE_UNTRUSTED)
		return E_FAIL;
	return validateWorkspaceSiteUrl(url);
}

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

	// Joins or unjoins a part, or recurses into children.
	template<bool isJoin>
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

	// Creates the camera and profiling items and names the workspace.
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
		world->getProfileWorldStep().parent = profileWorkspaceStepInner.get();
		profileWorkspaceAssemble->parent = profileWorkspaceStep.get();
		profileRunServiceStepped->parent = profileWorkspaceStep.get();
		profileRunServiceHeartbeat->parent = profileWorkspaceStep.get();
	}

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

	// Downloads a model by content id, parses it and inserts its instances into the workspace.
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

	// Starts simulation, switching the camera mode and running the scripts that were waiting.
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

	// Inserts a model by content id and returns the list of inserted instances.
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

	// Draws the current mouse command's overlay and the workspace's 2D items.
	// @005a0660 ?render2d@Workspace
	void Workspace::render2d(Adorn* adorn)
	{
		// INFERRED: target body reads currentCommand directly; accessor adds an assert absent from original code.
		currentCommand.get()->render2d(adorn);
		render2dItems(adorn);
	}

// 005a0e40

// 005a31b0
// 005a0930

// 005a23f0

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

	// Frames the camera on the place contents for server-side thumbnail rendering.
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
	// @005a3d40 (205 B; INFERRED name startDecalDrag, later Roblox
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

	namespace Stats
	{
		// Creates a named float statistics item as a child.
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

		// Creates a named double statistics item as a child.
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

// 005a0e30
void RBX::Workspace::update()
{
	world->update();
}

namespace RBX
{
	extern template boost::shared_ptr<PhysicsService> Creatable<Instance>::create<PhysicsService>();

	double statsFPS(Profiling::CodeProfiler*);

	// Builds the statistics tree of frame rate, CPU, world and physics counters.
	WorkspaceStatsItem::WorkspaceStatsItem(
	    const Workspace* workspace, const World* world, const RunService* runService)
	{
		setName("Workspace");
		createChildItem<double>("FPS", boost::bind(&statsFPS, workspace->profileWorkspaceStep.get()));
		createChildItem<float>("Environment Speed %", boost::bind(&World::getThrottlePercentage, world));
		createChildItem<double>("Physics CPU %", boost::bind(&RunService::getPhysicsCpuPercent, runService));
		createChildItem<double>("Render CPU %", boost::bind(&RunService::getRenderCpuPercent, runService));
		createChildItem<double>("Ui CPU %", boost::bind(&RunService::getUiCpuPercent, runService));
		createChildItem<double>("Idle CPU %", boost::bind(&RunService::getIdleCpuPercent, runService));
		Stats::Item* pDataModelStep =
		    createBoundChildItem(*workspace->profileWorkspaceStep);
		Stats::Item* pWorkspaceStep =
		    pDataModelStep->createBoundChildItem(*workspace->profileWorkspaceStepInner);
		Stats::Item* pWorldStep =
		    pWorkspaceStep->createBoundChildItem(*world->profilingWorldStep);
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
		contacts->createChildItem<int>("CtctStageCtcts", boost::bind(&World::getMetric, world, IWorldStage::NUM_CONTACTSTAGE_CONTACTS));
		contacts->createChildItem<int>("SteppingCtcts", boost::bind(&World::getMetric, world, IWorldStage::NUM_STEPPING_CONTACTS));
		contacts->createChildItem<int>("TouchingCtcts", boost::bind(&World::getMetric, world, IWorldStage::NUM_TOUCHING_CONTACTS));
		contacts->createChildItem<int>("MaxTreeDepth", boost::bind(&World::getMetric, world, IWorldStage::MAX_TREE_DEPTH));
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
