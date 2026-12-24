// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#undef _RELEASEASSERT
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "v8world/World.h"
#include "v8datamodel/DataModel.h"
#include "tool/MegaDragger.h"
#include "tool/AxisMoveTool.h"
#include "tool/AxisMoveGrid.h"
#include "StandardVerbs.h"
#include "tool/ModelTools.h"
#include "v8datamodel/ToolsPart.h"
#include "tool/SurfaceTool.h"
#include "tool/SurfaceTools.h"
#include "tool/BasicMouseTools.h"
#include "tool/FlatTool.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/PartInstance.h"
#include <string>
#include <cstddef>
#include "util/Name.h"
#include "v8datamodel/GameSettings.h"
#include <boost/thread/once.hpp>
#include "tool/ToolsArrow.h"
#include <typeinfo>
#include "tool/NullTool.h"
#include "tool/ResizeTool.h"
#include "tool/ShootTools.h"
#include "tool/GroupDragTool.h"
#include "tool/PartDragTool.h"
#include "v8datamodel/Stats.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"
#include <afxwin.h>
#include <afxdisp.h>
#include "util/standardout.h"
#include "util/Http.h"
#include <urlmon.h>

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

// 005a0de0

namespace RBX {
char sAxisMoveTool[] = "AxisMove";
}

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

namespace RBX {
template<> MouseCommand* TToolVerb<FillTool, RunStateVerb>::newMouseCommand() { return new FillTool(dataModel->getWorkspace()); }
template<> MouseCommand* TToolVerb<DropperTool, RunStateVerb>::newMouseCommand() { return new DropperTool(dataModel->getWorkspace()); }
template<> MouseCommand* TToolVerb<ModelSetPrimaryPartTool, RunStateVerb>::newMouseCommand() { return new ModelSetPrimaryPartTool(dataModel->getWorkspace()); }
}

namespace RBX {
SurfaceTool::SurfaceTool(Workspace* workspace) : MouseCommand(workspace), surface(NULL) {}
}

#undef _RELEASEASSERT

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

namespace RBX {
template<> MouseCommand* TToolVerb<CloneTool, RunStateVerb>::newMouseCommand() { return new CloneTool(dataModel->getWorkspace()); }
template<> MouseCommand* TToolVerb<FlatTool, RunStateVerb>::newMouseCommand() { return new FlatTool(dataModel->getWorkspace()); }
template<> MouseCommand* TToolVerb<GrabTool, RunStateVerb>::newMouseCommand() { return new GrabTool(dataModel->getWorkspace()); }
template<> MouseCommand* TToolVerb<HammerTool, RunStateVerb>::newMouseCommand() { return new HammerTool(dataModel->getWorkspace()); }
template<> MouseCommand* TToolVerb<LaserTool, RunStateVerb>::newMouseCommand() { return new LaserTool(dataModel->getWorkspace()); }
}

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

// INFERRED: the temporary returned by slot 14 is 0x20 bytes (frame sub esp,0x20) yet destroyed by the plain
// std::string dtor import: a std::string-derived class with one extra dword (a plain std::string temp is 0x1c).
struct S32 : std::string { int x; }; // INFERRED: extra dword, evidence = frame size, byte-exact

// INFERRED: all class layouts and names below are guesses derived from the disassembly offsets.

struct NameSource {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    // slot 14 (+0x38): returns a std::string by value
    virtual S32 getName() const;
};

struct Receiver {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    // slot 7 (+0x1c)
    virtual void handle(int arg, const std::string& name);
};

struct ContextObj {
    char pad[0x130];
    Receiver* receiver; // +0x130
};

struct TargetClass {
    char pad[0x3b0];
    NameSource* source; // +0x3b0
};

// the callee is called with only `this` on the stack
extern "C" ContextObj* fn_005a3330(TargetClass* self);

extern "C" void __fastcall fn_005a38f0(TargetClass* self, int unusedEdx, int arg1)
{
    ContextObj* ctx = fn_005a3330(self);
    Receiver* r = ctx->receiver;
    if (r) {
        r->handle(arg1, self->source->getName());
    }
}

// INFERRED: destroyJointsInTreeShared (name for 005a2330 chosen from the function's behavior)

namespace RBX {
template<int N>
void __cdecl wrapper(Instance* instance);

template<int N>
void __cdecl wrapper(Instance* instance)
{
	if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
		part->destroyJoints();
	else
		instance->for_eachChild(&wrapper<N>);
}

void __cdecl destroyJointsInTreeShared(boost::shared_ptr<Instance> instance)
{
	Instance* raw = instance.get();
	PartInstance* part = dynamic_cast<PartInstance*>(raw);
	if (part)
		part->destroyJoints();
	else
		raw->for_eachChild(&wrapper<1>);
}

}

// 005a3cb0

namespace boost {
template<class Target, class Source>
Target polymorphic_cast(Source* x)
{
	Target tmp = dynamic_cast<Target>(x);
	if (tmp == 0)
		throw std::bad_cast("bad cast");
	return tmp;
}

}

// INFERRED: destroyJointsInTree (name for 005a1950 chosen from the function's behavior)

namespace RBX {
void destroyJointsInTree(Instance* instance)
{
    if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
        part->destroyJoints();
    else
        instance->for_eachChild(&destroyJointsInTree);
}

}

namespace boost {
template RBX::Camera* polymorphic_cast<RBX::Camera*, RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase*);
}

#undef _RELEASEASSERT

namespace RBX
{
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
}

namespace RBX
{
void __declspec(noinline) Workspace::setThrottleEnabled(bool)
{
}
}

namespace RBX
{
	void append(const boost::shared_ptr<Instance>& item, std::vector<boost::shared_ptr<Instance> >* values)
	{
		values->push_back(item);
	}

}

namespace RBX
{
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
}

namespace RBX
{
template<> template<> boost::shared_ptr<Selection> Creatable<Instance>::create<Selection>();
template<class Class> Class* ServiceProvider::create(const Instance* context) {
    while (context) {
        if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context)) return provider->create<Class>();
        context = context->getParent();
    }
    return NULL;
}

}

namespace RBX {
template Selection* ServiceProvider::create<Selection>() const;
template Selection* ServiceProvider::create<Selection>(const Instance*);
}

#undef _RELEASEASSERT
namespace RBX {
// from tests/NativeArrowFactoryTrial.cpp
template<> MouseCommand* TToolVerb<ArrowTool,RunStateVerb>::newMouseCommand() {
    return new ArrowTool(this->dataModel->getWorkspace());
}
// from tests/NativeAxisMoveToolMethodsTrial.cpp

// from tests/NativeCloneToolTrial.cpp
// from tests/NativeFlatToolTrial.cpp
// from tests/NativeGameToolFactoryTrial.cpp

// from tests/NativeGlueToolFactoryTrial.cpp
// from tests/NativeGrabToolTrial.cpp
// from tests/NativeHammerWorkerTrial.cpp
// from tests/NativeHingeToolFactoryTrial.cpp
// from tests/NativeInletToolFactoryTrial.cpp
// from tests/NativeLaserTrial.cpp
// from tests/NativeLeftMotorToolFactoryTrial.cpp
// from tests/NativeModelSetFrontToolFactoryTrial.cpp
template<> MouseCommand* TToolVerb<ModelSetFrontTool, RunStateVerb>::newMouseCommand() { return new ModelSetFrontTool(dataModel->getWorkspace()); }
// from tests/NativeModelToolsTrial.cpp
// from tests/NativeNullToolFactoryTrial.cpp
template<> MouseCommand* TToolVerb<NullTool,RunStateVerb>::newMouseCommand() {
    return new NullTool(this->dataModel->getWorkspace());
}
// from tests/NativeOscillateMotorToolFactoryTrial.cpp
// from tests/NativePartToolsFactoriesTrial.cpp
// from tests/NativeResizeToolFactoryTrial.cpp
template<> MouseCommand* TToolVerb<ResizeTool, RunStateVerb>::newMouseCommand() {
    return new ResizeTool(dataModel->getWorkspace());
}
// from tests/NativeRightMotorToolFactoryTrial.cpp
// from tests/NativeRocketWorkerTrial.cpp
template<> MouseCommand* TToolVerb<RocketTool,RunStateVerb>::newMouseCommand() { return new RocketTool(dataModel->getWorkspace()); }
// from tests/NativeSlingshotWorkerTrial.cpp
template<> MouseCommand* TToolVerb<SlingshotTool,RunStateVerb>::newMouseCommand() { return new SlingshotTool(dataModel->getWorkspace()); }
// from tests/NativeStudsToolFactoryTrial.cpp
// from tests/NativeToolCheckedTrial.cpp
// from tests/NativeWeldToolFactoryTrial.cpp
// Named<...>::getName for the tool classes (from the same trials).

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
// isChecked: one template body, instantiated per tool (tests/NativeToolCheckedMultiTrial.cpp).
template<class Tool, class Base> bool TToolVerb<Tool, Base>::isChecked() const {
    MouseCommand* command = this->dataModel->getWorkspace()->getCurrentMouseCommand();
    if (command) return typeid(Tool) == typeid(*command);
    return false;
}
}

namespace RBX {
template bool TToolVerb<ArrowTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<ResizeTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<AxisMoveTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<FlatTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<GlueTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<WeldTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<StudsTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<InletTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<HingeTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<RightMotorTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<LeftMotorTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<OscillateMotorTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<ModelSetFrontTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<ModelSetPrimaryPartTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<AnchorTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<LockTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<FillTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<DropperTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<NullTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<GameTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<GrabTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<CloneTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<HammerTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<SlingshotTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<RocketTool, RunStateVerb>::isChecked() const;
template bool TToolVerb<LaserTool, RunStateVerb>::isChecked() const;
}
template class std::auto_ptr<RBX::MouseCommand>;

namespace RBX {
template boost::shared_ptr<Workspace> shared_from<Workspace>(Workspace*);
}

namespace RBX
{
	template boost::shared_ptr<WorkspaceStatsItem>
		Creatable<Instance>::create<WorkspaceStatsItem, Workspace*, World*, RunService*>(Workspace*, World*, RunService*);
}

namespace RBX
{
	template Selection* ServiceProvider::find<Selection>() const;
}

namespace RBX
{
	char sWorkspace[] = "Workspace";
	char sRootInstance[] = "RootInstance";

	extern const char sPVInstance[] = "PVInstance";
}

namespace RBX
{
	template<>
	const Name& NonFactoryProduct<RootInstance, sWorkspace>::getClassName() const
	{
		return className();
	}

	template const Name& NonFactoryProduct<RootInstance, sWorkspace>::className();
}

#pragma comment(linker, "/alternatename:??$create@VWorkspace@RBX@@@ServiceProvider@RBX@@QBEPAVWorkspace@1@XZ=??$find@VWorkspace@RBX@@@ServiceProvider@RBX@@QBEPAVWorkspace@1@XZ")

namespace ATL
{
	HRESULT __stdcall AtlReportError(REFCLSID, const char*, DWORD, const char*, REFIID, HRESULT);
}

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

struct S_func_005a05c0
{
	char pad0[1020];
	int m_x;
	int f();
};

int S_func_005a05c0::f()
{
	return m_x;
}

HRESULT validateWorkspaceSiteUrl(const wchar_t* url)
{
	return RBX::Http::trustCheck(CString(url)) ? S_OK : E_FAIL;
}

HRESULT validateWorkspaceSiteZone(const wchar_t* url, DWORD zone)
{
	if (zone == URLZONE_UNTRUSTED)
		return E_FAIL;
	return validateWorkspaceSiteUrl(url);
}
