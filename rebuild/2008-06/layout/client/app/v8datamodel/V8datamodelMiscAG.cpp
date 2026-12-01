// 005a3230 ?create@Creator@?$FactoryProduct@VFlag@RBX@@VTool@2@$1?sFlag@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Flag.h"
#include "v8datamodel/Tool.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Flag, RBX::Tool, RBX::sFlag>::Creator::create() const;

#include "v8datamodel/Selection.h"

// INFERRED: Instantiate the vendor implementation already defined in Object.h.
template boost::shared_ptr<RBX::Selection>
RBX::Creatable<RBX::Instance>::create<RBX::Selection>();

#include <string>
#include <cstddef>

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

#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/MegaDragger.h"
#include "tool/AxisMoveTool.h"
#include "tool/AxisMoveGrid.h"
#include "util/Math.h"

// INFERRED: the original object was built with /fp:fast (inline fsqrt, no float spills).
// The flag line is fixed, so the pragma reproduces fp:fast for this function.
#pragma float_control(precise, off, push)

namespace RBX {

void AxisMoveTool::onMouseMove(const UIEvent& event) {
	if (!dragging && (G3D::Vector2(event.mousePosition) - G3D::Vector2(mouseDownView)).length() > 4.0f) {
		ServiceClient<FilteredSelection<PVInstance> > selection(workspace);
		megaDragger.reset(new MegaDragger(0, selection->items(), workspace));
		megaDragger->startDragging();
		megaDragger->alignAndCleanParts();
		dragging = true;
	}
	if (dragging && megaDragger->anyDragPartAlive()) {
		G3D::Vector3 hit = Math::closestPointOnRay(dragRay, getUnitMouseRay(event));
		hit = Math::toGrid(hit, axisMoveGrid());
		G3D::Vector3 delta = Math::toGrid(hit - dragPoint, axisMoveGrid());
		if (delta != G3D::Vector3::zero()) {
			megaDragger->continueDragging();
			G3D::Vector3 moved = megaDragger->safeMoveAlongLine(delta);
			if (moved != G3D::Vector3::zero())
				dragPoint = Math::toGrid(dragPoint + moved, axisMoveGrid());
		}
	}
}

}

#pragma float_control(pop)
