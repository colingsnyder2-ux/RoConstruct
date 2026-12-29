// Tool.cpp
// Tool behaviour: pickup, equip states, grip orientation, activation and tool mouse command.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Tool.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Mouse.h"
#include "humanoid/Humanoid.h"
#include "Network/Players.h"
#include "v8datamodel/Backpack.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/ToolMouseCommand.h"
#include "StandardVerbs.h"
#include "tool/DecalTool.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8tree/ServiceFind.h"

namespace RBX
{
	extern Reflection::PropDescriptor<Tool, G3D::CoordinateFrame> prop_Grip;
	extern Reflection::SignalDesc<Tool, void(boost::shared_ptr<Instance>)> event_Equipped;
	extern Reflection::SignalDesc<Tool, void(void)> event_Unequipped;
	extern Reflection::SignalDesc<Tool, void(void)> event_Activated;
	extern Reflection::SignalDesc<Tool, void(void)> event_Deactivated;

	Tool::ToolState Tool::computeDesiredState(Instance* testParent)
	{
		Humanoid* humanoid = Humanoid::modelIsCharacter(testParent);
		if (!humanoid)
			return IN_WORKSPACE;

		if (!humanoid->getTorso())
			return IN_CHARACTER;

		if (!humanoid->findRightArm() || !humanoid->findRightShoulder())
			return HAS_TORSO;

		return EQUIPPED;
	}

	// False if the character holds a tool that cannot currently be unequipped.
	bool Tool::characterCanUnequipTool(ModelInstance* character)
	{
		if (character && Humanoid::modelIsCharacter(character))
		{
			Tool* tool = character->findFirstChildOfType<Tool>();
			if (tool)
				return tool->canUnequip();
		}

		return true;
	}

	void Tool::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			if (IRenderable* renderable = dynamic_cast<IRenderable*>(getChild(i)))
				renderable->render3dSelect(adorn, selectState);
		}
	}

	void Tool::onLocalClicked()
	{
		Network::Player* localPlayer = Network::Players::findLocalPlayer(this);
		if (localPlayer && characterCanUnequipTool(localPlayer->getCharacter()))
		{
			if (getParent() == localPlayer->getPlayerBackpack())
			{
				moveAllToolsToBackpack(localPlayer);
				setParent(localPlayer->getCharacter());
			}
			else
			{
				setParent(localPlayer->getPlayerBackpack());
			}
		}
	}

	// Puts the tool back in the local player's backpack when another tool is clicked.
	void Tool::onLocalOtherClicked()
	{
		Network::Player* localPlayer = Network::Players::findLocalPlayer(this);
		if (localPlayer && characterCanUnequipTool(localPlayer->getCharacter()))
		{
			if (getParent() != localPlayer->getPlayerBackpack())
			{
				setParent(localPlayer->getPlayerBackpack());
			}
		}
	}

	void Tool::moveAllToolsToBackpack(Network::Player* player)
	{
		if (player && player->getCharacter())
		{
			ModelInstance* character = player->getCharacter();

			while (Tool* tool = character->findFirstChildOfType<Tool>())
			{
				tool->setParent(player->getPlayerBackpack());
			}
		}
	}

	// Gives a tool lying in the world to the player whose character touches its handle.
	void Tool::onEvent_HandleTouched(boost::shared_ptr<Instance> other)
	{
		if (backendToolState == IN_WORKSPACE)
		{
			Instance* character = other->getParent();

			if (computeDesiredState(character) == EQUIPPED &&
			    characterCanUnequipTool(dynamic_cast<ModelInstance*>(character)))
			{
				if (Network::Player* player = Network::Players::getPlayerFromCharacter(character))
				{
					if (canBePickedUpByPlayer(player))
					{
						moveAllToolsToBackpack(player);
						setParent(character);
					}
				}
			}
		}
	}

	// Welds the handle to the character's right arm when the tool is equipped.
	void Tool::upTo_Equipped()
	{
		handleTouched.disconnect();

		std::vector<boost::weak_ptr<PartInstance> > parts;
		PartInstance::findParts(this, parts);
		DragUtilities::unJoinFromOutsiders(parts);

		Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
		PartInstance* arm = humanoid->getRightArm();
		PartInstance* handle = const_cast<PartInstance*>(getHandleConst());
		if (handle)
			handle->setCanCollide(false);

		buildWeld(arm, handle, humanoid->getRightArmGrip(), grip, "RightGrip");
	}

	// Changes the local tool state, firing the equip and activation events for the transition.
	void Tool::setBackendToolStateNoReplicate(int value)
	{
		ToolState state = (ToolState)value;

		if (backendToolState < EQUIPPED && state >= EQUIPPED)
		{
			onEquipping();
			event_Equipped.fire(this, getMouse());
		}

		if (state == ACTIVATED)
			event_Activated.fire(this);

		if (backendToolState == ACTIVATED)
			event_Deactivated.fire(this);

		if (backendToolState >= EQUIPPED && state < EQUIPPED)
		{
			event_Unequipped.fire(this);

			if (toolMouseCommand)
			{
				toolMouseCommand = NULL;
				workspace->setDefaultMouseCommand();
				workspace = NULL;
			}
		}

		backendToolState = state;
	}

	// Updates the tool state when it moves between the workspace, backpacks and characters.
	// onAncestorChanged.
	void Tool::onAncestorChanged(const AncestorChanged& event)
	{
		ToolState oldState = backendToolState;

		const ServiceProvider* oldProvider = ServiceProvider::findServiceProvider(event.oldParent);
		const ServiceProvider* newProvider = ServiceProvider::findServiceProvider(event.newParent);

		if (oldProvider)
		{
			if (Network::Players::backendProcessing(oldProvider, true))
				setDesiredState(NOTHING, oldProvider);
			else
				setBackendToolStateNoReplicate(NOTHING);
		}

		Instance::onAncestorChanged(event);

		if (newProvider)
		{
			if (Network::Players::backendProcessing(newProvider, true))
			{
				rebuildBackendState();
			}
			else if (getParent() == Network::Players::findLocalCharacter(this))
			{
				if (oldState >= EQUIPPED)
					setBackendToolStateNoReplicate(HAS_TORSO);

				setBackendToolStateNoReplicate(EQUIPPED);
			}
		}
	}

	// Sets the grip offset and applies it to the existing weld.
	// setGrip.
	void Tool::setGrip(const G3D::CoordinateFrame& value)
	{
		if (value != grip)
		{
			grip = value;

			if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
				workspace->raiseDrawChanged();

			raisePropertyChanged(prop_Grip);

			if (weld)
				weld->setC1(grip);
		}
	}

	const char sTool[] = "Tool"; // 008416d0 (classDescriptor 005c3810, constructor setName)

	// INFERRED: prop_Grip and the event_* descriptors have external linkage.
	Reflection::PropDescriptor<Tool, G3D::CoordinateFrame> prop_Grip(
	    "Grip", "Appearance", &Tool::getGrip, &Tool::setGrip, Reflection::PropertyDescriptor::STREAMING);
	static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripPos(
	    "GripPos", "Appearance", &Tool::getGripPos, &Tool::setGripPos, Reflection::PropertyDescriptor::UI);
	static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripForward(
	    "GripForward", "Appearance", &Tool::getGripForward, &Tool::setGripForward, Reflection::PropertyDescriptor::UI);
	static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripUp(
	    "GripUp", "Appearance", &Tool::getGripUp, &Tool::setGripUp, Reflection::PropertyDescriptor::UI);
	static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripRight(
	    "GripRight", "Appearance", &Tool::getGripRight, &Tool::setGripRight, Reflection::PropertyDescriptor::UI);
	extern "C" Reflection::PropDescriptor<Tool, int> prop_BackendToolState("BackendToolState", "Appearance",
	    &Tool::getBackendToolState, &Tool::setBackendToolState, Reflection::PropertyDescriptor::STREAMING);
	Reflection::PropDescriptor<Tool, int> prop_FrontendActivationState("ActivationState", "Appearance",
	    &Tool::getFrontendActivationState, &Tool::setFrontendActivationState,
	    Reflection::PropertyDescriptor::STREAMING);
	Reflection::BoundProp<bool, 1> Tool::prop_Enabled(
	    "Enabled", "State", &Tool::enabled, Reflection::PropertyDescriptor::STANDARD);
	Reflection::SignalDesc<Tool, void(boost::shared_ptr<Instance>)> event_Equipped("Equipped", "mouse");
	Reflection::SignalDesc<Tool, void(void)> event_Unequipped("Unequipped");
	Reflection::SignalDesc<Tool, void(void)> event_Activated("Activated");
	Reflection::SignalDesc<Tool, void(void)> event_Deactivated("Deactivated");

	// Loads a property from XML but ignores the saved tool state properties.
	// readProperty.
	void Tool::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
	{
		const Name* name = NULL;
		if (const XmlAttribute* attrib = propertyElement->findAttribute(name_name))
		{
			if (attrib->getValue(name))
			{
				if (name->name == "BackendToolState" || name->name == "ActivationState")
					return;
			}
		}

		Instance::readProperty(propertyElement, binder);
	}

	__declspec(noinline) void Tool::downFrom_InCharacter()
	{
		characterChildAdded.disconnect();
		characterChildRemoved.disconnect();
	}

	__declspec(noinline) void Tool::downFrom_HasTorso()
	{
		torsoChildAdded.disconnect();
		torsoChildRemoved.disconnect();
	}

	const G3D::Vector3 Tool::getGripPos() const
	{
		return grip.translation;
	}

	const G3D::Vector3 Tool::getGripForward() const
	{
		return grip.lookVector();
	}

	const G3D::Vector3 Tool::getGripUp() const
	{
		return grip.upVector();
	}

	const G3D::Vector3 Tool::getGripRight() const
	{
		return grip.rightVector();
	}

	const PartInstance* Tool::getHandleConst() const
	{
		return dynamic_cast<PartInstance*>(findFirstChildByName("Handle"));
	}

	PartInstance* Tool::getHandle()
	{
		return const_cast<PartInstance*>(getHandleConst());
	}

	const G3D::CoordinateFrame Tool::getLocation() const
	{
		const PartInstance* handle = getHandleConst();
		return handle ? handle->getCoordinateFrame() : G3D::CoordinateFrame();
	}

	Tool::~Tool() {}

	// Sets and replicates the tool's backend state.
	void Tool::setBackendToolState(int value)
	{
		if (value != backendToolState)
		{
			setBackendToolStateNoReplicate(value);
			raisePropertyChanged(prop_BackendToolState);
		}
	}

	// computeDesiredState() is inlined into rebuildBackendState.
	Tool::ToolState Tool::computeDesiredState()
	{
		if (!getHandleConst())
			return NOTHING;

		if (!Workspace::contextInWorkspace(this))
			return HAS_HANDLE;

		return computeDesiredState(getParent());
	}

	void Tool::rebuildBackendState()
	{
		ToolState desiredState = computeDesiredState();
		setDesiredState(desiredState, ServiceProvider::findServiceProvider(this));
	}

	void Tool::onEvent_RemovedBackend(boost::shared_ptr<Instance> child)
	{
		if (ServiceProvider::findServiceProvider(this) && child.get() != this)
		{
			if (child.get() == weld.get())
				setDesiredState(HAS_TORSO, ServiceProvider::findServiceProvider(this));

			rebuildBackendState();
		}
	}

	// Listens for touches on the handle, or disconnects if there is no handle.
	void Tool::connectTouchEvent()
	{
		if (const PartInstance* handle = getHandleConst())
		{
			handleTouched = PartInstance::event_Touched.connect(
			    const_cast<PartInstance*>(handle), boost::bind(&Tool::onEvent_HandleTouched, this, _1), 10);
		}
		else
		{
			handleTouched.disconnect();
		}
	}

	// Removes the grip weld on unequip and drops the handle in front of the character.
	void Tool::downFrom_Equipped()
	{
		ModelInstance* character = NULL;

		if (weld)
		{
			if (PartInstance* part0 = weld->getPart0())
				character = dynamic_cast<ModelInstance*>(part0->getParent());

			weld->setParent(NULL);
			weld.reset();
		}

		if (PartInstance* handle = getHandle())
		{
			handle->setCanCollide(true);

			if (Humanoid::modelIsCharacter(character))
			{
				G3D::CoordinateFrame cf = character->getLocation();
				G3D::Vector3 pos = cf.translation;
				pos.y += 4;
				pos += cf.lookVector() * 8;

				handle->moveToPoint(pos);
				handle->setRotationalVelocity(G3D::Vector3(1, 1, 1));
			}
		}

		connectTouchEvent();
	}

	// For the local character, installs the tool's mouse command on the workspace.
	void Tool::onEquipping()
	{
		if (getParent() && getParent() == Network::Players::findLocalCharacter(this))
		{
			workspace = ServiceProvider::find<Workspace>(this);
			toolMouseCommand = new ToolMouseCommand(workspace, this);
			workspace->setMouseCommand(toolMouseCommand);
		}
	}

	void Tool::setGripPos(const G3D::Vector3& v)
	{
		setGrip(G3D::CoordinateFrame(grip.rotation, v));
	}

	void Tool::setGripForward(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = grip;
		G3D::Vector3 oldX = c.rotation.getColumn(0);
		G3D::Vector3 oldY = c.rotation.getColumn(1);

		G3D::Vector3 z = -v.direction();
		G3D::Vector3 x = oldY.cross(z);
		x.unitize();

		G3D::Vector3 y = z.cross(x);
		y.unitize();

		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);

		setGrip(c);
	}

	Tool::Tool() : backendToolState(NOTHING), frontendActivationState(0), toolMouseCommand(NULL), enabled(true)
	{
		setName(sTool);
	}

	// drawSelected inlines as backendToolState >= EQUIPPED (+0x1c4 >= 5).
	void Tool::setFrontendActivationState(int value)
	{
		int prevState = frontendActivationState;

		if (value > frontendActivationState)
		{
			frontendActivationState = value;
			raisePropertyChanged(prop_FrontendActivationState);

			if (ServiceProvider::findServiceProvider(this) && Network::Players::backendProcessing(this, true) &&
			    Tool::drawSelected())
			{
				if (value - 1 > prevState)
					setBackendToolState((value - 1) % 2 == 0 ? EQUIPPED : ACTIVATED);

				setBackendToolState(value % 2 == 0 ? EQUIPPED : ACTIVATED);
			}
		}
	}

	boost::shared_ptr<Mouse> Tool::getMouse()
	{
		boost::shared_ptr<Mouse> mouse;

		if (toolMouseCommand)
			mouse = toolMouseCommand->getMouse();
		else
			mouse = Creatable<Instance>::create<Mouse>();

		return mouse;
	}

	__declspec(noinline) void Tool::activate()
	{
		setFrontendActivationState(frontendActivationState + (frontendActivationState % 2) + 1);
	}

	__declspec(noinline) void Tool::deactivate()
	{
		setFrontendActivationState(frontendActivationState + ((frontendActivationState + 1) % 2) + 1);
	}

	void Tool::onEvent_AddedBackend(boost::shared_ptr<Instance> instance)
	{
		if (instance.get() != this)
			rebuildBackendState();
	}

	// Watches the character's children for changes while the tool is in the character.
	void Tool::upTo_InCharacter()
	{
		characterChildAdded =
		    Instance::event_childAdded.connect(getParent(), boost::bind(&Tool::onEvent_AddedBackend, this, _1), 10);
		characterChildRemoved =
		    Instance::event_childRemoved.connect(getParent(), boost::bind(&Tool::onEvent_RemovedBackend, this, _1), 10);
	}

	// Watches the torso's children for changes once the character has a torso.
	void Tool::upTo_HasTorso()
	{
		Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
		PartInstance* torso = humanoid->getTorso();

		torsoChildAdded =
		    Instance::event_childAdded.connect(torso, boost::bind(&Tool::onEvent_AddedBackend, this, _1), 10);
		torsoChildRemoved =
		    Instance::event_childRemoved.connect(torso, boost::bind(&Tool::onEvent_RemovedBackend, this, _1), 10);
	}

	// Rebuilds the grip rotation from a new up vector.
	void Tool::setGripUp(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = grip;
		G3D::Vector3 col0 = c.rotation.getColumn(0);
		G3D::Vector3 oldZ = c.rotation.getColumn(2);

		G3D::Vector3 y = v.direction();
		G3D::Vector3 yc = y;
		G3D::Vector3 oldX = col0;

		G3D::Vector3 z = oldX.cross(yc);
		z.unitize();

		G3D::Vector3 yy = y;
		G3D::Vector3 zc = z;
		G3D::Vector3 x = yy.cross(zc);
		x.unitize();

		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);

		setGrip(c);
	}

	// Rebuilds the grip rotation from a new right vector.
	void Tool::setGripRight(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = grip;
		G3D::Vector3 col1 = c.rotation.getColumn(1);
		G3D::Vector3 oldZ = c.rotation.getColumn(2);

		G3D::Vector3 x = v.direction();
		G3D::Vector3 xc = x;
		G3D::Vector3 oldY = col1;

		G3D::Vector3 z = xc.cross(oldY);
		z.unitize();

		G3D::Vector3 xx = x;
		G3D::Vector3 zc = z;
		G3D::Vector3 y = zc.cross(xx);
		y.unitize();

		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);

		setGrip(c);
	}

	// Moves all of a character's tools back into the workspace.
	void Tool::dropAll(ModelInstance* character)
	{
		Workspace* workspace = Workspace::findWorkspace(character);
		if (workspace)
		{
			Tool* tool = character->findFirstChildOfType<Tool>();
			while (tool)
			{
				tool->setParent(workspace);
				tool = character->findFirstChildOfType<Tool>();
			}
		}
	}

	template <>
	struct NativeToolText<DecalTool>
	{
		static const char* get()
		{
			return sDecalTool;
		}
	};

	template <>
	const Name& Named<SurfaceTool, sDecalTool>::getName() const
	{
		return NativeToolName<DecalTool>::get();
	}

	// INFERRED: ToolMouseCommand's name is declared through Name::declare<sToolMouseCommand> (Thunk_005fd800
	// instantiates callDoDeclare for it)
	template <>
	const Name& Named<ScriptMouseCommand, sToolMouseCommand>::getName() const
	{
		return Name::declare<sToolMouseCommand>();
	}

	void LocalBackpack::cycleUp() {}

	void LocalBackpack::cycleDown() {}

	// inline empty stand-ins reproduce the inlined-to-nothing switch cases and the original 7/6-entry
	// jump tables without redefining Tool members from the separate Tool.cpp unit.
	namespace
	{
		inline void emptyUpToWorkspace() {}

		inline void emptyUpToActivated() {}

		inline void emptyDownFromWorkspace() {}
	}

	// walk backendToolState one step at a time toward the desired state.
	// switch-on-backendToolState with all 7 up / 6 down enum cases.
	void Tool::setDesiredState(ToolState desiredState, const ServiceProvider* serviceProvider)
	{
		do
		{
			int next;

			if ((int)desiredState > (int)backendToolState)
			{
				switch (backendToolState)
				{
					case HAS_TORSO:
						upTo_Equipped();
						break;
					case IN_CHARACTER:
						upTo_HasTorso();
						break;
					case IN_WORKSPACE:
						upTo_InCharacter();
						break;
					case HAS_HANDLE:
						emptyUpToWorkspace();
						break;
					case NOTHING:
						connectTouchEvent();
						break;
					case EQUIPPED:
						emptyUpToActivated();
						break;
					case ACTIVATED:
						emptyUpToActivated();
						break;
				}
				next = (int)backendToolState + 1;
			}
			else if ((int)desiredState < (int)backendToolState)
			{
				switch (backendToolState)
				{
					case EQUIPPED:
						downFrom_Equipped();
						break;
					case HAS_TORSO:
						downFrom_HasTorso();
						break;
					case IN_CHARACTER:
						downFrom_InCharacter();
						break;
					case IN_WORKSPACE:
						emptyDownFromWorkspace();
						break;
					case HAS_HANDLE:
						handleTouched.disconnect();
						break; // downFrom_HasHandle() inlined
					case NOTHING:
						emptyDownFromWorkspace();
						break;
				}
				next = (int)backendToolState - 1;
			}
			else
			{
				continue;
			}

			if (next != (int)backendToolState)
			{
				setBackendToolStateNoReplicate(next);
				raisePropertyChanged(prop_BackendToolState);
			}
		} while ((int)desiredState != (int)backendToolState);
	}

	char sToolMouseCommand[] = "ToolMouseCommand";

	ToolMouseCommand::ToolMouseCommand(Workspace* workspace, Tool* tool) : Base(workspace), tool(shared_from(tool)) {}

	ToolMouseCommand::~ToolMouseCommand() {}

	void ToolMouseCommand::onMouseHover(const UIEvent& uiEvent)
	{
		updateTargetPoint(uiEvent);
		ScriptMouseCommand::onMouseHover(uiEvent);
	}

	void ToolMouseCommand::onMouseIdle(const UIEvent& uiEvent)
	{
		updateTargetPoint(uiEvent);
		ScriptMouseCommand::onMouseIdle(uiEvent);
	}

	// Activates the tool toward the clicked point.
	MouseCommand* ToolMouseCommand::onMouseDown(const UIEvent& uiEvent)
	{
		updateTargetPoint(uiEvent);
		tool->activate();
		return ScriptMouseCommand::onMouseDown(uiEvent);
	}

	// Deactivates the tool on mouse release.
	MouseCommand* ToolMouseCommand::onMouseUp(const UIEvent& uiEvent)
	{
		updateTargetPoint(uiEvent);
		tool->deactivate();
		return ScriptMouseCommand::onMouseUp(uiEvent);
	}

	// Sets the humanoid's aim point from the mouse, or along the ray if nothing is hit.
	void ToolMouseCommand::updateTargetPoint(const UIEvent& uiEvent)
	{
		G3D::Vector3 hitWorld;

		Humanoid* humanoid = Humanoid::getLocalHumanoidFromContext(tool.get());
		if (!humanoid)
			return;

		if (!getPartByLocalCharacter(uiEvent, hitWorld))
		{
			G3D::Ray ray = getSearchRay(uiEvent);
			hitWorld = humanoid->getHead() ? humanoid->getHead()->getCoordinateFrame().translation : ray.origin;
			hitWorld += ray.direction;
		}

		humanoid->setTargetPoint(hitWorld);
	}
}

#include "v8datamodel/ScriptMouseCommand.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/PartInstance.h"
#include "util/Debug.h"

namespace RBX
{
	const char sLegacyHopperService[] = "Hopper";

	const char sStarterPackService[] = "StarterPack";

	const char sHopperBin[] = "HopperBin";

	const char sBackpackItem[] = "BackpackItem";

	extern Reflection::SignalDesc<HopperBin, void(boost::shared_ptr<Instance>)> desc_Selected;
	extern Reflection::PropDescriptor<BackpackItem, TextureId> desc_TextureId;

	// Draws the starter pack items with a caption explaining them.
	void StarterPackService::render2d(Adorn* adorn)
	{
		TopMenuBar::render2d(adorn);

		if (findFirstChildOfType<BackpackItem>())
		{
			Adorn* a = adorn;
			G3D::Rect2D viewPort = a->getViewport();
			int fontSize = GuiRoot::normalizedFontSize(12);
			G3D::Vector2 pos2d = viewPort.x0y1() + G3D::Vector2(4.0f, -4.0f);

			a->drawFont2D("StarterPack - these items will be given to each new player", pos2d, fontSize,
			    G3D::Color3::white(), G3D::Color4::zero(), Adorn::XALIGN_LEFT, Adorn::YALIGN_BOTTOM,
			    Adorn::PROPORTIONAL_SPACING);
		}
	}

	// Sets the item's icon texture and requests a redraw.
	void BackpackItem::setTextureId(const TextureId& value)
	{
		if (value != textureId)
		{
			textureId = value;

			Workspace* workspace = ServiceProvider::find<Workspace>(this);
			if (workspace)
				workspace->raiseDrawChanged();

			raisePropertyChanged(desc_TextureId);
		}
	}

	// Installs a script mouse command and fires Selected with its mouse.
	void HopperBin::onSelectScript()
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (workspace)
		{
			ScriptMouseCommand* command = new ScriptMouseCommand(workspace);
			workspace->setMouseCommand(command);
			desc_Selected.fire(this, command->getMouse());
		}
	}

	// Runs the built-in tool verb that matches the bin type.
	void HopperBin::onSelectCommand()
	{
		DataModel* root = static_cast<DataModel*>(getRootAncestor());

		std::string command = Reflection::EnumDesc<BinType>::singleton().convertToString(binType) + "Tool";

		Verb* verb = root->getVerb(command);

		if (verb->isEnabled())
		{
			Workspace* workspace = ServiceProvider::find<Workspace>(this);
			if (workspace)
				verb->doIt(&workspace->getDataState());
		}
	}

	// Sets the texture from a legacy texture name under Textures.
	void HopperBin::setLegacyTextureName(const std::string& value)
	{
		// The TextureId is a named local so the temporaries die before the call.
		TextureId textureId = ContentId::fromAssets("Textures\\" + value + ".png");
		setTextureId(textureId);
	}

	// INFERRED: the text is turned into a string before the enum's Name lookup.
	template<class Enum>
	static inline bool convertEnumText(const Reflection::EnumDesc<Enum>& desc, const char* text, Enum& value)
	{
		return desc.convertToValue(Name::lookup(text), value);
	}

	// Sets the bin type from legacy command text, defaulting to Script.
	void HopperBin::setLegacyCommand(const std::string& text)
	{
		BinType newBinType;

		if (!convertEnumText(Reflection::EnumDesc<BinType>::singleton(), text.c_str(), newBinType))
		{
			newBinType = SCRIPT_BIN;
		}

		setBinType(newBinType);
	}

	Reflection::PropDescriptor<BackpackItem, TextureId> desc_TextureId("TextureId", "Data", &BackpackItem::getTextureId,
	    &BackpackItem::setTextureId, Reflection::PropertyDescriptor::STANDARD);
	Reflection::EnumPropDescriptor<HopperBin, HopperBin::BinType> desc_BinType(
	    "BinType", "Data", &HopperBin::getBinType, &HopperBin::setBinType, Reflection::PropertyDescriptor::STANDARD);
	Reflection::SignalDesc<HopperBin, void(boost::shared_ptr<Instance>)> desc_Selected("Selected", "mouse");
	static Reflection::SignalDesc<HopperBin, void(void)> desc_Deselected("Deselected");
	static Reflection::PropDescriptor<HopperBin, std::string> desc_legacyCommand(
	    "Command", "Data", NULL, &HopperBin::setLegacyCommand, Reflection::PropertyDescriptor::LEGACY);
	static Reflection::PropDescriptor<HopperBin, std::string> desc_legacyTextureName(
	    "TextureName", "Data", NULL, &HopperBin::setLegacyTextureName, Reflection::PropertyDescriptor::LEGACY);

	// Registers the HopperBin type names.
	Reflection::EnumDesc<HopperBin::BinType>::EnumDesc() : EnumDescriptor("BinType", typeid(HopperBin::BinType))
	{
		addPair(HopperBin::SCRIPT_BIN, "Script");
		addPair(HopperBin::GAME_TOOL, "GameTool");
		addPair(HopperBin::GRAB_TOOL, "Grab");
		addPair(HopperBin::CLONE_TOOL, "Clone");
		addPair(HopperBin::HAMMER_TOOL, "Hammer");
		addPair(HopperBin::SLINGSHOT_TOOL, "Slingshot");
		addPair(HopperBin::ROCKET_TOOL, "Rocket");
		addPair(HopperBin::LASER_TOOL, "Laser");
	}

	const TextureId BackpackItem::getTextureId() const
	{
		return textureId;
	}

	G3D::Vector2 BackpackItem::getSize() const
	{
		float width = GuiRoot::toPixelSize(G3D::Vector2(10.0f, 10.0f)).x;
		return G3D::Vector2(width, width);
	}

	bool Hopper::askAddChild(const Instance* instance) const
	{
		return dynamic_cast<const BackpackItem*>(instance) != NULL;
	}

	bool Hopper::askSetParent(const Instance* instance) const
	{
		return true;
	}

	// Draws the backpack slot with its number, icon and label.
	void BackpackItem::render2d(Adorn* adorn)
	{
		bool overlay = false;
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (workspace && workspace->imageServerViewHack)
			overlay = true;
		Rect rect = overlay ? Rect(GuiRoot::getCanvasSize()) : getMyRect();
		int fontSize = GuiRoot::normalizedFontSize(12);

		float side = rect.size().x * 0.2f;
		Rect numberRect =
		    Rect::fromLowSize(G3D::Vector2(rect.low.x + 2, rect.high.y - 2 - side), G3D::Vector2(side, side));
		if (!overlay)
			adorn->rect2d(rect.toRect2D(), translucentBackdrop());
		if (isEnabled())
		{
			adorn->rect2d(numberRect.toRect2D(), G3D::Color3::gray());
			{
				G3D::Color4 fontColor(G3D::Color3::white());
				int number = (getParent() ? getParent()->findChildIndex(this) : -1) + 1;
				adorn->drawFont2D(StringConverter<int>::convertToString(number), numberRect.center(), fontSize,
				    fontColor, G3D::Color4::zero(), Adorn::XALIGN_CENTER, Adorn::YALIGN_CENTER,
				    Adorn::PROPORTIONAL_SPACING);
			}
		}

		if (drawSelected())
			adorn->outlineRect2d(rect.toRect2D(), 3, G3D::Color3::green());
		if (guiImageDraw.setImage(adorn, textureId))
			guiImageDraw.render2d(adorn, isEnabled() || overlay, rect.inset(fontSize), widgetState);
		else
			Widget::render2d(adorn);
	}

	bool BackpackItem::askSetParent(const Instance* instance) const
	{
		return true;
	}

	bool BackpackItem::askAddChild(const Instance* instance) const
	{
		return true;
	}

	Hopper::Hopper()
	{
		yLocation = Rect::BOTTOM;
	}

	bool BackpackItem::isEnabled()
	{
		return getParent() && dynamic_cast<Backpack*>(getParent()) != NULL;
	}

	LegacyHopperService::~LegacyHopperService() {}

	// Moves legacy hopper contents into the starter pack, then removes itself.
	void LegacyHopperService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (newProvider)
		{
			StarterPackService* starterPack = ServiceProvider::find<StarterPackService>(newProvider);
			while (numChildren() > 0)
				getChild(0)->setParent(starterPack);
			setParent(NULL);
		}
	}

	StarterPackService::StarterPackService()
	{
		setName(sStarterPackService);
	}

	LegacyHopperService::LegacyHopperService()
	{
		setName(sLegacyHopperService);
	}

	// Selects the bin, running its script or tool; clicking again deselects.
	void HopperBin::onLocalClicked()
	{
		if (!active)
		{
			active = true;
			if (binType == SCRIPT_BIN)
				onSelectScript();
			else
				onSelectCommand();
		}
		else
		{
			onLocalOtherClicked();
		}
	}

	// Deselects the bin when another one is clicked.
	void HopperBin::onLocalOtherClicked()
	{
		if (active)
		{
			if (binType == SCRIPT_BIN)
				desc_Deselected.fire(this);
			active = false;
			if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
				workspace->setDefaultMouseCommand();
		}
	}

	HopperBin::HopperBin() : binType(SCRIPT_BIN), active(false)
	{
		setName("HopperBin");
	}
}

// ___RTDynamicCast

struct Container;

struct Proxy
{
	Container* container;
};

struct Container
{
	Proxy* proxy;
	unsigned char padding[8];
	unsigned char* first;
	unsigned char* last;
};

// INFERRED: class type unknown; target is a destructor-like body that resets vtables then tail-jumps to a shared
// cleanup.

namespace RBX
{
	const char sBackpack[] = "Backpack";

	// Changes the tool type and, for built-in tools, sets the matching icon texture name.
	void HopperBin::setBinType(const BinType value)
	{
		if (value != binType)
		{
			binType = value;
			raisePropertyChanged(desc_BinType);
			if (binType != SCRIPT_BIN)
			{
				std::string name = Reflection::EnumDesc<BinType>::singleton().convertToString(binType);
				setLegacyTextureName(name);
			}
		}
	}

	Backpack::Backpack()
	{
		setName("Backpack");
	}

	// Decides if this backpack should run a script, based on script type and local or server side.
	IScriptOwner* Backpack::scriptShouldRun(Script* script)
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (workspace)
		{
			bool isLocalBackpack = getParent() == Network::Players::findLocalPlayer(this);
			bool backend = Network::Players::backendProcessing(this, true);
			bool isLocalScript = dynamic_cast<LocalScript*>(script) != NULL;
			bool inHopperBin = dynamic_cast<HopperBin*>(script->getParent()) != NULL;

			if (!isLocalScript)
			{
				if (!(inHopperBin && isLocalBackpack) && !backend)
					return NULL;
			}
			else if (!isLocalBackpack)
				return NULL;
			return workspace;
		}
		return NULL;
	}

	// Throws if called on a client that is not also the server.
	static void checkRunPermissions(Instance* instance)
	{
		if (Network::Players::clientIsPresent(instance, true) && !Network::Players::serverIsPresent(instance, true))
		{
			std::string message("Insufficinet permissions");
			throw std::runtime_error(message);
		}
	}

	LocalBackpack::LocalBackpack() : lastRemovedIndex(-1)
	{
		yLocation = Rect::BOTTOM;
	}

	const char sLocalBackpackItem[] = "LocalBackpackItem";
	const char sLocalBackpack[] = "LocalBackpack";

	LocalBackpackItem::LocalBackpackItem() {}

	G3D::Vector2 LocalBackpackItem::getSize() const
	{
		float width = GuiRoot::toPixelSize(G3D::Vector2(10.0f, 10.0f)).x;
		return G3D::Vector2(width, width);
	}

	// Draws a local backpack slot with its number and tool image.
	void LocalBackpackItem::render2d(Adorn* adorn)
	{
		int fontSize = GuiRoot::normalizedFontSize(12);
		Rect rect = getMyRect();
		float side = rect.size().x * 0.2f;
		Rect numberRect =
		    Rect::fromLowSize(G3D::Vector2(rect.low.x + 2.0f, rect.high.y - 2.0f - side), G3D::Vector2(side, side));
		adorn->rect2d(rect.toRect2D(), translucentBackdrop());
		adorn->rect2d(numberRect.toRect2D(), G3D::Color3::gray());
		{
			G3D::Color4 fontColor(G3D::Color3::white());
			int number = getParent()->findChildIndex(this) + 1;
			adorn->drawFont2D(StringConverter<int>::convertToString(number), numberRect.center(), fontSize, fontColor,
			    G3D::Color4::clear(), Adorn::XALIGN_CENTER, Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
		}
		if (myItem.get())
		{
			if (myItem->drawSelected())
				adorn->outlineRect2d(rect.toRect2D(), 3.0f, G3D::Color3::green());
			if (guiImageDraw.setImage(adorn, myItem->getTextureId()))
			{
				Rect imageRect(rect);
				imageRect.low.x = rect.low.x + fontSize;
				imageRect.low.y = rect.low.y + fontSize;
				imageRect.high.x = rect.high.x - fontSize;
				imageRect.high.y = rect.high.y - fontSize;
				guiImageDraw.render2d(adorn, myItem->drawEnabled(), imageRect, widgetState);
			}
			else
			{
				setName(myItem->getName());
				Widget::render2d(adorn);
			}
		}
		else
		{
			Widget::render2d(adorn);
		}
	}

	void LocalBackpackItem::onClick(const GuiEvent& event)
	{
		static_cast<LocalBackpack*>(getParent())->onClick(this);
	}

	void LocalBackpackItem::setItem(BackpackItem* item)
	{
		myItem = shared_from(item);
	}

	LocalBackpack::~LocalBackpack()
	{
		clearAll();
	}

	void LocalBackpack::onClick(LocalBackpackItem* clickedItem)
	{
		pendingClick = shared_from(clickedItem->getItem());
	}

	// Clicks the backpack item for a number key.
	bool LocalBackpack::onKey(int key)
	{
		if (key <= numChildren())
		{
			onClick(static_cast<LocalBackpackItem*>(getChild(key - 1)));
			return true;
		}
		return false;
	}

	// Processes a pending click by updating the matching backpack items.
	void LocalBackpack::onHeartbeat()
	{
		if (pendingClick.get())
		{
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = children.read();
			if (c)
			{
				for (std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin(); iter != c->end();
				    ++iter)
				{
					LocalBackpackItem* item = static_cast<LocalBackpackItem*>(iter->get());
					if (item->getItem() != pendingClick.get())
						item->getItem()->onLocalOtherClicked();
				}
			}
			pendingClick->onLocalClicked();
			pendingClick.reset();
		}
	}

	// Stops watching the local character.
	void LocalBackpack::clearLocalCharacter()
	{
		if (localCharacter)
		{
			Notifier<Instance, DescendantAdded>::disconnect(localCharacter, this);
			Notifier<Instance, DescendantRemoving>::disconnect(localCharacter, this);
			localCharacter.reset();
		}
	}

	// Clears the slots and stops watching the local player.
	void LocalBackpack::clearLocalPlayer()
	{
		removeAllChildren();
		if (localPlayer)
		{
			Notifier<Instance, ChildAdded>::disconnect(localPlayer, this);
			Notifier<Instance, ChildRemoved>::disconnect(localPlayer, this);
			Notifier<Network::Player, Network::CharacterAdded>::disconnect(localPlayer, this);
			Notifier<Network::Player, Network::CharacterRemoving>::disconnect(localPlayer, this);
			localPlayer.reset();
		}
	}

	// Clears the slots and stops watching the backpack.
	void LocalBackpack::clearLocalBackpack()
	{
		removeAllChildren();
		if (localBackpack)
		{
			Notifier<Instance, ChildAdded>::disconnect(localBackpack, this);
			Notifier<Instance, ChildRemoved>::disconnect(localBackpack, this);
			localBackpack.reset();
		}
		lastRemovedIndex = -1;
	}

	// Drops every listener on character, player, backpack and player list.
	void LocalBackpack::clearAll()
	{
		clearLocalCharacter();
		clearLocalPlayer();
		clearLocalBackpack();
		if (players)
		{
			players->Notifier<Instance, ChildAdded>::removeListener(this);
			Notifier<Instance, ChildRemoved>::disconnect(players, this);
			players.reset();
		}
	}

	// Watches the new character for tools added or removed.
	void LocalBackpack::onLocalCharacterAdded(Instance* added)
	{
		localCharacter = shared_from(added);
		Notifier<Instance, DescendantAdded>::connect(localCharacter, this);
		Notifier<Instance, DescendantRemoving>::connect(localCharacter, this);
	}

	// Watches the local player for children and character changes.
	void LocalBackpack::onLocalPlayerAdded(Network::Player* added)
	{
		localPlayer = shared_from(added);
		Notifier<Instance, ChildAdded>::connect(localPlayer, this);
		Notifier<Instance, ChildRemoved>::connect(localPlayer, this);
		Notifier<Network::Player, Network::CharacterAdded>::connect(localPlayer, this);
		Notifier<Network::Player, Network::CharacterRemoving>::connect(localPlayer, this);
	}

	// Watches the backpack for items.
	void LocalBackpack::onLocalBackpackAdded(Backpack* added)
	{
		localBackpack = shared_from(added);
		Notifier<Instance, ChildAdded>::connect(localBackpack, this);
		Notifier<Instance, ChildRemoved>::connect(localBackpack, this);
	}

	// Rebuilds listeners when the object moves between service providers.
	void LocalBackpack::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider)
			clearAll();
		if (newProvider)
		{
			players = shared_from(ServiceProvider::create<Network::Players>(this));
			Notifier<Instance, ChildAdded>::connect(players, this);
			Notifier<Instance, ChildRemoved>::connect(players, this);
		}
	}

	// Removes the slot that shows an item and forgets a pending click on it.
	void LocalBackpack::removeBackpackItem(BackpackItem* item)
	{
		for (size_t i = 0; i < numChildren(); ++i)
			{
				LocalBackpackItem* localItem = static_cast<LocalBackpackItem*>(getChild(i));
				if (localItem->getItem() == item)
				{
					lastRemovedIndex = i;
					localItem->setParent(NULL);
					if (item == pendingClick.get())
						pendingClick.reset();
					return;
				}
			}
		RBXASSERT(false); // every item has a slot
	}

	// Adds a slot for an item, reusing the position of the last removed one.
	void LocalBackpack::insertBackpackItem(BackpackItem* item)
	{
		boost::shared_ptr<LocalBackpackItem> localItem = Creatable<Instance>::create<LocalBackpackItem>();
		localItem->setParent(this);
		int last = (int)numChildren() - 1;
		int insertAt = lastRemovedIndex >= 0 ? std::min(lastRemovedIndex, last) : last;
		for (int i = last; i > insertAt; --i)
		{
			LocalBackpackItem* previous = static_cast<LocalBackpackItem*>(getChild(i - 1));
			LocalBackpackItem* current = static_cast<LocalBackpackItem*>(getChild(i));
			current->setItem(previous->getItem());
		}
		static_cast<LocalBackpackItem*>(getChild(insertAt))->setItem(item);
		lastRemovedIndex = -1;
	}

	// Hooks up the local player, backpack or item when a child is added.
	void LocalBackpack::onEvent(const Instance* source, ChildAdded event)
	{
		if (Network::Player* player = dynamic_cast<Network::Player*>(event.child.get()))
		{
			if (player == Network::Players::findLocalPlayer(this))
				onLocalPlayerAdded(player);
		}
		else if (Backpack* backpack = dynamic_cast<Backpack*>(event.child.get()))
		{
			onLocalBackpackAdded(backpack);
		}
		else if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.child.get()))
		{
			insertBackpackItem(item);
		}
	}

	// Unhooks the player or backpack, or removes the item's slot.
	void LocalBackpack::onEvent(const Instance* source, ChildRemoved event)
	{
		if (Network::Player* player = dynamic_cast<Network::Player*>(event.child.get()))
		{
			if (player == localPlayer.get())
				clearLocalPlayer();
		}
		else if (dynamic_cast<Backpack*>(event.child.get()))
		{
			clearLocalBackpack();
		}
		else if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.child.get()))
		{
			removeBackpackItem(item);
		}
	}

	void LocalBackpack::onEvent(const Instance* source, DescendantAdded event)
	{
		if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.instance.get()))
			insertBackpackItem(item);
	}

	void LocalBackpack::onEvent(const Instance* source, DescendantRemoving event)
	{
		if (BackpackItem* item = dynamic_cast<BackpackItem*>(event.instance.get()))
			removeBackpackItem(item);
	}

	void LocalBackpack::onEvent(const Network::Player* source, Network::CharacterAdded event)
	{
		onLocalCharacterAdded(event.character.get());
	}

	void LocalBackpack::onEvent(const Network::Player* source, Network::CharacterRemoving event)
	{
		if (localCharacter)
			clearLocalCharacter();
	}
}
