// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/MegaDragger.h"
#include "tool/AxisMoveTool.h"
#include "tool/AxisMoveGrid.h"
#include "StandardVerbs.h"
#include "v8datamodel/Selection.h"
#include "tool/Dragger.h"
#include "tool/DragUtilities.h"
#include "AppDraw/DrawAdorn.h"
#include "tool/ModelTools.h"
#include "util/Sound.h"
#include "tool/ResizeTool.h"
#include "tool/ShootTools.h"
#include "tool/DecalTool.h"
#include "tool/SurfaceTools.h"
#include "tool/FlatTool.h"

namespace RBX
{
	extern char sAxisMoveTool[];

	bool hitMoveHandles(const Extents&, const G3D::Ray&, G3D::Vector3&, NormalId&);
	void recordCameraHistory(const char*, const Instance*);

	AxisMoveTool::AxisMoveTool(Workspace* w)
	    : Named<ArrowToolBase, sAxisMoveTool>(w),
	      cursor("ArrowCursor"),
	      dragging(false)
	{
	}

	template<>
	MouseCommand* TToolVerb<AxisMoveTool, RunStateVerb>::newMouseCommand()
	{
		return new AxisMoveTool(dataModel->getWorkspace());
	}

	template<>
	const Name& Named<ArrowToolBase, sAxisMoveTool>::getName() const
	{
		return NativeToolName<AxisMoveTool>::get();
	}

	inline void __cdecl collectPart(boost::shared_ptr<Instance> value, std::vector<Primitive*>* parts)
	{
		DragUtilities::getPrimitives(value.get(), *parts);
	}

	struct AxisBoundsCallback
	{
		void(__cdecl* function)(boost::shared_ptr<Instance>, std::vector<Primitive*>*);
		std::vector<Primitive*>* parts;

		AxisBoundsCallback(
		    void(__cdecl* f)(boost::shared_ptr<Instance>, std::vector<Primitive*>*), std::vector<Primitive*>* p)
		    : function(f),
		      parts(p)
		{
		}

		void operator()(const boost::shared_ptr<Instance>& p) { function(p, parts); }
	};

	inline bool AxisMoveTool::bounds(Extents& out)
	{
		ServiceClient<Selection> selection(workspace);
		std::vector<Primitive*> parts;
		std::for_each(
		    selection->selection->begin(), selection->selection->end(), AxisBoundsCallback(collectPart, &parts));
		if (parts.size() > 0)
		{
			out = Dragger::computeExtents(parts);
			return true;
		}
		return false;
	}

	bool AxisMoveTool::hitHandle(const UIEvent& event, G3D::Vector3& point, NormalId& face)
	{
		Extents box;
		if (bounds(box))
		{
			if (hitMoveHandles(box, getUnitMouseRay(event), point, face))
				return true;
		}
		return false;
	}

	MouseCommand* AxisMoveTool::onMouseDown(const UIEvent& event)
	{
		G3D::Vector3 point;
		NormalId face;
		if (hitHandle(event, point, face))
		{
			mouseDownView = event.mousePosition;
			axis = face % 3;
			dragPoint = Math::toGrid(point, axisMoveGrid());
			dragRay = G3D::Ray::fromOriginAndDirection(dragPoint, normalIdToVector3(face));
			capture();
			return this;
		}
		return ArrowToolBase::onMouseDown(event);
	}

	void AxisMoveTool::onMouseMove(const UIEvent& event)
	{
		if (!dragging && (G3D::Vector2(event.mousePosition) - G3D::Vector2(mouseDownView)).length() > 4.0f)
		{
			ServiceClient<FilteredSelection<PVInstance> > selection(workspace);
			megaDragger.reset(new MegaDragger(0, selection->items(), workspace));
			megaDragger->startDragging();
			megaDragger->alignAndCleanParts();
			dragging = true;
		}
		if (dragging && megaDragger->anyDragPartAlive())
		{
			G3D::Vector3 hit = Math::closestPointOnRay(dragRay, getUnitMouseRay(event));
			hit = Math::toGrid(hit, axisMoveGrid());
			G3D::Vector3 delta = Math::toGrid(hit - dragPoint, axisMoveGrid());
			if (delta != G3D::Vector3::zero())
			{
				megaDragger->continueDragging();
				G3D::Vector3 moved = megaDragger->safeMoveAlongLine(delta);
				if (moved != G3D::Vector3::zero())
					dragPoint = Math::toGrid(dragPoint + moved, axisMoveGrid());
			}
		}
	}

	void AxisMoveTool::render2d(Adorn* adorn)
	{
		Extents box;
		if (bounds(box))
		{
			G3D::CoordinateFrame frame(box.center());
			G3D::Vector3 size = box.size();
			DrawAdorn::handles2d(size, frame, workspace->getGCamera(), adorn, G3D::Color3::orange());
		}
	}

	MouseCommand* AxisMoveTool::isSticky() const
	{
		return new AxisMoveTool(workspace);
	}

	void AxisMoveTool::onMouseIdle(const UIEvent& event)
	{
		ArrowToolBase::onMouseIdle(event);
		if (captured())
			cursor = "DragCursor";
		else
		{
			G3D::Vector3 point;
			NormalId face;
			if (hitHandle(event, point, face))
				cursor = "ResizeCursor";
			else
				cursor = ArrowToolBase::getCursorName();
		}
	}

	ModelTool::ModelTool(Workspace* workspace) : MouseCommand(workspace) {}

	void ModelTool::onMouseHover(const UIEvent& input)
	{
		if (PartInstance* part = getPart(input, NULL))
			target = shared_from(Workspace::findTopInstance(part));
		else
			target.reset();
	}

	void ModelTool::render3dAdorn(Adorn* adorn)
	{
		// Rejected: the dynamic_cast alone (no explicit target test) drops the original's leading null check (49 of 53 B).
		if (target)
			if (IRenderable* renderable = dynamic_cast<IRenderable*>(target.get()))
				renderable->render3dSelect(adorn, SELECT_NORMAL);
	}

	Instance* findUnanchoredPart(Instance* instance)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
			if (!part->getAnchored())
				return part;
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > children = instance->children.read();
		if (children)
		{
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = children->end();
			std::vector<boost::shared_ptr<Instance> >::const_iterator it = children->begin();
			for (; it != end; ++it)
				if (findUnanchoredPart(it->get()))
					return it->get();
		}
		return NULL;
	}

	void applyAnchored(Instance* instance, const bool& value)
	{
		bool local = value;
		if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
			part->setAnchored(local);
		else
		{
			Instance::AnchorAction action = {local};
			instance->applyAnchoredToChildren(action);
		}
	}

	void AnchorTool::onMouseHover(const UIEvent& input)
	{
		boost::shared_ptr<Instance> previous = target;
		ModelTool::onMouseHover(input);
		if (previous != target)
		{
			bool value = target ? findUnanchoredPart(target.get()) == NULL : false;
			anchored = value;
		}
	}

	MouseCommand* AnchorTool::onMouseDown(const UIEvent&)
	{
		if (target && !PartInstance::getLocked(target.get()))
		{
			bool value = findUnanchoredPart(target.get()) != NULL;
			applyAnchored(target.get(), value);
			ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(PING_SOUND);
		}
		return this;
	}

	const std::string AnchorTool::getCursorName() const
	{
		if (target)
		{
			if (anchored)
				return "UnAnchorCursor";
			return "AnchorCursor";
		}
		return "AnchorCursor";
	}

	const std::string LockTool::getCursorName() const
	{
		if (target)
		{
			bool locked = PartInstance::getLocked(target.get());
			if (locked)
				return "UnlockCursor";
			return "LockCursor";
		}
		return "LockCursor";
	}

	MouseCommand* LockTool::onMouseDown(const UIEvent&)
	{
		if (target)
		{
			bool value = PartInstance::getLocked(target.get());
			PartInstance::setLocked(target.get(), !value);
			ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(PING_SOUND);
		}
		return this;
	}

	void recordCameraHistory(const char*, const Instance*);

	MouseCommand* ResizeTool::isSticky() const
	{
		return new ResizeTool(workspace);
	}

	const std::string ResizeTool::getCursorName() const
	{
		return overHandle ? "ResizeCursor" : ArrowToolBase::getCursorName();
	}

	void ResizeTool::onMouseHover(const UIEvent& inputObject)
	{
		findTargetPV(inputObject);
		overHandle = !targetPV.expired();
		ArrowToolBase::onMouseHover(inputObject);
	}

	MouseCommand* ResizeTool::onMouseDown(const UIEvent& inputObject)
	{
		findTargetPV(inputObject);
		if (targetPV.expired())
			return ArrowToolBase::onMouseDown(inputObject);
		down = inputObject.mousePosition;
		moveAxis = 0;
		movePerp = 0;
		overHandle = true;
		capture();
		return this;
	}

	static inline G3D::Vector3 directNormal(NormalId id, const G3D::CoordinateFrame& f)
	{
		const G3D::Matrix3& m = f.rotation;
		int c = id % 3;
		int sign = 1 - (id / 3) * 2;
		return sign * G3D::Vector3(m[0][c], m[1][c], m[2][c]);
	}

	void ResizeTool::onMouseMove(const UIEvent& event)
	{
		if (targetPV.expired())
			return;
		G3D::Vector3 direction = directNormal(localNormalId, targetPV.lock()->getLocation());
		G3D::Ray axis = G3D::Ray::fromOriginAndDirection(hitPointGrid, direction);
		G3D::Ray mouse = getUnitMouseRay(event);
		G3D::Vector3 hit = Math::closestPointOnRay(axis, mouse);
		float dot = (hit - hitPointGrid).dot(axis.direction);
		float delta = dot - moveAxis;
		if (delta > 1.0f)
		{
			int steps = G3D::iRound((float)std::floor(delta));
			moveAxis += steps;
			capturedDrag(steps);
		}
		if (delta < -1.0f)
		{
			int steps = -G3D::iRound((float)std::floor(-delta));
			moveAxis += steps;
			capturedDrag(steps);
		}
	}

	MouseCommand* ShootTool::onMouseDown(const UIEvent& input)
	{
		capture();
		if (!remaining)
			shoot(input);
		return this;
	}

	void ShootTool::onMouseIdle(const UIEvent& input)
	{
		if (remaining > 0)
			--remaining;
		if (captured())
			onMouseMove(input);
	}

	void ShootTool::onMouseMove(const UIEvent& input)
	{
		if (enabled && !remaining)
			shoot(input);
	}

	MouseCommand* ShootTool::onMouseUp(const UIEvent&)
	{
		releaseCapture();
		return this;
	}

	const std::string ShootTool::getCursorName() const
	{
		if (remaining && delay > 10)
			return "GunWaitCursor";
		return "GunCursor";
	}

	MouseCommand* SlingshotTool::isSticky() const
	{
		return new SlingshotTool(workspace);
	}

	void recordCameraHistory(const char*, const Instance*);

	// dd: definition dropped, defined in Fn_00619f00.obj: MouseCommand* SurfaceTool::onMouseDown(const UIEvent& input) {
	void SurfaceTool::onMouseHover(const UIEvent& input)
	{
		PartInstance* part;
		surface = getSurface(input, part, surfaceId);
		partInstance = shared_from(surface ? part : NULL);
	}

	void SurfaceTool::render3dAdorn(Adorn* adorn)
	{
		if (partInstance)
			DrawAdorn::partSurface(partInstance->getPart(), surfaceId, adorn, G3D::Color4(G3D::Color3::orange(), 1.0f));
	}

	void recordCameraHistory(const char*, const Instance*);

	MouseCommand* DecalTool::onMouseDown(const UIEvent&)
	{
		releaseCapture();
		recordCameraHistory(getName().c_str(), workspace);
		return NULL;
	}

	void DecalTool::onMouseMove(const UIEvent& event)
	{
		PartInstance* part;
		int surfaceId;
		Surface* surface = getSurface(event, part, surfaceId);
		if (part && decal && surface && !part->getPartLocked())
		{
			decal->setParent(part);
			decal->setFace(surface->getNormalId());
		}
		else if (decal)
		{
			decal->setParent(NULL);
		}
	}

	MouseCommand* DecalTool::onKeyDown(const UIEvent& event)
	{
		if (event.key == SDLK_DELETE || event.key == SDLK_ESCAPE)
		{
			releaseCapture();
			if (decal)
				decal->setParent(NULL);
			return NULL;
		}
		return this;
	}
}

template class RBX::ServiceClient<RBX::FilteredSelection<RBX::PVInstance> >;
template class RBX::ServiceClient<RBX::Selection>;
template class boost::function0<unsigned int, std::allocator<boost::function_base> >;
template class boost::shared_ptr<RBX::FilteredSelection<RBX::PVInstance> >;
template class boost::shared_ptr<RBX::Selection>;
template class boost::shared_ptr<RBX::Workspace>;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Primitive*> >;
template class std::auto_ptr<RBX::MegaDragger>;
template class std::vector<RBX::Primitive*, std::allocator<RBX::Primitive*> >;

namespace RBX
{
	void recordCameraHistory(const char*, const Instance*);

	MouseCommand* AxisMoveTool::onMouseUp(const UIEvent&)
	{
		if (dragging)
		{
			megaDragger->finishDragging();
			megaDragger.release();
			dragging = false;
			recordCameraHistory(getName().c_str(), workspace);
		}
		releaseCapture();
		return NULL;
	}

	void recordCameraHistory(const char*, const Instance*);

	MouseCommand* SurfaceTool::onMouseDown(const UIEvent& input)
	{
		onMouseHover(input);
		if (surface)
		{
			applyToSurface(surface);
			ServiceProvider::create<Soundscape::SoundService>(reinterpret_cast<Instance*>(workspace))
			    ->playSound(PING_SOUND);
			recordCameraHistory(cursor.c_str(), reinterpret_cast<Instance*>(workspace));
			workspace->getDataState().setDirty(true);
		}
		return NULL;
	}
}

namespace RBX
{
#define RBX_SURFACE_CURSOR(Class, Cursor) \
const std::string Class::getCursorName() const { return Cursor; } \
MouseCommand* Class::isSticky() const { return new Class(workspace); }

RBX_SURFACE_CURSOR(GlueTool, "GlueCursor")
void GlueTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->flat(); surface->setSurfaceType(GLUE); surface->getPartInstance()->join(); ServiceProvider::create<Soundscape::SoundService>(reinterpret_cast<Instance*>(workspace))->playSound(PING_SOUND); }
RBX_SURFACE_CURSOR(WeldTool, "WeldCursor")
void WeldTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->flat(); surface->setSurfaceType(WELD); surface->getPartInstance()->join(); ServiceProvider::create<Soundscape::SoundService>(reinterpret_cast<Instance*>(workspace))->playSound(PING_SOUND); }
RBX_SURFACE_CURSOR(StudsTool, "StudsCursor")
void StudsTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->flat(); surface->setSurfaceType(STUDS); surface->getPartInstance()->join(); ServiceProvider::create<Soundscape::SoundService>(reinterpret_cast<Instance*>(workspace))->playSound(PING_SOUND); }
RBX_SURFACE_CURSOR(InletTool, "InletCursor")
void InletTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->flat(); surface->setSurfaceType(INLET); surface->getPartInstance()->join(); ServiceProvider::create<Soundscape::SoundService>(reinterpret_cast<Instance*>(workspace))->playSound(PING_SOUND); }
RBX_SURFACE_CURSOR(HingeTool, "HingeCursor")
void HingeTool::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->setSurfaceType(ROTATE); surface->setSurfaceInput(Controller::NO_INPUT); surface->setParamA(0.0f); surface->setParamB(0.0f); surface->getPartInstance()->join(); }
#undef RBX_SURFACE_CURSOR

#define RBX_MOTOR_TOOL(Class, Input) \
const std::string Class::getCursorName() const { return "MotorCursor"; } \
MouseCommand* Class::isSticky() const { return NULL; } \
void Class::applyToSurface(Surface* surface) { surface->getPartInstance()->destroyJoints(); surface->setSurfaceType(ROTATE_V); surface->setSurfaceInput(Input); surface->setParamA(-0.1f); surface->setParamB(0.1f); surface->getPartInstance()->join(); }
RBX_MOTOR_TOOL(RightMotorTool, Controller::RIGHT_TRACK_INPUT)
RBX_MOTOR_TOOL(LeftMotorTool, Controller::LEFT_TRACK_INPUT)
RBX_MOTOR_TOOL(OscillateMotorTool, Controller::SIN_INPUT)
#undef RBX_MOTOR_TOOL
}

namespace RBX
{
	char sFlatTool[] = "FlatTool";

	const std::string FlatTool::getCursorName() const
	{
		return "FlatCursor";
	}

	MouseCommand* FlatTool::isSticky() const
	{
		return new FlatTool(workspace);
	}

	void FlatTool::applyToSurface(Surface* surface)
	{
		surface->getPartInstance()->destroyJoints();
		surface->flat();
		surface->getPartInstance()->join();
	}

}
