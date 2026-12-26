// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "tool/BasicMouseTools.h"
#include "tool/PartDragTool.h"
#include "v8datamodel/DataModel.h"
#include "StandardVerbs.h"
#include "tool/ToolsArrow.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/GeometryService.h"
#include "tool/DragTool.h"
#include "tool/GroupDragTool.h"
#include "tool/DragUtilities.h"
#include "util/Extents.h"
#include <G3D/Sphere.h>
#include <G3D/CollisionDetection.h>
#include "util/UserInputBase.h"
#include "AppDraw/Textures.h"
#include "v8datamodel/ToolsPart.h"

namespace RBX
{
	char sGameTool[] = "GameTool";

	GameTool::GameTool(Workspace* workspace) : Named<MouseCommand, sGameTool>(workspace) {}

	GameTool::~GameTool() {}

	template<>
	MouseCommand* TToolVerb<GameTool, RunStateVerb>::newMouseCommand()
	{
		return new GameTool(dataModel->getWorkspace());
	}

	MouseCommand* GameTool::isSticky() const
	{
		return new GameTool(workspace);
	}

	void GameTool::onMouseIdle(const UIEvent& event)
	{
		onMouseHover(event);
	}

	void GameTool::onMouseHover(const UIEvent& event)
	{
		if (event.windowSize.x && event.windowSize.y)
		{
			G3D::Vector3 point;
			PartInstance* part = getUnlockedPartByLocalCharacter(event, point);
			if (!part)
				cursor = "ArrowFarCursor";
			else if (!canDrag(part, point))
				cursor = "ArrowCursor";
			else
				cursor = "DragCursor";
		}
	}

	MouseCommand* GameTool::onMouseDown(const UIEvent& event)
	{
		G3D::Vector3 point;
		PartInstance* part = getUnlockedPartByLocalCharacter(event, point);
		if (part && !part->getPartLocked() && !part->lockedInPlace() && characterCanReach(point))
			return (new PartDragTool(part, point, workspace, boost::shared_ptr<Instance>()))->onMouseDown(event);
		return NULL;
	}

	bool GameTool::canDrag(PartInstance* part, const G3D::Vector3& hitPoint)
	{
		return !part->getPartLocked() && !part->lockedInPlace() && characterCanReach(hitPoint);
	}

	void BoxSelectCommand::getMouseInstances(
	    std::set<Instance*>& instances, const UIEvent& uiEvent, G3D::Rect2D& selectBox)
	{
		Camera* camera = workspace->getCamera();
		G3D::Rect2D viewport = G3D::Rect2D::xyxy(0.0f, 0.0f, uiEvent.windowSize.x, uiEvent.windowSize.y);

		for (size_t i = 0; i < workspace->numChildren(); i++)
		{
			ILocation* location = dynamic_cast<ILocation*>(workspace->getChild(i));
			ISelectable3d* selectable3d = dynamic_cast<ISelectable3d*>(workspace->getChild(i));

			if (location && selectable3d)
			{
				Instance* instance = workspace->getChild(i);
				if (!PartInstance::getLocked(instance))
				{
					G3D::Vector3 gridPos = location->getLocation().translation;
					G3D::Vector3 projection = camera->getGCamera().project(gridPos, viewport);

					if (selectBox.contains(projection.xy()))
						instances.insert(instance);
				}
			}
		}
	}

	void BoxSelectCommand::render2d(Adorn* adorn)
	{
		G3D::Rect2D temp = G3D::Rect2D::xyxy(mouseDownView.x, mouseDownView.y, mouseCurrentView.x, mouseCurrentView.y);
		adorn->outlineRect2d(temp, 0.5f, G3D::Color3::gray());
	}

	void BoxSelectCommand::onMouseMove(const UIEvent& uiEvent)
	{
		mouseCurrentView = uiEvent.mousePosition;

		std::set<Instance*> instances;
		getMouseInstances(instances, uiEvent,
		    G3D::Rect2D::xyxy(mouseDownView.x, mouseDownView.y, mouseCurrentView.x, mouseCurrentView.y));

		if (reverseSelecting)
			selectReverse(instances);
		else
			selectAnd(instances);
	}

	MouseCommand* BoxSelectCommand::onMouseDown(const UIEvent& uiEvent)
	{
		previousItemsInBox.clear();
		capture();

		UserInputBase* input = uiEvent.userInput;
		reverseSelecting = input->keyDown(SDLK_RSHIFT) || input->keyDown(SDLK_LSHIFT);

		if (!reverseSelecting)
			selection->clearSelection();

		mouseDownView = uiEvent.mousePosition;
		mouseCurrentView = uiEvent.mousePosition;
		return this;
	}

	BoxSelectCommand::BoxSelectCommand(Workspace* workspace) : Base(workspace), selection(workspace) {}

	// INFERRED: selection.operator->() for the ServiceClient conversion: the target pushes `true` to createService before
	void BoxSelectCommand::selectAnd(const std::set<Instance*>& newItemsInBox)
	{
		std::set_difference(newItemsInBox.begin(), newItemsInBox.end(), previousItemsInBox.begin(),
		    previousItemsInBox.end(), Selection::AddIterator(selection.operator->()));
		std::set_difference(previousItemsInBox.begin(), previousItemsInBox.end(), newItemsInBox.begin(),
		    newItemsInBox.end(), Selection::RemoveIterator(selection.operator->()));
		previousItemsInBox = newItemsInBox;
	}

	void BoxSelectCommand::selectReverse(const std::set<Instance*>& newItemsInBox)
	{
		std::set_difference(newItemsInBox.begin(), newItemsInBox.end(), previousItemsInBox.begin(),
		    previousItemsInBox.end(), Selection::ToggleIterator(selection.operator->()));
		std::set_difference(previousItemsInBox.begin(), previousItemsInBox.end(), newItemsInBox.begin(),
		    newItemsInBox.end(), Selection::ToggleIterator(selection.operator->()));
		previousItemsInBox = newItemsInBox;
	}
}

// ---- merged from NamedMouseCommandGetName.cpp ----
namespace RBX
{
	template<>
	const Name& Named<MouseCommand, sBoxSelectCommand>::getName() const
	{
		return Name::declare<sBoxSelectCommand>();
	}
}

// ---- merged from FindRayQuery.cpp ----
namespace RBX
{
	template<>
	FilteredSelection<Instance>* ServiceProvider::create<FilteredSelection<Instance> >(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context))
				return provider->create<FilteredSelection<Instance> >();
			context = context->getParent();
		}
		return NULL;
	}

	template<>
	GeometryService* ServiceProvider::create<GeometryService>(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context))
				return provider->create<GeometryService>();
			context = context->getParent();
		}
		return NULL;
	}
}

namespace RBX
{
	MouseCommand* DragTool::onMouseDown(PartInstance* hitPart, const G3D::Vector3& hitWorld,
	    const std::vector<Instance*>& instances, const UIEvent& input, Workspace* workspace,
	    boost::shared_ptr<Instance> decal)
	{
		std::vector<boost::weak_ptr<PartInstance> > parts;
		DragUtilities::instancesToParts(instances, parts);
		if (parts.size() == 1)
			return static_cast<MouseCommand*>(new PartDragTool(hitPart, hitWorld, workspace, decal))
			    ->onMouseDown(input);
		else
			return static_cast<MouseCommand*>(new GroupDragTool(hitPart, hitWorld, parts, workspace))
			    ->onMouseDown(input);
	}
}

namespace RBX
{
	float moveHandleRadius(const G3D::Vector3&, const G3D::Vector3&);

	bool hitMoveHandlesInFrame(const Extents& box, const G3D::CoordinateFrame& frame, const G3D::Ray& ray,
	    G3D::Vector3& result, NormalId& face)
	{
		for (int i = 0; i < 6; ++i)
		{
			G3D::Vector3 center = box.faceCenter(static_cast<NormalId>(i));
			center += normalIdToVector3(static_cast<NormalId>(i)) * 3.f;
			G3D::Vector3 point = frame.pointToWorldSpace(center);
			float radius = moveHandleRadius(ray.origin, point);
			G3D::Vector3 hit;
			bool found = G3D::CollisionDetection::collisionTimeForMovingPointFixedSphere(
			                 ray.origin, ray.direction, G3D::Sphere(point, radius), hit) != G3D::inf();
			if (found)
			{
				face = static_cast<NormalId>(i);
				result = point;
				return true;
			}
		}
		return false;
	}

	bool hitMoveHandles(const Extents& box, const G3D::Ray& ray, G3D::Vector3& point, NormalId& face)
	{
		G3D::CoordinateFrame frame(box.center());
		Extents local = Extents::fromCenterCorner(G3D::Vector3::zero(), box.size() * 0.5f);
		return hitMoveHandlesInFrame(local, frame, ray, point, face);
	}

	// ---- END MoveHandleHit.cpp ----

	float moveHandleRadius(const G3D::Vector3& origin, const G3D::Vector3& point)
	{
		float distance = (origin - point).magnitude();
		float radius = 0.5f;
		if (distance > 0.5f / (3.14f / 180.0f))
			radius = distance * (3.14f / 180.0f);
		return radius;
	}
}

// ---- END MoveHandleRadius.cpp ----

namespace RBX
{
	void UserInputBase::getMovementKeys(MovementKeys& keys) const
	{
		keys.up = keyDown(SDLK_UP);
		keys.down = keyDown(SDLK_DOWN);
		keys.left = keyDown(SDLK_LEFT);
		keys.right = keyDown(SDLK_RIGHT);
		keys.w = keyDown(SDLK_w);
		keys.s = keyDown(SDLK_s);
		keys.a = keyDown(SDLK_a);
		keys.d = keyDown(SDLK_d);
		keys.space = keyDown(SDLK_SPACE);
	}

	void UserInputBase::init(Adorn* adorn)
	{
		setCursorId(adorn, TextureId(ContentId::fromAssets("Textures\\ArrowCursor.png")));
	}

	G3D::ReferenceCountedPointer<TextureProxyBase> UserInputBase::getGameCursor(Adorn* adorn)
	{
		if (!currentCursor.notNull())
		{
			currentCursor = Textures::getTextureProxy(adorn, currentCursorId);
			if (!currentCursor.notNull())
				currentCursor = Textures::getTextureProxy(adorn, ContentId::fromAssets("Textures\\ArrowCursor.png"));
		}
		return currentCursor;
	}

	void UserInputBase::setCursorId(Adorn*, const TextureId& id)
	{
		if (currentCursorId != id)
		{
			currentCursorId = id;
			currentCursor = NULL;
		}
	}

#pragma float_control(precise, off, push)

	void UserInputBase::renderGameCursor(Adorn* adorn)
	{
		G3D::ReferenceCountedPointer<TextureProxyBase> texture = getGameCursor(adorn);
		if (texture.notNull())
		{
			G3D::Rect2D rect = adorn->getTextureSize(texture);
			rect = (rect - rect.center()) + getCursorPosition();
			adorn->setTexture(0, texture);
			adorn->rect2d(rect, G3D::Color4(1, 1, 1, 1));
			adorn->setTexture(0, G3D::ReferenceCountedPointer<TextureProxyBase>());
		}
	}

#pragma float_control(pop)
}

bool RBX::UserInputBase::isMovementKeyDown()
{
	return keyDown(SDLK_w) || keyDown(SDLK_s) || keyDown(SDLK_a) || keyDown(SDLK_d) || keyDown(SDLK_UP) ||
	       keyDown(SDLK_DOWN) || keyDown(SDLK_LEFT) || keyDown(SDLK_RIGHT);
}

namespace RBX
{
	bool UserInputBase::ctrlKeyDown() const
	{
		return keyDown(SDLK_RCTRL) || keyDown(SDLK_LCTRL);
	}
}

typedef char NativeUserInputBaseSize[sizeof(RBX::UserInputBase) == 0x28 ? 1 : -1];

namespace RBX
{
	UserInputBase::UserInputBase() : currentCursor(NULL) {}

	UserInputBase::~UserInputBase() {}
}

namespace RBX
{
	PartTool::PartTool(Workspace* workspace) : MouseCommand(workspace) {}

	void PartTool::onMouseHover(const RBX::UIEvent& input)
	{
		partInstance = RBX::shared_from<RBX::PartInstance>(getPart(input, NULL));
	}

	void PartTool::render3dAdorn(Adorn* adorn)
	{
		if (partInstance)
			partInstance->render3dSelect(adorn, SELECT_NORMAL);
	}
}

// ---- merged from ServiceProviderClassIndexFind.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "v8datamodel/Decal.h"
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

			if (!input->keyDown(SDLK_RSHIFT) && !input->keyDown(SDLK_LSHIFT) && !input->keyDown(SDLK_RCTRL) &&
			    !input->keyDown(SDLK_LCTRL))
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
					ServiceClient<FilteredSelection<Instance> > instanceSelection(workspace);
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

	template<class Class>
	size_t ServiceProvider::doGetClassIndex()
	{
		static size_t index = newIndex();
		return index;
	}

	template<class Class>
	void ServiceProvider::callDoGetClassIndex()
	{
		doGetClassIndex<Class>();
	}

	template<class Class>
	size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class>
	Class* ServiceProvider::find() const
	{
		size_t index = getClassIndex<Class>();
		if (index + 1 > serviceArray.size())
			serviceArray.resize(index + 1);
		else
		{
			Class* service = static_cast<Class*>(serviceArray[index].get());
			if (service)
				return service;
		}
		if (true)
			return NULL;
		boost::shared_ptr<Instance> item;
		if (!item)
			return NULL;
		serviceArray[index] = item;
		return static_cast<Class*>(item.get());
	}

	// 00617340
	template<class Class>
	Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (!service)
		{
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

namespace RBX
{
	template FilteredSelection<Instance>* ServiceProvider::find<FilteredSelection<Instance> >() const;
	template FilteredSelection<Instance>* ServiceProvider::create<FilteredSelection<Instance> >() const;
}
