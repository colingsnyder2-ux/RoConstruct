// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#undef _RELEASEASSERT
// 2008-06 native rows of the v8datamodel/Workspace.cpp unit inside the application range 005a4000..005a8000
//. Built against the
// native v8datamodel/Workspace.h, v8datamodel/Camera.h and reflection/*.h, all read-only.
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

// 005a0de0 ?joinAllHack@Workspace@RBX@@QAEXXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone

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
