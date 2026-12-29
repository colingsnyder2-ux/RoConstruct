// ToolsSurface.cpp
// Studio mouse tools: move, resize, surface, decal, lock, anchor, hammer and weapon tools.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/MegaDragger.h"
#include "tool/AxisMoveTool.h"
#include "StandardVerbs.h"
#include "v8datamodel/Selection.h"
#include "tool/Dragger.h"
#include "tool/DragUtilities.h"
#include "AppDraw/DrawAdorn.h"
#include "tool/ModelTools.h"
#include "util/Sound.h"
#include "tool/ResizeTool.h"
#include "tool/ShootTools.h"
#include "util/Units.h"
#include "tool/DecalTool.h"
#include "tool/SurfaceTools.h"
#include "tool/FlatTool.h"
#include "tool/BasicMouseTools.h"
#include "tool/PartDragTool.h"
#include "tool/DragTool.h"
#include "v8datamodel/Explosion.h"
#include "humanoid/Humanoid.h"
#include "CameraHistory.h"
#include "tool/HandleHitTest.h"
#include "v8tree/ServiceFind.h"

namespace RBX
{
	char sDecalTool[] = "DecalTool"; // INFERRED: literal from the RTTI name .?AVDecalTool@RBX@@

	char sLockTool[] = "Lock";

	char sAnchorTool[] = "Anchor";

	SurfaceTool::SurfaceTool(Workspace* workspace) : MouseCommand(workspace), surface(NULL) {}

	bool hitMoveHandles(const Extents&, const G3D::Ray&, G3D::Vector3&, NormalId&);

	template <>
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
		    : function(f), parts(p)
		{
		}

		void operator()(const boost::shared_ptr<Instance>& p)
		{
			function(p, parts);
		}
	};

	// Gets the bounding box of the selected parts, if any.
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

	// Tests whether the mouse ray hits one of the move handles.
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

	ModelTool::ModelTool(Workspace* workspace) : MouseCommand(workspace) {}

	// Targets the top-level model under the mouse.
	void ModelTool::onMouseHover(const UIEvent& input)
	{
		if (PartInstance* part = getPart(input, NULL))
			target = shared_from(Workspace::findTopInstance(part));
		else
			target.reset();
	}

	// Draws the selection outline around the hovered target.
	void ModelTool::render3dAdorn(Adorn* adorn)
	{
		if (target)
			if (IRenderable* renderable = dynamic_cast<IRenderable*>(target.get()))
				renderable->render3dSelect(adorn, SELECT_NORMAL);
	}

	// Finds the first part in an instance tree that is not anchored.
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

	// Sets the anchored flag on a part, or on all parts below a non-part instance.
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

	// Tracks the hovered target and whether all of it is already anchored.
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

	// Toggles anchoring of the target and plays a ping.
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

	// Picks the anchor or unanchor cursor for the target.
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

	// Picks the lock or unlock cursor for the target.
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

	// Toggles the target's lock and plays a ping.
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

	// Finds the selected part whose resize handle is under the mouse.
	void ResizeTool::findTargetPV(const UIEvent& inputObject)
	{
		ServiceClient<Selection> selection(static_cast<Instance*>(workspace));
		std::vector<boost::shared_ptr<Instance> >::const_iterator it;
		for (it = selection->selection->begin(); it != selection->selection->end(); ++it)
		{
			if (PartInstance* part = dynamic_cast<PartInstance*>(it->get()))
			{
				G3D::Ray gridRay(getUnitMouseRay(inputObject));
				if (HandleHitTest::hitTestHandleLocal(
				        part->getExtentsLocal(), part->getLocation(), gridRay, hitPointGrid, localNormalId))
				{
					targetPV = shared_from(part);
					return;
				}
			}
		}
		targetPV.reset();
	}

	MouseCommand* ResizeTool::isSticky() const
	{
		return new ResizeTool(workspace);
	}

	const std::string ResizeTool::getCursorName() const
	{
		return overHandle ? "ResizeCursor" : ArrowToolBase::getCursorName();
	}

	// Notes whether the mouse is over a resize handle.
	void ResizeTool::onMouseHover(const UIEvent& inputObject)
	{
		findTargetPV(inputObject);
		overHandle = !targetPV.expired();
		ArrowToolBase::onMouseHover(inputObject);
	}

	// Starts a resize drag on a handle, otherwise behaves like the arrow tool.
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

	// Returns the world direction of a face of a frame.
	static inline G3D::Vector3 directNormal(NormalId id, const G3D::CoordinateFrame& f)
	{
		const G3D::Matrix3& m = f.rotation;
		int c = id % 3;
		int sign = 1 - (id / 3) * 2;
		return sign * G3D::Vector3(m[0][c], m[1][c], m[2][c]);
	}

	// Turns mouse motion along the handle axis into whole-stud resize steps.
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
			int steps = G3D::iRound(std::floor(delta));
			moveAxis += steps;
			capturedDrag(steps);
		}
		if (delta < -1.0f)
		{
			int steps = -G3D::iRound(std::floor(-delta));
			moveAxis += steps;
			capturedDrag(steps);
		}
	}

	// Captures the mouse and fires if the weapon is ready.
	MouseCommand* ShootTool::onMouseDown(const UIEvent& input)
	{
		capture();
		if (!remaining)
			shoot(input);
		return this;
	}

	// Counts down the reload delay and keeps tracking while the button is held.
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

	// Shows the wait cursor during a long reload, otherwise the gun cursor.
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

	// Tracks the surface and part under the mouse.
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

	// Ends decal placement and records an undo point.
	MouseCommand* DecalTool::onMouseDown(const UIEvent&)
	{
		releaseCapture();
		recordCameraHistory(getName().c_str(), workspace);
		return NULL;
	}

	// Keeps the decal attached to the hovered face, or detaches it when off an unlocked part.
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

	// Delete or Escape cancels decal placement and removes the decal.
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

	// Finishes the drag and records an undo point.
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

	// Applies the tool's surface type to the clicked face, pings and marks the place changed.
	MouseCommand* SurfaceTool::onMouseDown(const UIEvent& input)
	{
		onMouseHover(input);
		if (surface)
		{
			applyToSurface(surface);
			ServiceProvider::create<Soundscape::SoundService>(workspace)
			    ->playSound(PING_SOUND);
			recordCameraHistory(cursor.c_str(), workspace);
			workspace->getDataState().setDirty(true);
		}
		return NULL;
	}

#define RBX_SURFACE_CURSOR(Class, Cursor) \
	const std::string Class::getCursorName() const \
	{ \
		return Cursor; \
	} \
	MouseCommand* Class::isSticky() const \
	{ \
		return new Class(workspace); \
	}

	RBX_SURFACE_CURSOR(GlueTool, "GlueCursor")
	void GlueTool::applyToSurface(Surface* surface)
	{
		surface->getPartInstance()->destroyJoints();
		surface->flat();
		surface->setSurfaceType(GLUE);
		surface->getPartInstance()->join();
		ServiceProvider::create<Soundscape::SoundService>(workspace)
		    ->playSound(PING_SOUND);
	}
	RBX_SURFACE_CURSOR(WeldTool, "WeldCursor")
	void WeldTool::applyToSurface(Surface* surface)
	{
		surface->getPartInstance()->destroyJoints();
		surface->flat();
		surface->setSurfaceType(WELD);
		surface->getPartInstance()->join();
		ServiceProvider::create<Soundscape::SoundService>(workspace)
		    ->playSound(PING_SOUND);
	}
	RBX_SURFACE_CURSOR(StudsTool, "StudsCursor")
	void StudsTool::applyToSurface(Surface* surface)
	{
		surface->getPartInstance()->destroyJoints();
		surface->flat();
		surface->setSurfaceType(STUDS);
		surface->getPartInstance()->join();
		ServiceProvider::create<Soundscape::SoundService>(workspace)
		    ->playSound(PING_SOUND);
	}
	RBX_SURFACE_CURSOR(InletTool, "InletCursor")
	void InletTool::applyToSurface(Surface* surface)
	{
		surface->getPartInstance()->destroyJoints();
		surface->flat();
		surface->setSurfaceType(INLET);
		surface->getPartInstance()->join();
		ServiceProvider::create<Soundscape::SoundService>(workspace)
		    ->playSound(PING_SOUND);
	}
	RBX_SURFACE_CURSOR(HingeTool, "HingeCursor")
	void HingeTool::applyToSurface(Surface* surface)
	{
		surface->getPartInstance()->destroyJoints();
		surface->setSurfaceType(ROTATE);
		surface->setSurfaceInput(Controller::NO_INPUT);
		surface->setParamA(0.0f);
		surface->setParamB(0.0f);
		surface->getPartInstance()->join();
	}

#define RBX_MOTOR_TOOL(Class, Input) \
	const std::string Class::getCursorName() const \
	{ \
		return "MotorCursor"; \
	} \
	MouseCommand* Class::isSticky() const \
	{ \
		return NULL; \
	} \
	void Class::applyToSurface(Surface* surface) \
	{ \
		surface->getPartInstance()->destroyJoints(); \
		surface->setSurfaceType(ROTATE_V); \
		surface->setSurfaceInput(Input); \
		surface->setParamA(-0.1f); \
		surface->setParamB(0.1f); \
		surface->getPartInstance()->join(); \
	}
	RBX_MOTOR_TOOL(RightMotorTool, Controller::RIGHT_TRACK_INPUT)
	RBX_MOTOR_TOOL(LeftMotorTool, Controller::LEFT_TRACK_INPUT)
	RBX_MOTOR_TOOL(OscillateMotorTool, Controller::SIN_INPUT)

	char sFlatTool[] = "FlatTool";

	const std::string FlatTool::getCursorName() const
	{
		return "FlatCursor";
	}

	MouseCommand* FlatTool::isSticky() const
	{
		return new FlatTool(workspace);
	}

	// Breaks the part's joints, makes the face smooth and rejoins it.
	void FlatTool::applyToSurface(Surface* surface)
	{
		surface->getPartInstance()->destroyJoints();
		surface->flat();
		surface->getPartInstance()->join();
	}

	char sCloneTool[] = "Clone";

	CloneTool::CloneTool(Workspace* workspace) : Named<MouseCommand, sCloneTool>(workspace) {}

	MouseCommand* CloneTool::isSticky() const
	{
		return new CloneTool(workspace);
	}

	void CloneTool::onMouseIdle(const UIEvent& input)
	{
		partInstance = shared_from(getUnlockedPartByLocalCharacter(input));
	}

	// Picks the clone cursor depending on whether a part is under the mouse.
	const std::string CloneTool::getCursorName() const
	{
		if (partInstance)
			return "CloneOverCursor";
		return "CloneCursor";
	}

	// Clones the clicked part into the workspace and starts dragging the copy.
	MouseCommand* CloneTool::onMouseDown(const UIEvent& input)
	{
		if (partInstance)
		{
			partInstance->getCoordinateFrame();
			boost::shared_ptr<PartInstance> part = boost::shared_polymorphic_downcast<PartInstance>(partInstance->clone());
			std::vector<boost::shared_ptr<Instance> > instances;
			instances.push_back(part);
			workspace->insertInstances(instances, workspace, INSERT_TO_TREE, SUPPRESS_PROMPTS);
			ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(PING_SOUND);
			return (new PartDragTool(
			            part.get(), part->getCoordinateFrame().translation, workspace, boost::shared_ptr<Instance>()))
			    ->onMouseDown(input);
		}
		return NULL;
	}

	char sGrabTool[] = "Grab";

	GrabTool::GrabTool(Workspace* workspace) : Named<MouseCommand, sGrabTool>(workspace), cursor("ArrowCursor") {}

	GrabTool::~GrabTool() {}

	void GrabTool::onMouseIdle(const UIEvent& input)
	{
		onMouseHover(input);
	}

	// Picks the grab cursor based on whether the character can drag the hovered part.
	void GrabTool::onMouseHover(const UIEvent& input)
	{
		PartInstance* part = getUnlockedPartByLocalCharacter(input);
		if (!part)
			cursor = "ArrowFarCursor";
		else if (part->getPartLocked())
			cursor = "ArrowCursor";
		else
			cursor = "DragCursor";
	}

	// Starts dragging an unlocked part the local character clicked.
	MouseCommand* GrabTool::onMouseDown(const UIEvent& input)
	{
		G3D::Vector3 point;
		PartInstance* part = getUnlockedPartByLocalCharacter(input, point);
		if (part)
		{
			std::vector<Instance*> dragInstances;
			dragInstances.push_back(getTopSelectable3d(part));
			return DragTool::onMouseDown(part, point, dragInstances, input, workspace, boost::shared_ptr<Instance>());
		}
		return NULL;
	}

	MouseCommand* GrabTool::isSticky() const
	{
		return new GrabTool(workspace);
	}

	char sHammerTool[] = "Hammer";

	void HammerTool::onMouseIdle(const UIEvent& input)
	{
		partInstance = shared_from(getUnlockedPartByLocalCharacter(input));
	}

	void HammerTool::render3dAdorn(Adorn* adorn)
	{
		if (partInstance)
			partInstance->render3dSelect(adorn, SELECT_LIMIT);
	}

	const std::string HammerTool::getCursorName() const
	{
		return partInstance ? "HammerOverCursor" : "HammerCursor";
	}

	MouseCommand* HammerTool::isSticky() const
	{
		return new HammerTool(workspace);
	}

	// Destroys the clicked part with a harmless explosion and a bomb sound.
	MouseCommand* HammerTool::onMouseDown(const UIEvent&)
	{
		if (partInstance)
		{
			boost::shared_ptr<Explosion> explosion = Creatable<Instance>::create<Explosion>();
			Explosion::propPosition.setValue(explosion.get(), partInstance->getCoordinateFrame().translation);
			Explosion::propBlastPressure.setValue(explosion.get(), 0.0f);
			explosion->setParent(workspace);
			partInstance->setParent(NULL);
			ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(BOMB_SOUND);
		}
		return NULL;
	}

	char sLaserTool[] = "Laser";

	const std::string LaserTool::getCursorName() const
	{
		return "GunCursor";
	}

	MouseCommand* LaserTool::isSticky() const
	{
		return new LaserTool(workspace);
	}

	// Draws the red laser line for a few frames after a shot.
	void LaserTool::render3dAdorn(Adorn* adorn)
	{
		if (frames > 0)
		{
			--frames;
			adorn->setObjectToWorldMatrix(G3D::CoordinateFrame());
			G3D::Color4 color(G3D::Color3::red(), 1.0f);
			adorn->lineSegment(G3D::LineSegment::fromTwoPoints(origin, target), color, 5.0f);
		}
	}

	// Fires a laser from the head and explodes what it hits.
	MouseCommand* LaserTool::onMouseDown(const UIEvent& input)
	{
		PartInstance* head = Humanoid::getLocalHeadFromContext(workspace);
		if (head)
		{
			origin = head->getCoordinateFrame().translation;
			G3D::Vector3 hit(0, 0, 0);
			PartInstance* part = getPart(input, NULL, hit);
			if (part)
			{
				boost::shared_ptr<Explosion> explosion = Creatable<Instance>::create<Explosion>();
				Explosion::propPosition.setValue(explosion.get(), hit);
				Explosion::propBlastPressure.setValue(explosion.get(), 0.0f);
				explosion->setParent(workspace);
				if (!part->getPartLocked())
					part->remove();
				ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(SNAP_SOUND);
			}
			frames = 4;
		}
		return this;
	}

	// Resizes the target part by the dragged amount and rejoins it.
	void ResizeTool::capturedDrag(int axisDelta)
	{
		if (!targetPV.expired())
		{
			PartInstance* part = static_cast<PartInstance*>(targetPV.lock().get());
			part->destroyJoints();
			if (part->resize(localNormalId, axisDelta))
				ServiceProvider::create<Soundscape::SoundService>(static_cast<Instance*>(workspace))
				    ->playSound(CLICK_SOUND);
			part->join();
		}
	}

	char sResizeTool[] = "Resize";

	ResizeTool::ResizeTool(Workspace* w)
	    : Named<ArrowToolBase, sResizeTool>(w), overHandle(false), moveAxis(0), movePerp(0)
	{
	}

	// Releases the resize drag and records an undo point.
	MouseCommand* ResizeTool::onMouseUp(const UIEvent&)
	{
		if (captured())
		{
			releaseCapture();
			if (!targetPV.expired())
			{
				recordCameraHistory(getName().c_str(), workspace);
				workspace->getDataState().setDirty(true);
			}
		}
		return NULL;
	}

	// Draws resize handles on each selected part.
	void ResizeTool::render3dAdorn(Adorn* adorn)
	{
		ServiceClient<Selection> selection(static_cast<Instance*>(workspace));
		std::vector<boost::shared_ptr<Instance> >::const_iterator it;
		for (it = selection->selection->begin(); it != selection->selection->end(); ++it)
		{
			if (PartInstance* part = dynamic_cast<PartInstance*>(it->get()))
			{
				DrawAdorn::handles3d(part->getPartSizeXml(), part->getCoordinateFrame(), adorn, HANDLE_RESIZE,
				    workspace->getGCamera().getCoordinateFrame().translation);
			}
		}
	}

	// Launches a copy of the projectile from the local head toward the mouse.
	void ShootTool::shoot(const UIEvent& input)
	{
		remaining = delay;
		PartInstance* head = Humanoid::getLocalHeadFromContext(workspace);
		if (head)
		{
			if (!projectile)
				projectile = createProjectile();
			boost::shared_ptr<PartInstance> part =
			    boost::shared_polymorphic_downcast<PartInstance>(projectile->clone());
			part->setParent(workspace);
			part->getPrimitive()->setPV(launch(input, head->getCoordinateFrame()));
			ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(
			    static_cast<SoundType>(getShootSound()));
		}
	}

	char sSlingshotTool[] = "Slingshot";

	ShootTool::ShootTool(Workspace* w, bool enabled, int delay)
	    : MouseCommand(w), enabled(enabled), delay(delay), remaining(0)
	{
	}

	char sRocketTool[] = "Rocket";

	MouseCommand* RocketTool::isSticky() const
	{
		return new RocketTool(workspace);
	}

	float __cdecl ballisticAngle(float, float, float, float);

	// Computes the rocket's starting frame, just ahead of the shooter toward the target.
	PV RocketTool::launch(const UIEvent& event, const G3D::CoordinateFrame& frame)
	{
		G3D::Vector3 hit;
		G3D::Vector3 forward = getPart(event, NULL, hit) ? (hit - frame.translation).direction() : frame.lookVector();
		G3D::CoordinateFrame result;
		result.lookAt(forward);
		G3D::Vector3 position;
		position = forward;
		position *= 5.0f;
		position += frame.translation;
		result.translation = position;
		return PV(result, Velocity::zero());
	}

	// Computes the pellet's starting position and velocity, arcing it to reach the target.
	PV SlingshotTool::launch(const UIEvent& event, const G3D::CoordinateFrame& frame)
	{
		float unused1 = 0, unused2 = 0;
		G3D::Vector3 hit;
		PartInstance* part = getPart(event, NULL, hit);
		G3D::Vector3 direction = part ? (hit - frame.translation).direction() : frame.lookVector();
		G3D::Vector3 position = frame.translation + direction * 3.0f;
		if (!part)
		{
			G3D::CoordinateFrame launchFrame(position);
			return PV(launchFrame, Velocity(direction * 85.0f, G3D::Vector3::zero()));
		}
		else
		{
			G3D::Vector3 delta = hit;
			delta -= position;
			float height = delta.y;
			delta.y = 0;
			float distance = delta.unitize(0.000001f);
			float angle =
			    ballisticAngle(85.0f, distance, height, Units::kmsAccelerationToRbx(Constants::getKmsGravity()).y);
			delta.y = sinf(angle);
			float c = cosf(angle);
			delta.x *= c;
			delta.z *= c;
			G3D::CoordinateFrame launchFrame(position);
			return PV(launchFrame, Velocity(delta * 85.0f, G3D::Vector3::zero()));
		}
	}

	int SlingshotTool::getShootSound()
	{
		return RUBBERBAND_SOUND;
	}

	int RocketTool::getShootSound()
	{
		return PING_SOUND;
	}

	// Loads the rocket model used as the projectile.
	boost::shared_ptr<PartInstance> RocketTool::createProjectile()
	{
		std::vector<boost::shared_ptr<Instance> > result;
		ServiceProvider::create<ContentProvider>(workspace)->load(ContentId::fromAssets("Fonts\\Rocket.rbxm"), result);
		return boost::shared_polymorphic_downcast<PartInstance>(result.front());
	}

	// Loads the slingshot pellet model used as the projectile.
	boost::shared_ptr<PartInstance> SlingshotTool::createProjectile()
	{
		std::vector<boost::shared_ptr<Instance> > result;
		ServiceProvider::create<ContentProvider>(workspace)->load(
		    ContentId::fromAssets("Fonts\\SlingshotPellet.rbxm"), result);
		return boost::shared_polymorphic_downcast<PartInstance>(result.front());
	}

	// Turns the clicked surface's normal into the model's front direction.
	void ModelSetFrontTool::applyToSurface(Surface* surface)
	{
		PartInstance* part = surface->getPartInstance();
		if (ModelInstance* model = dynamic_cast<ModelInstance*>(part->getTopLevelPVParent()))
			model->setFrontAndTop(Math::getWorldNormal(surface->getNormalId(), part->getCoordinateFrame()));
	}
}

#include "v8datamodel/ClickDetector.h"
#include "tool/NullTool.h"
#include "v8datamodel/UserController.h"
#include "Network/Players.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	char sNewNullTool[] = "NewNullTool";

	NewNullTool::NewNullTool(Workspace* workspace) : Base(workspace), cursor("ArrowCursor"), hasWaypoint(false) {}

	NewNullTool::~NewNullTool() {}

	MouseCommand* NewNullTool::onMouseUp(const UIEvent&)
	{
		releaseCapture();
		return this;
	}

	// True when the local character's head is fully invisible, as in first person.
	bool NewNullTool::isLocalHeadHidden() const
	{
		ModelInstance* character = Network::Players::findLocalCharacter(workspace);
		if (character)
		{
			Humanoid* humanoid = Humanoid::modelIsCharacter(character);
			if (humanoid)
			{
				PartInstance* head = humanoid->getHead();
				if (head && head->getAlphaModifier() == 0.0f)
					return true;
			}
		}
		return false;
	}

	// Shows the drag cursor over clickable parts and picks another cursor otherwise.
	void NewNullTool::onMouseIdle(const UIEvent& event)
	{
		PartInstance* part = getPartByLocalCharacter(event, waypoint);
		bool clickable = ClickDetector::isClickable(part, distanceFromCharacter(waypoint), false);
		if (part)
		{
			if (clickable)
			{
				cursor = "DragCursor";
				return;
			}
			if (characterCanReach(waypoint) && !isLocalHeadHidden())
			{
				cursor = "ArrowCursor";
				return;
			}
		}
		cursor = "ArrowFarCursor";
	}

	// Updates the cursor and the walk waypoint under the hovering mouse.
	void NewNullTool::onMouseHover(const UIEvent& event)
	{
		PartInstance* part = getPartByLocalCharacter(event, waypoint);
		bool clickable = ClickDetector::isClickable(part, distanceFromCharacter(waypoint), false);
		if (part)
		{
			if (clickable)
			{
				cursor = "DragCursor";
				hasWaypoint = false;
				return;
			}
			if (characterCanReach(waypoint) && !isLocalHeadHidden())
			{
				cursor = "ArrowCursor";
				hasWaypoint = true;
				return;
			}
		}
		cursor = "ArrowFarCursor";
		hasWaypoint = false;
	}

	// Handles a click on a click detector or walks the character toward a reachable point.
	MouseCommand* NewNullTool::onMouseDown(const UIEvent& event)
	{
		G3D::Vector3 point;
		PartInstance* part = getPartByLocalCharacter(event, point);
		if (ClickDetector::isClickable(part, distanceFromCharacter(point), true))
			return this;
		if (part && characterCanReach(point) && !isLocalHeadHidden())
		{
			ModelInstance* character = Network::Players::findLocalCharacter(workspace);
			if (character && !character->contains(part))
			{
				if (Humanoid* humanoid = Humanoid::modelIsCharacter(character))
					humanoid->moveTo(point, part);
			}
		}
		return this;
	}

	// Draws the walk waypoint while no movement keys are held.
	void NewNullTool::render3dAdorn(Adorn* adorn)
	{
		if (hasWaypoint)
		{
			ControllerService* service = ServiceProvider::find<ControllerService>(workspace);
			if (service)
			{
				MovementKeys keys;
				service->getHardwareDevice()->getMovementKeys(keys);
				if (!keys.any())
					Humanoid::renderWaypoint(adorn, waypoint);
			}
		}
	}

	template<>
	const Name& Named<MouseCommand, sNewNullTool>::name()
	{
		static const Name& value = Name::declare(sNewNullTool, -1);
		return value;
	}

	template<>
	const Name& Named<MouseCommand, sNewNullTool>::getName() const
	{
		return Name::declare<sNewNullTool>();
	}

	char sNullTool[] = "NullTool";

	NullTool::NullTool(Workspace* workspace) : Named<MouseCommand, sNullTool>(workspace) {}

	NullTool::~NullTool() {}

	const std::string NullTool::getCursorName() const
	{
		return "ArrowFarCursor";
	}

	MouseCommand* NullTool::isSticky() const
	{
		return new NullTool(workspace);
	}

	MouseCommand* NullTool::onMouseUp(const UIEvent&)
	{
		releaseCapture();
		return this;
	}

	template<>
	const Name& Named<MouseCommand, sNullTool>::getName() const
	{
		return NativeToolName<NullTool>::get();
	}
}

#include "tool/RunDragger.h"
#include "v8datamodel/Filters.h"
#include "v8datamodel/MouseCommand.h"
#include "v8world/ContactManager.h"
#include "v8world/Contact.h"

namespace RBX
{
	// Sets the snap surface to the face of the snap part closest to the hit point.
	void RunDragger::SnapInfo::updateSurfaceFromHit()
	{
		G3D::Vector3 hitInSnap = snap->getCoordinateFrame().pointToObjectSpace(hitWorld);
		Extents snapExtents = snap->getExtentsLocal();

		surface = snapExtents.closestFace(hitInSnap);
	}

	void RunDragger::SnapInfo::updateHitFromSurface(const G3D::Ray& mouseRay)
	{
		Extents snapExtents = snap->getExtentsLocal();
		const G3D::CoordinateFrame& cframe = snap->getCoordinateFrame();

		G3D::Ray rayInSnap = cframe.toObjectSpace(mouseRay);
		G3D::Plane plane = snapExtents.getPlane(surface);
		G3D::Vector3 hitInSnap;

		if (Math::intersectRayPlane(rayInSnap, plane, hitInSnap))
		{
			hitWorld = cframe.pointToWorldSpace(hitInSnap);
		}
		else
		{
			RBXASSERT(0);
			Math::intersectRayPlane(rayInSnap, plane, hitInSnap);
		}

		static G3D::Ray debugRay = rayInSnap;
		static G3D::Plane debugPlane = plane;
	}

	// Returns how far the hit point lies outside the snap part's box.
	float RunDragger::SnapInfo::hitOutsideExtents()
	{
		Extents snapExtents = snap->getExtentsLocal();
		G3D::Vector3 hitInSnap = snap->getCoordinateFrame().pointToObjectSpace(hitWorld);
		G3D::Vector3 clipInSnap = hitInSnap.clamp(snapExtents.min(), snapExtents.max());

		return (hitInSnap - clipInSnap).magnitude();
	}

	RunDragger::RunDragger() : workspace(NULL), drag(NULL) {}

	RunDragger::~RunDragger() {}

	// Returns true if the two primitives have a contact and their faces are adjacent.
	bool RunDragger::adjacent(Primitive* p0, Primitive* p1)
	{
		for (Contact* current = p0->getFirstContact(); current != NULL; current = p0->getNextContact(current))
		{
			if (current->otherPrimitive(p0) == p1)
				return current->computeIsAdjacent(0.01f);
		}

		return false;
	}

	bool RunDragger::tooCloseToCamera()
	{
		return (drag->getCoordinateFrame().pointToWorldSpace(dragPointLocal) - mouseRay.origin).magnitude() < 6.0f;
	}

	// Turns the part 90 degrees about the vertical axis.
	void RunDragger::rotatePart(PartInstance* part)
	{
		RBXASSERT(part);

		G3D::CoordinateFrame rotated = part->getCoordinateFrame();
		Math::rotateMatrixAboutY90(rotated.rotation, 1);

		part->setCoordinateFrame(rotated);
	}

	// Builds snap info for the face of a primitive that the mouse ray meets.
	RunDragger::SnapInfo RunDragger::createSnapSurface(Primitive* snap, G3D::Array<NormalId>* ignore)
	{
		RBXASSERT(snap);

		SnapInfo answer;
		answer.snap = snap;

		Extents snapExtents = snap->getExtentsLocal();
		const G3D::CoordinateFrame& cframe = snap->getCoordinateFrame();
		G3D::Ray rayInSnap = cframe.toObjectSpace(mouseRay);

		float bestDistance = 0.0f;
		bool found = false;

		for (int i = 0; i < NORM_UNDEFINED; i++)
		{
			NormalId id = (NormalId)i;

			if (!ignore || ignore->find(id) == ignore->end())
			{
				G3D::Plane plane = snapExtents.getPlane(id);
				if (plane.halfSpaceContainsFinite(rayInSnap.origin))
				{
					G3D::Vector3 hitInSnap;
					if (Math::intersectRayPlane(rayInSnap, plane, hitInSnap))
					{
						G3D::Vector3 hitWorld = cframe.pointToWorldSpace(hitInSnap);
						float distance = (mouseRay.origin - hitWorld).magnitude();
						if (distance > bestDistance)
						{
							bestDistance = distance;
							answer.surface = id;
							found = true;
							answer.hitWorld = hitWorld;
						}
					}
				}
			}
		}

		return found ? answer : SnapInfo();
	}

	bool RunDragger::notTried(Primitive* check, const G3D::Array<Primitive*>& tried)
	{
		RBXASSERT(check != drag);
		return check && tried.find(check) == tried.end();
	}

	// Finds the closest untried contacting primitive passing the proximity test and returns its snap info.
	RunDragger::SnapInfo RunDragger::bestProximatePart(
	    const G3D::Array<Primitive*>& triedSnap, bool (Contact::*proximityTest)(float))
	{
		SnapInfo answer;

		for (Contact* current = drag->getFirstContact(); current != NULL; current = drag->getNextContact(current))
		{
			if ((current->*proximityTest)(0.01f))
			{
				Primitive* otherPrimitive = current->otherPrimitive(drag);
				if (notTried(otherPrimitive, triedSnap))
				{
					SnapInfo testInfo = createSnapSurface(otherPrimitive, NULL);
					if (testInfo.snap && testInfo.hitOutsideExtents() < 1e+10)
						answer = testInfo;
				}
			}
		}

		return answer;
	}

	// Resets a standard part's rotation if its top face is not pointing up.
	void RunDragger::turnUpright(PartInstance* part)
	{
		RBXASSERT(part);

		if (part->getSurfaces().isStandardPart())
		{
			G3D::CoordinateFrame dragCoord = part->getCoordinateFrame();
			if (Math::getClosestObjectNormalId(G3D::Vector3::unitY(), dragCoord.rotation) != NORM_Y)
			{
				dragCoord.rotation = G3D::Matrix3::identity();
				part->setCoordinateFrame(dragCoord);
			}
		}
	}

	// Tilts the part 90 degrees about the axis closest to the camera's right vector.
	void RunDragger::tiltPart(PartInstance* part, const G3D::CoordinateFrame& camera)
	{
		RBXASSERT(part);

		G3D::CoordinateFrame dragCoord = part->getCoordinateFrame();
		G3D::Vector3 axis =
		    Math::getWorldNormal(Math::getClosestObjectNormalId(camera.rightVector(), dragCoord.rotation), dragCoord);
		G3D::Matrix3 tiltM = G3D::Matrix3::fromAxisAngle(axis, G3D::halfPi());

		dragCoord.rotation = tiltM * dragCoord.rotation;
		part->setCoordinateFrame(dragCoord);
	}

	// Returns snap info for the untried part under the mouse, optionally requiring it to be adjacent.
	RunDragger::SnapInfo RunDragger::rayHitsPart(const G3D::Array<Primitive*>& triedSnap, bool forceAdjacent)
	{
		SnapInfo answer;
		PartByLocalCharacter filter(workspace);

		if (PartInstance* mousePart = MouseCommand::getMousePart(
		        mouseRay, workspace->getWorld()->getContactManager(), drag, &filter, answer.hitWorld, 2048.0f))
		{
			answer.snap = mousePart->getPrimitive();
			if (notTried(answer.snap, triedSnap) && (!forceAdjacent || adjacent(answer.snap, drag)))
			{
				answer.updateSurfaceFromHit();
				return answer;
			}
		}

		return SnapInfo();
	}

	// Returns true if the mouse is over a different part nearer than the current snap point.
	bool RunDragger::rayHitsCloserPart()
	{
		G3D::Array<Primitive*> ignoreNone;
		SnapInfo answer = rayHitsPart(ignoreNone, false);

		if (answer.snap && answer.snap != snapInfo.snap)
		{
			if ((answer.hitWorld - mouseRay.origin).magnitude() < (snapInfo.hitWorld - mouseRay.origin).magnitude())
				return true;
		}

		return false;
	}

	// Moves the dragged part vertically out of any parts it overlaps.
	void RunDragger::findSafeY()
	{
		if (workspace->getWorld()->getContactManager().intersectingOthers(drag, 0.01f))
		{
			PartInstance* part = PartInstance::fromPrimitive(drag);
			G3D::Array<Primitive*> dragged;
			dragged.push_back(part->getPrimitive());

			G3D::Vector3 moved =
			    Dragger::safeMoveNoDrop(dragged, G3D::Vector3::zero(), workspace->getWorld()->getContactManager());
			RBXASSERT(moved.x == 0.0f);
			RBXASSERT(moved.y != 0.0f);

			G3D::CoordinateFrame movedFrame = drag->getCoordinateFrame();
			movedFrame.translation += moved;

			dragPart.lock()->setCoordinateFrame(movedFrame);
		}
	}

	// Restores the old placement and lifts the part clear of collisions when nothing can be snapped to.
	void RunDragger::findNoSnapPosition(const G3D::CoordinateFrame& original)
	{
		dragPart.lock()->setCoordinateFrame(original);
		findSafeY();

		RBXASSERT(!workspace->getWorld()->getContactManager().intersectingOthers(drag, 0.01f));
	}

	inline bool RunDragger::colliding()
	{
		return workspace->getWorld()->getContactManager().intersectingOthers(drag, 0.01f);
	}

	// Picks a snap target: the part under the mouse first, then adjacent, then colliding parts.
	RunDragger::SnapInfo RunDragger::findSnap(const G3D::Array<Primitive*>& triedSnap)
	{
		SnapInfo answer;

		answer = rayHitsPart(triedSnap, true);
		if (answer.snap)
			return answer;

		answer = bestProximatePart(triedSnap, &Contact::computeIsAdjacent);
		if (answer.snap)
			return answer;

		answer = bestProximatePart(triedSnap, &Contact::computeIsColliding);
		if (answer.snap)
			return answer;

		answer = rayHitsPart(triedSnap, false);
		if (answer.snap)
			return answer;

		return SnapInfo();
	}

	// Refreshes the raw snap primitive from the weak part pointer, clearing it if the part is gone.
	void RunDragger::smartPtrHackPre()
	{
		boost::shared_ptr<PartInstance> part = snapPart.lock();
		if (PartInstance::nonNullInWorkspace(part))
			snapInfo.snap = part->getPrimitive();
		else
			snapInfo.snap = NULL;
	}

	// Saves the current snap primitive back into a weak part pointer.
	void RunDragger::smartPtrHackPost()
	{
		if (snapInfo.snap)
			snapPart = shared_from(PartInstance::fromPrimitive(snapInfo.snap));
		else
			snapPart.reset();
	}

	// Starts dragging a part, recording the grab point, stopping its motion and turning it upright.
	void RunDragger::init(Workspace* workspace, boost::weak_ptr<PartInstance> part, const G3D::Vector3& hitPoint)
	{
		this->workspace = workspace;
		dragPart = part;
		drag = part.lock()->getPrimitive();
		dragPointLocal = drag->getCoordinateFrame().pointToObjectSpace(hitPoint);
		drag->setVelocity(Velocity::zero());
		snapInfo = SnapInfo();
		turnUpright(dragPart.lock().get());
	}

	bool RunDragger::fallOffPart(bool& changed)
	{
		G3D::Array<NormalId> tried;
		while (snapInfo.snap)
		{
			Face snapFace = snapInfo.snap->getFaceInWorld(snapInfo.surface);
			Face dragFace = drag->getFaceInWorld(dragSurface);
			if (Face::hasOverlap(snapFace, dragFace, -0.01f))
				break;
			tried.append(snapInfo.surface);
			snapInfo = createSnapSurface(snapInfo.snap, &tried);
			if (!snapInfo.snap)
				break;
			changed = moveDragPart();
		}
		return snapInfo.snap == NULL;
	}

	// Moves the dragged part along the mouse ray, trying snap targets until one fits.
	bool RunDragger::snap(const G3D::Ray& ray)
	{
		smartPtrHackPre();
		mouseRay = ray;
		G3D::CoordinateFrame original = drag->getCoordinateFrame();
		G3D::Array<Primitive*> tried;

		if (snapInfo.snap)
			snapInfo.updateHitFromSurface(mouseRay);
		else
			snapInfo = findSnap(tried);

		while (snapInfo.snap)
		{
			if (!notTried(snapInfo.snap, tried))
				break;
			tried.append(snapInfo.snap);
			bool moved = moveDragPart();
			if (fallOffPart(moved) || colliding() || rayHitsCloserPart() || tooCloseToCamera())
			{
				snapInfo = findSnap(tried);
			}
			else
			{
				smartPtrHackPost();
				return moved;
			}
		}

		findNoSnapPosition(original);
		smartPtrHackPost();
		return false;
	}

	// Aligns the dragged face to the snap face on the integer grid and reports whether it fits.
	bool RunDragger::snapDragPart()
	{
		Face snapFace = snapInfo.snap->getFaceInWorld(snapInfo.surface);
		Face dragFace = drag->getFaceInWorld(dragSurface);
		G3D::Vector3 snapCorner = snapFace[0];
		G3D::Vector3 dragCorner = dragFace[0];
		G3D::CoordinateFrame snapCoord(snapInfo.snap->getCoordinateFrame().rotation, snapCorner);
		G3D::Vector3 dragInSnap = snapCoord.pointToObjectSpace(dragCorner);
		G3D::Vector3 snapped = Math::iRoundVector3(dragInSnap);
		G3D::Vector3 offset = snapCoord.pointToWorldSpace(snapped) - dragCorner;
		G3D::CoordinateFrame newCoord = drag->getCoordinateFrame();
		newCoord.translation += offset;
		dragPart.lock()->setCoordinateFrame(newCoord);
		if (snapped != snapInfo.lastDragSnap)
		{
			snapInfo.lastDragSnap = snapped;
			return true;
		}
		return false;
	}

	// Aligns the part to the snap surface and moves it to follow the mouse along that face.
	bool RunDragger::moveDragPart()
	{
		const G3D::CoordinateFrame& snapCoord = snapInfo.snap->getCoordinateFrame();
		G3D::Vector3 snapNormal = Math::getWorldNormal(snapInfo.surface, snapCoord);
		G3D::Matrix3 dragRotation = drag->getCoordinateFrame().rotation;
		G3D::Matrix3 aligned = Math::alignAxesClosest(dragRotation, snapCoord.rotation);
		G3D::Matrix3 relative = dragRotation.transpose() * aligned;
		G3D::Matrix3 rotation = snapCoord.rotation * relative.transpose();
		Math::orthonormalizeIfNecessary(rotation);
		G3D::CoordinateFrame dragCoord(rotation, drag->getCoordinateFrame().translation);
		drag->setCoordinateFrame(dragCoord);
		dragSurface = Math::getClosestObjectNormalId(-snapNormal, rotation);
		G3D::Ray dragRay =
		    G3D::Ray::fromOriginAndDirection(dragCoord.pointToWorldSpace(dragPointLocal), mouseRay.direction);
		G3D::Ray rayInDrag = dragCoord.toObjectSpace(dragRay);
		Extents dragExtents = drag->getExtentsLocal();
		G3D::Plane plane = dragExtents.getPlane(dragSurface);
		Math::intersectRayPlane(rayInDrag, plane, dragHitLocal);
		G3D::Vector3 clipped = dragHitLocal.clamp(dragExtents.min() * 100.0f, dragExtents.max() * 100.0f);
		dragCoord.translation = (dragCoord.translation - dragCoord.pointToWorldSpace(clipped)) + snapInfo.hitWorld;
		dragPart.lock()->setCoordinateFrame(dragCoord);
		return snapDragPart();
	}
}

#include "v8datamodel/RootInstance.h"

namespace RBX
{
	MegaDragger::MegaDragger(
	    PartInstance* mousePartPtr, const std::vector<PVInstance*>& pvInstances, RootInstance* rootInstance)
	    : mousePart(shared_from(mousePartPtr)),
	      dragParts(),
	      joined(true),
	      rootInstance(rootInstance),
	      contactManager(rootInstance->getWorld()->getContactManager())
	{
		DragUtilities::pvsToParts(pvInstances, dragParts);
	}

	MegaDragger::MegaDragger(PartInstance* mousePartPtr, const std::vector<boost::weak_ptr<PartInstance> >& partArray,
	    RootInstance* rootInstance)
	    : mousePart(shared_from(mousePartPtr)),
	      dragParts(partArray),
	      joined(true),
	      rootInstance(rootInstance),
	      contactManager(rootInstance->getWorld()->getContactManager())
	{
	}

	// Finishes the drag by rejoining the parts if that has not already happened.
	MegaDragger::~MegaDragger()
	{
		if (!joined)
		{
			DragUtilities::joinAndStopDragging(dragParts);
		}
	}

	// Unjoins the parts for dragging and makes the camera ignore the part under the mouse.
	void MegaDragger::startDragging()
	{
		DragUtilities::unJoinAndSetDragging(dragParts);

		if (PartInstance::nonNullInWorkspace(mousePart.lock()))
		{
			rootInstance->setCameraIgnoreParts(mousePart.lock().get());
		}
		joined = false;
	}

	void MegaDragger::continueDragging()
	{
		DragUtilities::unJoinAndSetDragging(dragParts);
	}

	// Rejoins the parts, restores the camera and sets the insert point above what was dragged.
	void MegaDragger::finishDragging()
	{
		rootInstance->clearCameraIgnoreParts();
		DragUtilities::joinAndStopDragging(dragParts);
		if (DragUtilities::anyPartAlive(dragParts))
		{
			rootInstance->setInsertPoint(DragUtilities::computeExtents(dragParts).topCenter());
		}
		joined = true;
	}

	// Returns the point the mouse ray hits on another object or the ground, ignoring the dragged parts.
	G3D::Vector3 MegaDragger::hitObjectOrPlane(const UIEvent& uiEvent)
	{
		G3D::Vector3 result;
		G3D::Array<Primitive*> primitives;
		DragUtilities::partsToPrimitives(dragParts, primitives);
		DragUtilities::hitObjectOrPlane(
		    contactManager, MouseCommand::getUnitMouseRay(uiEvent, rootInstance), &primitives, result);
		return result;
	}

	// Snaps the dragged parts to the grid if the part under the mouse is not aligned.
	void MegaDragger::alignAndCleanParts()
	{
		if (PartInstance::nonNullInWorkspace(mousePart.lock()))
		{
			PartInstance* part = mousePart.lock().get();

			if (!part->aligned())
			{
				G3D::CoordinateFrame snap = part->worldSnapLocation();
				G3D::CoordinateFrame snapToGrid = Math::snapToGrid(snap, Dragger::dragSnap());
				DragUtilities::move(dragParts, snap, snapToGrid);
			}
		}
		DragUtilities::clean(dragParts);
	}

	// Returns the collision-safe version of a move that lets the dragged parts drop.
	G3D::Vector3 MegaDragger::safeMoveYDrop(const G3D::Vector3& tryDrag)
	{
		G3D::Array<Primitive*> primitives;
		DragUtilities::partsToPrimitives(dragParts, primitives);

		G3D::Vector3 result = Dragger::safeMoveYDrop(primitives, tryDrag, contactManager);
		return result;
	}

	// Returns the collision-safe version of a move without dropping the dragged parts.
	G3D::Vector3 MegaDragger::safeMoveNoDrop(const G3D::Vector3& tryDrag)
	{
		G3D::Array<Primitive*> primitives;
		DragUtilities::partsToPrimitives(dragParts, primitives);

		G3D::Vector3 result = Dragger::safeMoveNoDrop(primitives, tryDrag, contactManager);
		return result;
	}

	// Rotates the dragged parts without letting them end up inside other geometry.
	void MegaDragger::safeRotate(const G3D::Matrix3& rotMatrix)
	{
		G3D::Array<Primitive*> primitives;
		DragUtilities::partsToPrimitives(dragParts, primitives);

		Dragger::safeRotate(primitives, rotMatrix, contactManager);
	}

	bool MegaDragger::mousePartAlive()
	{
		return PartInstance::nonNullInWorkspace(mousePart.lock());
	}

	bool MegaDragger::anyDragPartAlive()
	{
		return DragUtilities::anyPartAlive(dragParts);
	}

	// Moves the dragged parts along a line as far as is safe and returns the movement made.
	G3D::Vector3 MegaDragger::safeMoveAlongLine(const G3D::Vector3& delta)
	{
		G3D::Array<Primitive*> primitives;
		DragUtilities::partsToPrimitives(dragParts, primitives);
		if (primitives.size() > 0)
		{
			G3D::Vector3 result = Dragger::safeMoveAlongLine(primitives, delta, contactManager);
			return result;
		}
		return G3D::Vector3::zero();
	}
}
