// =============================================================================
// ToolsArrow.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/tool/ToolsArrow.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#undef _RELEASEASSERT
#include "tool/ToolsArrow.h"
#include "tool/DragTool.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include <G3D/Rect2D.h>

namespace RBX
{
	const std::string ArrowToolBase::getCursorName() const
	{
		return overInstance ? "DragCursor" : "ArrowCursor";
	}

	void ArrowToolBase::onMouseIdle(const UIEvent& uiEvent)
	{
		overInstance = getUnlockedPart(uiEvent) != NULL;
	}

	void ArrowToolBase::onMouseHover(const UIEvent& uiEvent)
	{
		onMouseIdle(uiEvent);
	}

	// 00617780. Frame 0x34: the shared_from temporary (frame +0) shares its slot with the by-value decal argument's
	// unwind pointer (mov [esp+0x18], esp at 006178dc), so the FilteredSelection client and the DragTool call sit in
	// their own block. Rejected (frame 0x38): no inner block; shift-first early return; `if (!isSelected) setSelection`.
	MouseCommand* ArrowToolBase::onMouseDown(const UIEvent& uiEvent)
	{
		RBXASSERT(uiEvent.eventType == UIEvent::MOUSE_LEFT_BUTTON_DOWN);

		G3D::Vector3 hitWorld;

		PartInstance* part = getUnlockedPart(uiEvent, hitWorld);
		if (part)
		{
			Instance* top = getTopSelectable3d(part);
			UserInputBase* input = uiEvent.userInput;

			ServiceClient<Selection> selection(workspace);

			if (!input->keyDown(SDLK_RSHIFT) && !input->keyDown(SDLK_LSHIFT) &&
				!input->keyDown(SDLK_RCTRL) && !input->keyDown(SDLK_LCTRL))
			{
				boost::shared_ptr<Decal> decal;
				if (selection->isSelected(top))
				{
					decal = shared_from(getDecal(part, uiEvent));
				}
				else
				{
					selection->setSelection(top);
				}
				{
					ServiceClient<FilteredSelection<Instance>> instanceSelection(workspace);
					return DragTool::onMouseDown(part, hitWorld, instanceSelection->items(), uiEvent, workspace, decal);
				}
			}
			else
			{
				if (selection->isSelected(top))
					selection->removeFromSelection(top);
				else
					selection->addToSelection(top);
			}

			return NULL;
		}
		else
		{
			MouseCommand* newCommand = new BoxSelectCommand(workspace);
			return newCommand->onMouseDown(uiEvent);
		}
	}

}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::FilteredSelection<RBX::Instance>;
template class RBX::ServiceClient<RBX::FilteredSelection<RBX::Instance> >;
template class boost::shared_ptr<RBX::Decal>;
template class boost::shared_ptr<RBX::FilteredSelection<RBX::Instance> >;

// 2008-06 native ServiceProvider::find / create for FilteredSelection<Instance> (inactive). 00617340 (174 B, registry
// placeholder func_00617340): the service-array lookup (call_once 00557330 with the index initializer 00616400 and its
// once_flag 0097bf00, doGetClassIndex 00616240 guarded by 0097bef8, serviceArray +0x190 (+0x19c / +0x1a0, 8-byte
// shared_ptr elements), resize 004124c0 when too short). Its only caller 006173f0 (create<FilteredSelection<Instance>>:
// Creatable<Instance>::create 00616ee0 allocating 0x154 and constructing the FilteredSelection<Instance> of vtable
// 00843b0c (RTTI .?AV?$FilteredSelection@VInstance@RBX@@@RBX@@), then Instance::setParent 0055a8f0). The template bodies
// are the unit-local definitions of native-classes/FilteredSelectionFactory.cpp (v8tree/Service.h only declares them),
// which instantiates the ModelInstance / PVInstance copies; no unit instantiated the Instance one.
// Batch 44: find (174 B), create (228 B), doGetClassIndex (91 B), getClassIndex (23 B) and Creatable::create (120 B) compile
// byte-identical (relocations masked) but stay uncredited: each has many relocation-masked twins and the references that
// tell them apart (the once_flag 0097bf00, the index guard 0097bef8, the placeholders 00616240 / 00616400, and 00616ee0,
// which the registry names create<Glue>) carry no registry names. Registry proposal in the batch 44 notes.
#include <boost/thread/once.hpp>

namespace RBX {
template<class Class> size_t ServiceProvider::doGetClassIndex() {
    static size_t index = newIndex();
    return index;
}
template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
template<class Class> size_t ServiceProvider::getClassIndex() {
    static boost::once_flag flag = BOOST_ONCE_INIT;
    boost::call_once(&callDoGetClassIndex<Class>, flag);
    return doGetClassIndex<Class>();
}
template<class Class> Class* ServiceProvider::find() const {
    size_t index = getClassIndex<Class>();
    if (index + 1 > serviceArray.size()) serviceArray.resize(index + 1);
    else {
        Class* service = static_cast<Class*>(serviceArray[index].get());
        if (service) return service;
    }
    // These two original specializations have no class-name fallback.
    // The unreachable tail preserves their original exception-handling codegen.
    if (true) return NULL;
    boost::shared_ptr<Instance> item;
    if (!item) return NULL;
    serviceArray[index] = item;
    return static_cast<Class*>(item.get());
}
// 00617340 (registry placeholder func_00617340)
template FilteredSelection<Instance>* ServiceProvider::find<FilteredSelection<Instance> >() const;
template<class Class> Class* ServiceProvider::create() const {
    Class* service = find<Class>();
    if (!service) {
        boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
        service = value.get();
        size_t index = getClassIndex<Class>();
        serviceArray[index] = value;
        service->setParent(const_cast<ServiceProvider*>(this));
    }
    return service;
}
// 006173f0
template FilteredSelection<Instance>* ServiceProvider::create<FilteredSelection<Instance> >() const;
}

// INFERRED: sub_00616320 (placeholder name for 00616320 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <set>
#include <boost/ref.hpp>
#include "util/Name.h"

namespace RBX {

boost::reference_wrapper<Selection> sub_00616320(std::set<PartInstance*>::const_iterator first, std::set<PartInstance*>::const_iterator last, boost::reference_wrapper<Selection> selection)
{
	for (; first != last; ++first)
		selection.get().removeFromSelection(*first);
	return selection;
}

}
