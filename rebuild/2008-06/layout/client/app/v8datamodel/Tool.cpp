// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Tool.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Mouse.h"
#include "humanoid/Humanoid2008.h"
#include "Network/Players.h"
#include "v8datamodel/Backpack.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/ToolMouseCommand.h"
#include "StandardVerbs.h"
#include "tool/DecalTool.h"
#include "reflection/reflection.inl"
#include "v8datamodel/DataModel.h"
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "v8datamodel/Value.h"
#include <math.h>
#include "RenderLib/Profiler.h"
#include <GLG3D/GLCaps.h>
#include <GLG3D/DXCaps.h>
#include <G3D/RegistryUtil.h>
#include <boost/lexical_cast.hpp>
#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "LuaBridge2008/LuaArguments2008.h"
#include "util/Sound.h"
#include "gui/Gui.h"

namespace RBX
{
	extern Reflection::PropDescriptor<Tool, G3D::CoordinateFrame> prop_Grip;               // 0097b7a8
	extern Reflection::SignalDesc<Tool, void(boost::shared_ptr<Instance>)> event_Equipped; // 0097b758
	extern Reflection::SignalDesc<Tool, void(void)> event_Unequipped;                      // 0097b708
	extern Reflection::SignalDesc<Tool, void(void)> event_Activated;                       // 0097b818
	extern Reflection::SignalDesc<Tool, void(void)> event_Deactivated;                     // 0097b6d4

	// getTorso 005d8b10, findRightArm 005d7a90, findRightShoulder 005d9010; returns 2/3/4/5 (IN_WORKSPACE .. EQUIPPED).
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

	// 005fdaf0 (ISelectable3d this): children loop, __RTDynamicCast to IRenderable, render3dSelect (slot 0x10)
	void Tool::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			if (IRenderable* renderable = dynamic_cast<IRenderable*>(getChild(i)))
				renderable->render3dSelect(adorn, selectState);
		}
	}

	// 005fe140: findLocalPlayer 0049ac80, getPlayerBackpack 0048c470, moveAllToolsToBackpack 005fdfe0,
	// setParent 0055a8f0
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

	// 005fe1d0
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

	// onLocalClicked 005fe198): getCharacter (+0x170), findFirstChildOfType<Tool> 005fdf00, getPlayerBackpack
	// 0048c470, setParent 0055a8f0.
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

	// 005b1830): handleTouched +0x204 disconnect 00595230, PartInstance::findParts 0059c640,
	// DragUtilities::unJoinFromOutsiders 0060ec60, modelIsCharacter 005d9a20, getRightArm 005d8f10, getHandle 005b08a0,
	// setCanCollide(false) 0059dd80 (2008 addition), "RightGrip" 0083d5c4, getRightArmGrip 005d7a30, buildWeld 00628fd0.
	void Tool::upTo_Equipped()
	{
		handleTouched.disconnect();

		std::vector<boost::weak_ptr<PartInstance> > parts;
		PartInstance::findParts(this, parts);
		DragUtilities::unJoinFromOutsiders(parts);

		Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
		PartInstance* arm = humanoid->getRightArm();
		// getHandle 005fd760 is inlined here in the original unit (Tool.cpp defines it out of line in this build):
		// the call goes straight to getHandleConst (folded onto 005b08a0).
		PartInstance* handle = const_cast<PartInstance*>(getHandleConst());
		if (handle)
			handle->setCanCollide(false);

		buildWeld(arm, handle, humanoid->getRightArmGrip(), grip, "RightGrip");
	}

	// 005ff750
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

	// 005ffa10: findServiceProvider 004898d0 (old / new parent), backendProcessing 00495eb0, setDesiredState 005ff900,
	// Instance::onAncestorChanged 0055acc0, rebuildBackendState 005fdb70, findLocalCharacter 0049aca0. The frontend
	// branch for the old provider is setBackendToolStateNoReplicate(NOTHING) inlined.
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

	// 005ffb70: CoordinateFrame != 004765e0, find<Workspace> 00491e50, raiseDrawChanged (Notifier raise 00576940 at
	// Workspace +0x344), raisePropertyChanged 0040db00 (prop_Grip 0097b7a8), IEquipable::weld (Tool +0x1a4) setC1 005e44c0
	// (a JointInstance member in 2008: see v8datamodel/JointInstance.h).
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

	// INFERRED: prop_Grip and the four event_* descriptors have external linkage (ToolEvents.cpp, same original unit, references them by name).
	// Dynamic initializers 007f7640, 007f76a0, 007f7700, 007f7760, 007f77c0, 007f7820, 007f7880, 007f78e0, 007f7910,
	// 007f7930, 007f7960, 007f7990 (in this order). Grip / BackendToolState / ActivationState push STREAMING (4),
	// GripPos / GripForward / GripUp / GripRight push UI (1).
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

	// 005fd3e0: name_name 00975338, findAttribute 0057c2b0, getValue 0057c360, "BackendToolState" 008416e8,
	// "ActivationState" 008416d8, Instance::readProperty 00559170. Reads the public Name::name member directly, as the
	// "guess" in util/Name.h): string pointer in eax and binder in edx where the original has edx / ecx.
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

	void Tool::downFrom_InCharacter()
	{
		characterChildAdded.disconnect();
		characterChildRemoved.disconnect();
	}

	void Tool::downFrom_HasTorso()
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

	void Tool::setBackendToolState(int value)
	{
		if (value != backendToolState)
		{
			setBackendToolStateNoReplicate(value);
			raisePropertyChanged(prop_BackendToolState);
		}
	}

	// computeDesiredState() has no out-of-line copy in the 2008 image: it is inlined into rebuildBackendState 005fdb70
	// (getHandleConst 005b08a0, Workspace::contextInWorkspace 005a33d0, computeDesiredState(Instance*) 005fd460).
	Tool::ToolState Tool::computeDesiredState()
	{
		if (!getHandleConst())
			return NOTHING;

		if (!Workspace::contextInWorkspace(this))
			return HAS_HANDLE;

		return computeDesiredState(getParent());
	}

	// 005fdb70: ServiceProvider::findServiceProvider 004898d0, setDesiredState 005ff900.
	void Tool::rebuildBackendState()
	{
		ToolState desiredState = computeDesiredState();
		setDesiredState(desiredState, ServiceProvider::findServiceProvider(this));
	}

	// 005fdc40: weld +0x1a4 (IEquipable), setDesiredState(HAS_TORSO = 4) 005ff900, rebuildBackendState 005fdb70.
	void Tool::onEvent_RemovedBackend(boost::shared_ptr<Instance> child)
	{
		if (ServiceProvider::findServiceProvider(this) && child.get() != this)
		{
			if (child.get() == weld.get())
				setDesiredState(HAS_TORSO, ServiceProvider::findServiceProvider(this));

			rebuildBackendState();
		}
	}

	// 005fec80: getHandleConst 005b08a0, the Tool slot assign 005febb0 (bind of onEvent_HandleTouched 005fe030),
	// PartInstance::event_Touched 00976164 connect 004a3340 with priority 10, handleTouched +0x204 assignment 00595540,
	// else disconnect 00595230.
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

	// 005ff050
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

	// 005ff1a0: Network::Players::findLocalCharacter 0049aca0, ServiceProvider::find<Workspace> 00491e50 into workspace
	// +0x1ac, new ToolMouseCommand (0x2c bytes, constructor 005fe280) into toolMouseCommand +0x200,
	// Workspace::setMouseCommand 005a1fc0.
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

	// 005ffc50 (prop_GripForward setter, initializer 007f7700): CoordinateFrame copy 00513220, getColumn 00513240,
	// Vector3::unitize(tolerance) 00518470, setColumn 00513260, setGrip 005ffb70. Same statement shape as setGripUp /
	// setGripRight (OgreAuto_RBX_Tool.cpp).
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

	// 00600420: drawSelected inlines as backendToolState >= EQUIPPED (+0x1c4 >= 5).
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

	// 005ff680: toolMouseCommand +0x200 -> the inherited non-virtual ScriptMouseCommand::getMouse 005cf8d0 (direct call
	// 005ff6c7); otherwise Creatable<Instance>::create<Mouse> 005ff600.
	boost::shared_ptr<Mouse> Tool::getMouse()
	{
		boost::shared_ptr<Mouse> mouse;

		if (toolMouseCommand)
			mouse = toolMouseCommand->getMouse();
		else
			mouse = Creatable<Instance>::create<Mouse>();

		return mouse;
	}

	void Tool::activate()
	{
		setFrontendActivationState(frontendActivationState + (frontendActivationState % 2) + 1);
	}

	void Tool::deactivate()
	{
		setFrontendActivationState(frontendActivationState + ((frontendActivationState + 1) % 2) + 1);
	}
}

// 005fdbc0

namespace RBX
{
	void Tool::onEvent_AddedBackend(boost::shared_ptr<Instance> instance)
	{
		if (instance.get() != this)
			rebuildBackendState();
	}

}

// 005fed60

namespace RBX
{
	void Tool::upTo_InCharacter()
	{
		characterChildAdded =
		    Instance::event_childAdded.connect(getParent(), boost::bind(&Tool::onEvent_AddedBackend, this, _1), 10);
		characterChildRemoved =
		    Instance::event_childRemoved.connect(getParent(), boost::bind(&Tool::onEvent_RemovedBackend, this, _1), 10);
	}

}

// 005feed0

namespace RBX
{
	void Tool::upTo_HasTorso()
	{
		Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
		PartInstance* torso = humanoid->getTorso();

		torsoChildAdded =
		    Instance::event_childAdded.connect(torso, boost::bind(&Tool::onEvent_AddedBackend, this, _1), 10);
		torsoChildRemoved =
		    Instance::event_childRemoved.connect(torso, boost::bind(&Tool::onEvent_RemovedBackend, this, _1), 10);
	}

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
}

// INFERRED: layout and class names guessed from the disassembly.
// The object at +0x108 is a container: +0 iterator-proxy pointer, +0xc first, +0x10 last.
// Elements are 8 bytes (pointer + refcount, shared_ptr style).
// The _invalid_parameter_noinfo calls come from checked-iterator checks (_SECURE_SCL).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

struct SrcBase
{
	virtual ~SrcBase() {}
};

struct DstType : SrcBase
{
};

struct Elem8
{
	SrcBase* ptr;
	int rc;
};

struct Range8
{
	Range8* cont; // +0: iterator-base container pointer
	int pad[2];
	Elem8* first; // +0xc
	Elem8* last;  // +0x10
};

struct Owner
{
	char pad[0x108];
	Range8* range;
};

extern "C" DstType* __fastcall fn_005fdf00(Owner* self, int unusedEdx)
{
	if (!self->range)
		return 0;

	Range8* r = self->range;
	Elem8* endPtr = r->last;
	if (r->first > endPtr)
		_invalid_parameter_noinfo();
	Range8* endCont = r->cont;

	r = self->range;
	Elem8* cur = r->first;
	if (cur > r->last)
		_invalid_parameter_noinfo();
	Range8* curCont = r->cont;

	for (;;)
	{
		if (!curCont || curCont != endCont)
			_invalid_parameter_noinfo();
		if (cur == endPtr)
			return 0;
		if (!curCont)
			_invalid_parameter_noinfo();
		if (!(cur < curCont->last))
			_invalid_parameter_noinfo();
		DstType* d = dynamic_cast<DstType*>(cur->ptr);
		if (d)
			return d;
		if (!curCont)
			_invalid_parameter_noinfo();
		if (!(cur < curCont->last))
			_invalid_parameter_noinfo();
		++cur;
	}
}

template void RBX::Name::callDoDeclare<RBX::sTool>();

#undef _RELEASEASSERT

namespace RBX
{
	char sDecalTool[] = "DecalTool"; // INFERRED: literal from the RTTI name .?AVDecalTool@RBX@@

	template<>
	struct NativeToolText<DecalTool>
	{
		static const char* get() { return sDecalTool; }
	};

	// 005a1810
	template<>
	const Name& Named<SurfaceTool, sDecalTool>::getName() const
	{
		return NativeToolName<DecalTool>::get();
	}

	// INFERRED: ToolMouseCommand's name is declared through Name::declare<sToolMouseCommand> (Thunk_005fd800 instantiates callDoDeclare for it)
	template<>
	const Name& Named<ScriptMouseCommand, sToolMouseCommand>::getName() const
	{
		return Name::declare<sToolMouseCommand>();
	}
}

namespace RBX
{
template<class Tool, class Base> void TToolVerb<Tool, Base>::doIt(IDataState*)
{
    if (isChecked()) this->dataModel->getWorkspace()->setNullMouseCommand();
    else this->dataModel->getWorkspace()->setMouseCommand(newMouseCommand());
}

#define TOOL_VERBS(M) \
    M(ArrowTool) M(ResizeTool) M(AxisMoveTool) M(FlatTool) M(GlueTool) M(WeldTool) \
    M(StudsTool) M(InletTool) M(HingeTool) M(RightMotorTool) M(LeftMotorTool) \
    M(OscillateMotorTool) M(ModelSetFrontTool) M(ModelSetPrimaryPartTool) M(AnchorTool) \
    M(LockTool) M(FillTool) M(DropperTool) M(NullTool) M(GameTool) M(GrabTool) \
    M(CloneTool) M(HammerTool) M(SlingshotTool) M(RocketTool) M(LaserTool)

#define INSTANTIATE(T) \
    template void TToolVerb<T, RunStateVerb>::doIt(IDataState*);
TOOL_VERBS(INSTANTIATE)
#undef INSTANTIATE
#undef TOOL_VERBS
}

#undef _RELEASEASSERT

namespace RBX
{
	template<class Tool, class Base>
	bool TToolVerb<Tool, Base>::isChecked() const
	{
		MouseCommand* command = dataModel->getWorkspace()->getCurrentMouseCommand();
		if (command)
			return typeid(Tool) == typeid(*command);
		return false;
	}

	template bool TToolVerb<ResizeTool, RunStateVerb>::isChecked() const;
}

#undef _RELEASEASSERT

namespace RBX
{
	template bool TToolVerb<AxisMoveTool, RunStateVerb>::isChecked() const;
}

#undef _RELEASEASSERT

namespace RBX
{
	template bool TToolVerb<AnchorTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<LockTool, RunStateVerb>::isChecked() const;
}

#undef _RELEASEASSERT

namespace RBX
{
	template bool TToolVerb<RocketTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<SlingshotTool, RunStateVerb>::isChecked() const;
}

#undef _RELEASEASSERT

namespace RBX
{
	template bool TToolVerb<ArrowTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<NullTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<FillTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<DropperTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<ModelSetPrimaryPartTool, RunStateVerb>::isChecked() const;
}

#undef _RELEASEASSERT

namespace RBX
{
#define RBX_TOOL_CHECKED(T) template bool TToolVerb<T, RunStateVerb>::isChecked() const;
	RBX_TOOL_CHECKED(GlueTool)
	RBX_TOOL_CHECKED(WeldTool)
	RBX_TOOL_CHECKED(StudsTool)
	RBX_TOOL_CHECKED(InletTool)
	RBX_TOOL_CHECKED(HingeTool)
	RBX_TOOL_CHECKED(RightMotorTool)
	RBX_TOOL_CHECKED(LeftMotorTool)
	RBX_TOOL_CHECKED(OscillateMotorTool)
	RBX_TOOL_CHECKED(ModelSetFrontTool)
#undef RBX_TOOL_CHECKED
}

#undef _RELEASEASSERT

namespace RBX
{
	template bool TToolVerb<CloneTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<FlatTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<GameTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<GrabTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<HammerTool, RunStateVerb>::isChecked() const;
	template bool TToolVerb<LaserTool, RunStateVerb>::isChecked() const;
}

struct CountBase
{
	virtual void dispose() = 0;
	virtual void destroy() = 0;
	long use_count_;
	long weak_count_;

	void weak_release()
	{
		if (_InterlockedDecrement(&weak_count_) == 0)
			destroy();
	}

	void release()
	{
		if (_InterlockedDecrement(&use_count_) == 0)
		{
			dispose();
			weak_release();
		}
	}
};

struct SharedCount
{
	CountBase* pi;

	SharedCount() : pi(0) {}

	~SharedCount()
	{
		if (pi)
			pi->release();
	}
};

struct SharedPartPtr
{
	void* px;
	SharedCount pn;
};

struct PartInstance;

struct PartHolder
{
	char pad0[0x1a0];
	void* part;
	SharedCount partCount;
};

struct PartArg
{
	char pad0[0x148];
	PartInstance* part;
};

extern "C" SharedPartPtr* fn_00618a40(SharedPartPtr* ret, PartInstance* p) throw(...);

namespace RBX
{
	extern void fn_00642fc0();
}

namespace RBX
{
	void Tool::sub_005fd3d0()
	{
		fn_00642fc0();
	}
}

namespace RBX
{
	void LocalBackpack::cycleUp() {}
}

namespace RBX
{
	void LocalBackpack::cycleDown() {}
}

// ---- merged from DoubleValueDefaultValue.cpp ----
namespace RBX
{
	extern char sDoubleValue[];
	template<>
	const double Value<double, sDoubleValue>::defaultValue = 0.0;
}

// ---- merged from StatsViewGetters.cpp ----
// INFERRED: view class bodies/offsets from asm only (005a0090..005a0120, 005faa20..005fadd0, 00574fa0..00574fd0, 005e9160..005e9180, 005a0490).
namespace RBX
{
	class StatsWorkspaceView
	{
	public:
		double joinTime() const;
		double xmlTime() const;
		double syncHttpTime() const;
		double fileTimeTotal() const;
	};

	class StatsRunView
	{
	public:
		double physicsCPU() const;
		double renderCPU() const;
		double uiCPU() const;
	};

	class StatsKernelView
	{
	public:
		int solverIterations() const;
		int numPoints() const;
		int numConnectors() const;
		int numBodies() const;
		int matrixSize() const;
	};

	class StatsWorldView
	{
	public:
		int getMetric(int) const;
		int maxBucketSize() const;
		int numHashNodes() const;
		int numLinkCalls() const;
		int numContacts() const;
		int numPrimitives() const;
		float environmentSpeed() const;
	};

	struct StatsMetricSrc
	{
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual int metric(int);
	};

#define F(T, off) (*(T*)((char*)this + off))

	double StatsWorkspaceView::joinTime() const
	{
		return F(double, 0x420);
	}

	double StatsWorkspaceView::xmlTime() const
	{
		return F(double, 0x418);
	}

	double StatsWorkspaceView::syncHttpTime() const
	{
		return F(double, 0x410);
	}

	double StatsWorkspaceView::fileTimeTotal() const
	{
		return F(double, 0x420) + F(double, 0x418) + F(double, 0x410);
	}

	double StatsRunView::physicsCPU() const
	{
		return 1.0f / F(float, 0x1c0) * F(double, 0x1c8) * 100.0;
	}

	double StatsRunView::renderCPU() const
	{
		return 1.0f / F(float, 0x1c0) * F(double, 0x1d0) * 100.0;
	}

	double StatsRunView::uiCPU() const
	{
		return 1.0f / F(float, 0x1c0) * F(double, 0x1d8) * 100.0;
	}

	int StatsWorldView::numPrimitives() const
	{
		return F(int, 0xb0);
	}

	float StatsWorldView::environmentSpeed() const
	{
		return F(float, 0x80);
	}

	int StatsWorldView::numLinkCalls() const
	{
		return F(int, 0xec);
	}

	int StatsWorldView::numContacts() const
	{
		return F(int, 0xe8);
	}

	int StatsKernelView::numPoints() const
	{
		return *(int*)(*(char**)((char*)this + 0x10) + 0x1c);
	}

	int StatsKernelView::numConnectors() const
	{
		return *(int*)(*(char**)((char*)this + 0x10) + 0x28);
	}

	int StatsKernelView::numBodies() const
	{
		return *(int*)(*(char**)((char*)this + 0x10) + 4);
	}

	int StatsKernelView::matrixSize() const
	{
		char* k = *(char**)((char*)this + 0x10);
		return (int)((char*)(*(int*)(k + 0x28)) + *(int*)(k + 4) * 6);
	}

	int StatsWorldView::numHashNodes() const
	{
		char* h = **(char***)((char*)this + 0x84);
		return *(int*)(h + 0x78);
	}

	int StatsWorldView::maxBucketSize() const
	{
		char* h = **(char***)((char*)this + 0x84);
		return *(int*)(h + 0x7c);
	}

	int StatsKernelView::solverIterations() const
	{
		char* k = *(char**)((char*)this + 0x10);
		int n = *(int*)(k + 0x28) + *(int*)(k + 4) * 6 + 4;
		return (int)sqrt(sqrt((double)n)) + 1;
	}

	int StatsWorldView::getMetric(int i) const
	{
		StatsMetricSrc* m = *(StatsMetricSrc**)((char*)this + 0x88);
		return m->metric(i);
	}
}

// ---- merged from SpecData.cpp ----
namespace RBX
{
	namespace Render
	{
		static float getShaderModel()
		{
			if ((G3D::GLCaps::supports_GL_ARB_fragment_shader() && G3D::GLCaps::supports_GL_ARB_vertex_shader()) ||
			    (G3D::GLCaps::supports_GL_ARB_shader_objects() && G3D::GLCaps::supports_GL_ARB_shading_language_100()))
				return 2.0f;

			if (G3D::GLCaps::supports("GL_ATI_fragment_shader") ||
			    G3D::GLCaps::supports("GL_NV_fragement_program")) // yes, this is a typo. crazy, right?
				return 2.0f;

			if (G3D::GLCaps::supports("GL_ATI_texture_env_combine3") || G3D::GLCaps::supports("GL_NV_texture_shader3"))
				return 1.4f;

			if (G3D::GLCaps::supports("GL_NV_register_combiners"))
				return 1.2f;

			return 1.0f;
		}

		typedef void (*DELAY_FUNC)(unsigned uiMS);

		static G3D::int64 GetCyclesDifference(DELAY_FUNC DelayFunction, unsigned uiParameter)
		{
			unsigned t0Hi, t0Lo;
			unsigned t1Hi, t1Lo;

			// Calculate the frequency of the CPU instructions.
			__try
			{
				__asm
				{
					rdtsc
						mov esi, eax
						mov edi, edx

						push uiParameter
						call DelayFunction

						pop ebx

						rdtsc
						mov t1Hi, edx
						mov t1Lo, eax
						mov t0Hi, edi
						mov t0Lo, esi
				}
			}
			__except (1)
			{
				return 0;
			}

			return ((G3D::int64)t1Hi * 0x100000000 + t1Lo) - (((G3D::int64)t0Hi << 32) + t0Lo);
		}

		static void Delay(unsigned time)
		{
			LARGE_INTEGER Frequency, StartCounter, EndCounter;
			G3D::int64 x;

			// Get the frequency of the high performance counter.
			if (!QueryPerformanceFrequency(&Frequency))
				return;

			x = Frequency.QuadPart / 1000 * time;

			// Get the starting position of the counter.
			QueryPerformanceCounter(&StartCounter);

			do
			{
				// Get the ending position of the counter.
				QueryPerformanceCounter(&EndCounter);
			} while (EndCounter.QuadPart - StartCounter.QuadPart < x);
		}

		static void DelayOverhead(unsigned time)
		{
			LARGE_INTEGER Frequency, StartCounter, EndCounter;
			G3D::int64 x;

			// Get the frequency of the high performance counter.
			if (!QueryPerformanceFrequency(&Frequency))
				return;

			x = Frequency.QuadPart / 1000 * time;

			// Get the starting position of the counter.
			QueryPerformanceCounter(&StartCounter);

			do
			{
				// Get the ending position of the counter.
				QueryPerformanceCounter(&EndCounter);
			} while (EndCounter.QuadPart - StartCounter.QuadPart == x);
		}

		static int getCPUSpeed()
		{
			G3D::int32 speed;

			// TODO: wrong version of RegistryUtil
			// this is actually RegistryUtil::read32bitNumber, the function was renamed to readInt32 in a later G3D commit
			if (G3D::RegistryUtil::readInt32(
			        "HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\~MHz", speed))
			{
				if (speed > 300)
					return speed;
			}

			unsigned repetitions = 2;
			unsigned mSecPerRepetition = 50;
			G3D::int64 total = 0;
			G3D::int64 overhead = 0;

			for (unsigned i = 0; i < repetitions; i++)
			{
				total += GetCyclesDifference(&Delay, mSecPerRepetition);
				overhead += GetCyclesDifference(&DelayOverhead, mSecPerRepetition);
			}

			// Calculate the MHz speed.
			total -= overhead;
			total /= repetitions;
			total /= mSecPerRepetition;
			total /= 1000;

			if (total < 100 || total > 50000)
				total = 1400;

			return total;
		}

		static std::string getCPUMake()
		{
			std::string cpu_name;
			if (G3D::RegistryUtil::readString(
			        "HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0\\ProcessorNameString",
			        cpu_name))
				return cpu_name;
			else
				return "?";
		}

		static std::string getMaxRes()
		{
			int width = GetSystemMetrics(SM_CXSCREEN);
			int height = GetSystemMetrics(SM_CYSCREEN);

			std::string w = boost::lexical_cast<std::string>(width);
			std::string h = boost::lexical_cast<std::string>(height);

			return w + "x" + h;
		}

		static int inline_getTotalRAM()
		{
			MEMORYSTATUS memoryStatus;
			GlobalMemoryStatus(&memoryStatus);

			return memoryStatus.dwTotalPhys;
		}

		static int getCPUCount()
		{
			int count = 0;
			for (;;)
			{
				std::string path =
				    G3D::format("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\%d", count);
				if (!G3D::RegistryUtil::keyExists(path))
					break;
				++count;
			}
			return count;
		}

		SpecData::SpecData()
		    : shaderModel(glLoaded ? getShaderModel() : 0.0f),
		      videoMemory(G3D::DXCaps::videoMemorySize() / (1 << 20)),
		      glVendor(glLoaded ? G3D::GLCaps::vendor() : "?"),
		      gfxcard(glLoaded ? G3D::GLCaps::renderer() : "?"),
		      CPUSpeed(getCPUSpeed()),
		      CPUCount(getCPUCount()),
		      cpu(getCPUMake()),
		      ram(inline_getTotalRAM() / (1 << 20)),
		      resolution(getMaxRes())
		{
		}

	}
}

// ---- merged from LuaBridgeInstance.cpp ----
using namespace RBX;
using namespace RBX::Lua;
using namespace RBX::Reflection;
using namespace RBX::Soundscape;

template<>
inline bool RBX::Reflection::TypedPropertyDescriptor<int>::equalValues(
    const RBX::Reflection::DescribedBase* a, const RBX::Reflection::DescribedBase* b) const
{
	return getValue(a) == getValue(b);
}

void RBX::Lua::newweaktable(lua_State* L, const char* mode)
{
	lua_newtable(L);
	lua_pushvalue(L, -1);
	lua_setmetatable(L, -2);
	lua_pushliteral(L, "__mode");
	lua_pushstring(L, mode);
	lua_settable(L, -3);
}

size_t LuaArguments2008::size() const
{
	return lua_gettop(L) - 1;
}

void LuaArguments2008::get(int index, Reflection::Value& value) const
{
	get(L, index + offset, value, true);
}

const luaL_Reg ObjectBridge::classLibrary[] = {{"new", ObjectBridge::newInstance}, {NULL, NULL}};

bool Reflection::EnumPropertyDescriptor::setEnumItem(
    Reflection::DescribedBase* instance, const Reflection::EnumDescriptor::Item& item) const
{
	if (&item.owner != &enumDescriptor)
		return false;
	return setEnumValue(instance, item.value);
}

int ObjectBridge::newInstance(lua_State* thread)
{
	const Name& name = Name::lookup(tostringChecked(thread, 1));
	boost::shared_ptr<Instance> instance = AbstractFactoryProduct<Instance>::create(name);

	if (lua_gettop(thread) >= 2)
	{
		boost::shared_ptr<Instance> parent = ObjectBridge::getInstance(thread, 2);

		if (parent)
			instance->setParent(parent.get()); // 0061bb70: original calls setParent(Instance*) here
	}

	ObjectBridge::push(thread, instance);

	return 1;
}

static void pushLuaValue(ConstProperty p, lua_State* L)
{
	if (p.getDescriptor().type == Type::singleton<int>())
	{
		lua_pushinteger(L, p.getValue<int>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<bool>())
	{
		lua_pushboolean(L, p.getValue<bool>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<float>())
	{
		lua_pushnumber(L, p.getValue<float>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<double>())
	{
		lua_pushnumber(L, p.getValue<double>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<std::string>())
	{
		lua_pushstring(L, p.getStringValue().c_str());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<Instance> >())
	{
		ObjectBridge::push(L, p.getValue<boost::shared_ptr<Instance> >());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<DescribedBase> >())
	{
		ObjectBridge::push(L, p.getValue<boost::shared_ptr<DescribedBase> >());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::Vector3>())
	{
		Vector3Bridge::pushVector3(L, p.getValue<G3D::Vector3>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::CoordinateFrame>())
	{
		CoordinateFrameBridge::pushCoordinateFrame(L, p.getValue<G3D::CoordinateFrame>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::Color3>())
	{
		Color3Bridge::pushColor3(L, p.getValue<G3D::Color3>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<BrickColor>())
	{
		BrickColorBridge::pushNewObject(L, p.getValue<BrickColor>());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<ContentId>())
	{
		lua_pushstring(L, p.getStringValue().c_str());
		return;
	}

	if (p.getDescriptor().type == Type::singleton<FunctionRef>())
	{
		lua_pushfunction(L, p.getValue<FunctionRef>());
		return;
	}

	if (p.getDescriptor().type ==
	    Type::singleton<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >())
	{
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > objects =
		    p.getValue<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >();
		if (objects)
		{
			std::vector<boost::shared_ptr<Instance> >::const_iterator iter = objects->begin();
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = objects->end();

			lua_createtable(L, end - iter, 0);

			for (int i = 1; iter != end; i++)
			{
				ObjectBridge::push(L, *iter);
				lua_rawseti(L, -2, i);
				++iter;
			}
		}
		else
		{
			lua_newtable(L);
		}
		return;
	}

	PropertyDescriptor& descriptor = const_cast<PropertyDescriptor&>(p.getDescriptor());
	EnumPropertyDescriptor* enumDesc = dynamic_cast<EnumPropertyDescriptor*>(&descriptor);
	if (enumDesc)
	{
		int val = enumDesc->getEnumValue(p.getInstance());
		for (std::vector<const EnumDescriptor::Item*>::const_iterator it = enumDesc->enumDescriptor.begin();
		    it != enumDesc->enumDescriptor.end(); ++it)
		{
			if ((*it)->value == val)
			{
				EnumItem::push(L, *it);
				return;
			}
		}
		lua_pushinteger(L, val);
		return;
	}

	RefPropertyDescriptor* refDesc = dynamic_cast<RefPropertyDescriptor*>(&descriptor);
	if (refDesc)
	{
		DescribedBase* ref = refDesc->getRefValue(p.getInstance());

		if (ref)
			ObjectBridge::push(L, static_cast<Instance*>(ref)->shared_from_this());
		else
			ObjectBridge::push(L, boost::shared_ptr<Instance>());

		return;
	}

	throw std::runtime_error(
	    G3D::format("Unable to get property %s, type %s", descriptor.name.c_str(), descriptor.type.name.c_str()));
}

template<>
int ObjectBridge::on_index(const boost::shared_ptr<DescribedBase>& object, const char* name, lua_State* L)
{
	if (!object)
		throw std::runtime_error("The object has been deleted");

	const Name& name2 = Name::lookup(name);

	// what's with the scopes? they can't be inlines

	{
		PropertyIterator iter = object->findProperty(name2);
		if (iter != object->properties_end())
		{
			pushLuaValue(*iter, L);
			return 1;
		}
	}

	{
		FunctionIterator iter = object->findFunction(name2);
		if (iter != object->functions_end())
		{
			const FunctionDescriptor* fd = (*iter).getDescriptor();

			lua_pushlightuserdata(L, (void*)fd);
			lua_rawget(L, LUA_ENVIRONINDEX);

			if (lua_type(L, -1) == LUA_TNIL)
			{
				lua_pop(L, 1);
				lua_pushlightuserdata(L, (void*)fd);
				lua_pushcclosure(L, ObjectBridge::callMemberFunction, 1);
				lua_pushlightuserdata(L, (void*)fd);
				lua_pushvalue(L, -2);
				lua_settable(L, LUA_ENVIRONINDEX);
			}

			return 1;
		}
	}

	{
		SignalIterator iter = object->findSignal(name2);
		if (iter != object->signals_end())
		{
			Signal s = *iter;
			SignalBridge::push(L, s.getSignalInstance());
			return 1;
		}
	}

	Instance* instance = dynamic_cast<Instance*>(object.get());
	if (instance)
	{
		Instance* child = instance->findFirstChildByName(name);
		if (child)
		{
			ObjectBridge::push(L, shared_from(child));
			return 1;
		}
	}

	if (name2.empty())
	{
		std::string pascalName = name;
		pascalName[0] = toupper(name[0]);

		if (pascalName[0] != name[0] && !Name::lookup(pascalName).empty())
			return on_index(object, pascalName.c_str(), L);
	}

	throw std::runtime_error(G3D::format("%s is not a valid member of %s", name, instance->getClassName().c_str()));
}

static void assignLuaValue(Property p, lua_State* L, int index)
{
	if (p.getDescriptor().type == Type::singleton<int>())
	{
		p.setValue<int>(lua_tointeger(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<bool>())
	{
		p.setValue<bool>(lua_toboolean(L, index) != 0);
		return;
	}

	if (p.getDescriptor().type == Type::singleton<float>())
	{
		p.setValue<float>(tonumberClamped(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<double>())
	{
		p.setValue<double>(tonumberClamped(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<std::string>())
	{
		p.setValue<std::string>(tostringChecked(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<FunctionRef>())
	{
		p.setValue(FunctionRef(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<Instance> >())
	{
		p.setValue(ObjectBridge::getInstance(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<boost::shared_ptr<DescribedBase> >())
	{
		p.setValue(ObjectBridge::getPtr(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::Vector3>())
	{
		p.setValue(Vector3Bridge::getObject(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::CoordinateFrame>())
	{
		p.setValue(CoordinateFrameBridge::getObject(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<G3D::Color3>())
	{
		p.setValue(Color3Bridge::getObject(L, index));
		return;
	}

	if (p.getDescriptor().type == Type::singleton<BrickColor>())
	{
		p.setValue(BrickColorBridge::getObject(L, index));
		return;
	}

	if (dynamic_cast<const TypedPropertyDescriptor<SoundId>*>(&p.getDescriptor()))
	{
		p.setValue<SoundId>(ContentId(tostringChecked(L, index)));
		return;
	}

	if (dynamic_cast<const TypedPropertyDescriptor<TextureId>*>(&p.getDescriptor()))
	{
		p.setValue<TextureId>(ContentId(tostringChecked(L, index)));
		return;
	}

	if (const EnumPropertyDescriptor* enumDesc = dynamic_cast<const EnumPropertyDescriptor*>(&p.getDescriptor()))
	{
		const EnumDescriptor::Item* item;
		if (Bridge<EnumDescriptorItemPtr, false>::getValue(L, index, item))
		{
			if (!enumDesc->setEnumItem(p.getInstance(), *item))
				throw std::runtime_error(
				    G3D::format("Invalid type %s for enum %s", item->owner.name.c_str(), enumDesc->name.c_str()));
		}
		else if (lua_isnumber(L, index))
		{
			if (!enumDesc->setEnumValue(p.getInstance(), lua_tointeger(L, index)))
				throw std::runtime_error(
				    G3D::format("Invalid value %d for enum %s", lua_tointeger(L, index), enumDesc->name.c_str()));
		}
		else if (lua_isstring(L, index))
		{
			if (!enumDesc->setStringValue(p.getInstance(), lua_tostring(L, index)))
				throw std::runtime_error(
				    G3D::format("Invalid value \"%s\" for enum %s", lua_tostring(L, index), enumDesc->name.c_str()));
		}
		else
		{
			throw std::runtime_error(G3D::format("Invalid value for enum %s", enumDesc->name.c_str()));
		}
		return;
	}

	if (const RefPropertyDescriptor* refDesc = dynamic_cast<const RefPropertyDescriptor*>(&p.getDescriptor()))
	{
		boost::shared_ptr<Instance> value = ObjectBridge::getInstance(L, index);
		refDesc->setRefValue(p.getInstance(), value.get());
		return;
	}

	const PropertyDescriptor& descriptor = p.getDescriptor();
	throw std::runtime_error(
	    G3D::format("Unable to set property %s, type %s", descriptor.name.c_str(), descriptor.type.name.c_str()));
}

// TODO: 91.56%
// a lot of stack space gets wasted for some reason
template<>
void ObjectBridge::on_newindex(boost::shared_ptr<DescribedBase>& object, const char* name, lua_State* L)
{
	// (0033F8)  S_BPREL32: [FFFFFF68], Type:             0x3058, iter
	// (00340C)  S_BPREL32: [FFFFFF58], Type:             0x238B, parent (boost::shared_ptr<RBX::Instance>)

	if (!object)
		throw std::runtime_error("The object has been deleted");

	DescribedBase* objectPtr = object.get();
	PropertyIterator iter = object->findProperty(Name::lookup(name));
	if (iter != object->properties_end())
	{
		if ((*iter).getDescriptor() == Instance::propParent)
		{
			Instance* instance = dynamic_cast<Instance*>(objectPtr);

			if (!instance)
				throw std::runtime_error(
				    G3D::format("%s is not a valid member of %s", name, object->classDescriptor().name.c_str()));

			boost::shared_ptr<Instance> parent = ObjectBridge::getInstance(L, 3);

			if (instance->getParent() != parent.get())
			{
				if (!instance->canSetParent(parent.get()))
					StandardOut::singleton()->print(MESSAGE_WARNING, "%s should not be a child of %s",
					    instance->getFullName().c_str(), parent->getFullName().c_str());

				instance->setParent2(parent);
			}
		}
		else
		{
			assignLuaValue(*iter, L, 3);
		}

		return;
	}

	throw std::runtime_error(
	    G3D::format("%s is not a valid member of %s", name, object->classDescriptor().name.c_str()));
}

namespace RBX
{
	namespace Lua
	{
		template bool Bridge<EnumDescriptorItemPtr, false>::getValue<EnumDescriptorItemPtr>(
		    lua_State*, size_t, EnumDescriptorItemPtr&);
		template bool SharedPtrBridge<Reflection::DescribedBase>::getPtr<boost::shared_ptr<Reflection::DescribedBase> >(
		    lua_State*, size_t, boost::shared_ptr<Reflection::DescribedBase>&);
	}

	namespace Reflection
	{
		template<typename T>
		T ConstProperty::getValue() const
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			return typed->getValue(getInstance());
		}

		template<typename T>
		void Property::setValue(const T& value)
		{
			const TypedPropertyDescriptor<T>* typed = dynamic_cast<const TypedPropertyDescriptor<T>*>(&getDescriptor());
			if (typed == NULL)
				throw std::bad_cast();
			typed->setValue(getInstance(), value);
		}

	}

	namespace Lua
	{
		bool LuaArguments2008::get(lua_State* L, int luaIndex, Reflection::Value& value, bool nested)
		{
			if (luaIndex > lua_gettop(L))
				return false;

			switch (lua_type(L, luaIndex))
			{
			case LUA_TNUMBER: {
				double rhs = lua_tonumber(L, luaIndex);
				value = rhs;
				break;
			}
			case LUA_TBOOLEAN: {
				bool rhs = lua_toboolean(L, luaIndex) != 0;
				value = rhs;
				break;
			}
			case LUA_TSTRING:
				value = std::string(lua_tostring(L, luaIndex));
				break;
			case LUA_TTABLE: {
				const int n = static_cast<const int>(lua_objlen(L, luaIndex));
				value = Reflection::ValueCollection(n);
				int i = 1;
				Reflection::ValueCollection& values = value.cast<Reflection::ValueCollection&>();
				if (n >= 1)
				{
					do
					{
						Reflection::Value& ival = values[i - 1];
						lua_rawgeti(L, luaIndex, i);
						get(L, -1, ival, false);
						lua_pop(L, 1);
						i++;
					} while (i <= n);
				}
				return true;
			}
			case LUA_TNIL:
				if (nested)
					return false;
				value = Reflection::Value();
				break;
			case LUA_TFUNCTION:
				value = lua_tofunction(L, luaIndex);
				break;
			default:
				value = Reflection::Value();
				break;
			case LUA_TUSERDATA:
				if (CoordinateFrameBridge::getValue(L, luaIndex, value) ||
				    Vector3Bridge::getValue(L, luaIndex, value) || Color3Bridge::getValue(L, luaIndex, value) ||
				    BrickColorBridge::getValue(L, luaIndex, value) || ObjectBridge::getPtr(L, luaIndex, value))
					break;
				value = Reflection::Value();
				break;
			}
			return true;
		}
	}
}

static void checkWriteAccess(Instance* instance)
{
	if (Security::Context::current().hasPermission(Security::Administrator))
		return;

	if (dynamic_cast<Stats::StatsService*>(instance))
		Security::Context::current().requirePermission(Security::Administrator, "modify a StatsService");

	Instance* root = instance->getParent() ? instance->getParent()->getRootAncestor() : instance;
	DataModel* dataModel = dynamic_cast<DataModel*>(root);
	if (dataModel)
	{
		Instance* guiRoot = dataModel->guiRoot.get();
		if (guiRoot == instance || guiRoot->isAncestorOf(instance))
			Security::Context::current().requirePermission(Security::Administrator, "GuiRoot");

		Instance* guiHooks = dataModel->guiHooks.get();
		if (guiHooks == instance || guiHooks->isAncestorOf(instance))
			Security::Context::current().requirePermission(Security::Administrator, "GuiHooks");
	}
}

int ObjectBridge::callMemberFunction(lua_State* L)
{
	const Reflection::FunctionDescriptor* fd =
	    static_cast<const Reflection::FunctionDescriptor*>(lua_touserdata(L, lua_upvalueindex(1)));

	// INFERRED: the 2008 security value is used directly as a Security::Permissions (cmp [fd+0x10], 0 then pushed
	if (fd->security)
		Security::Context::current().requirePermission(
		    static_cast<Security::Permissions>(fd->security), fd->name.c_str());

	boost::shared_ptr<Reflection::DescribedBase> instance;

	if (!getPtr(L, 1, instance) || !instance)
		throw std::runtime_error(
		    G3D::format("Did you forget a semicolon?  The first argument of member function %s must be an Object",
		        fd->name.c_str()));

	checkWriteAccess(dynamic_cast<Instance*>(instance.get()));

	if (!fd->isMemberOf(instance.get()))
		throw std::runtime_error(G3D::format(
		    "The function %s is not a member of \"%s\"", fd->name.c_str(), instance->classDescriptor().name.c_str()));

	LuaArguments2008 args(L, 1);
	fd->execute(instance.get(), args);
	return args.pushReturnValue();
}
