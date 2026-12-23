// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "tool/ToolsArrow.h"
#include "tool/DragTool.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include <G3D/Rect2D.h>
#include <boost/thread/once.hpp>
#include "tool/GroupDragTool.h"
#include "v8tree/Instance.h"
#include "v8datamodel/JointInstance.h"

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
    if (true) return NULL;
    boost::shared_ptr<Instance> item;
    if (!item) return NULL;
    serviceArray[index] = item;
    return static_cast<Class*>(item.get());
}
// 00617340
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
}

// 00616da0: explicit instantiation of the class the body at 00616da0 stores the vftable of (RTTI identity)

template class RBX::FilteredSelection<RBX::Instance>;
template class RBX::ServiceClient<RBX::FilteredSelection<RBX::Instance> >;
template class boost::shared_ptr<RBX::Decal>;
template class boost::shared_ptr<RBX::FilteredSelection<RBX::Instance> >;
template void RBX::Name::callDoDeclare<RBX::sGroupDragTool>();
template class RBX::FilteredSelection<class RBX::Instance>;
template class RBX::FilteredSelection<class RBX::Instance>;
template void RBX::Name::callDoDeclare<RBX::sGlue>();
namespace RBX {
template FilteredSelection<Instance>* ServiceProvider::find<FilteredSelection<Instance> >() const;
template FilteredSelection<Instance>* ServiceProvider::create<FilteredSelection<Instance> >() const;
}
