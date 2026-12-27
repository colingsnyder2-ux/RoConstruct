// HumanoidState.cpp
// Humanoid state machine: transitions, floor and ladder detection, altitude and debug drawing.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/PartInstance.h"
#include "humanoid/Humanoid2008.h"
#include "Network/Players.h"
#include "v8datamodel/GeometryService.h" // getPartsTouchingExtents 0062db60 (00644a30)
#include "AppDraw/Draw.h"                // Draw::selectionBox(const Part&, Adorn*, const Color4&) 00676e00
#include "AppDraw/DrawAdorn.h"           // DrawAdorn::cylinder 006773f0 (findClimbable 00644c80)
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#define NATIVE_PRIMITIVE_NATIVE_BODY
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
// The state factories 00643660 / 00643280 construct every leaf state (constructors out of line in their own units).
#include "humanoid/HumanoidStates2.h"
#define NATIVE_SIMJOB_PENDING // RunningNoPhysics / StrafingNoPhysics (humanoid/HumanoidStates3.h, v8world/SimJob.h)
#include "humanoid/HumanoidStates3.h"
#include "v8world/ContactManager2008.h" // onFloorStep 006444f0: intersectingOthers 0060d630 (engine-world header)
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/GameSettings.h"
#include "Replicator.h"

namespace RBX
{
	namespace HUMAN
	{
		// 00643e00: setJump 005dc270(false), setStrafe 005dc230(false) (bit 4 of +0x1e8), setLimbFlag(false).
		HumanoidState::HumanoidState(Humanoid* humanoid)
		    : humanoid(humanoid),
		      value0c(0.0f),
		      flag10(false),
		      flag11(false),
		      speed38(0.0f),
		      speed3c(0.0f)
		{
			humanoid->setJump(false);
			humanoid->setStrafe(false);
			setLimbFlag(false);
		}

		// 006435c0
		HumanoidState::~HumanoidState()
		{
			setLimbFlag(false);
		}

		// 00793d50 (identical-code-folded getter)
		Humanoid* HumanoidState::getHumanoid() const
		{
			return humanoid;
		}

		// 00643d30
		Primitive* HumanoidState::getFloorPrimitive() const
		{
			PartInstance* part = floorPart.get();
			return part ? part->getPrimitive() : NULL;
		}

		// 00643330
		bool HumanoidState::speedSettled() const
		{
			return (speed38 < speed3c * 0.5f) || (speed38 > speed3c * 2.0f);
		}

		// Returns the walk velocity from the humanoid's walk direction, remembering the previous speed.
		// 00643b60
		G3D::Vector3 HumanoidState::computeWalkVelocity()
		{
			G3D::Vector3 velocity = humanoid->updateWalkDirection() * 16.0f;
			speed3c = speed38;
			speed38 = velocity.length();
			return velocity;
		}

		// 00643bc0 (Primitive::setCanSleep 005e75e0 stores the inverted flag at +0xab)
		void HumanoidState::setLegsFlag(bool value)
		{
			if (humanoid->getLeftLegPrimitive())
			{
				Humanoid* owner = humanoid;
				bool disabled = !value;
				owner->getLeftLegPrimitive()->setCanSleep(disabled);
			}
			if (humanoid->getRightLegPrimitive())
			{
				Humanoid* owner = humanoid;
				bool disabled = !value;
				owner->getRightLegPrimitive()->setCanSleep(disabled);
			}
		}

		// 00643c20 (Primitive::setCanSleep 005e75e0 stores the inverted flag at +0xab)
		void HumanoidState::setArmsFlag(bool value)
		{
			if (humanoid->getLeftArmPrimitive())
			{
				Humanoid* owner = humanoid;
				bool disabled = !value;
				owner->getLeftArmPrimitive()->setCanSleep(disabled);
			}
			if (humanoid->getRightArmPrimitive())
			{
				Humanoid* owner = humanoid;
				bool disabled = !value;
				owner->getRightArmPrimitive()->setCanSleep(disabled);
			}
		}

		// 00643c80 (Primitive::setCanSleep 005e75e0 stores the inverted flag at +0xab)
		void HumanoidState::setTorsoHeadFlag(bool value)
		{
			if (humanoid->getTorsoPrimitive())
			{
				Humanoid* owner = humanoid;
				bool disabled = !value;
				owner->getTorsoPrimitive()->setCanSleep(disabled);
			}
			if (humanoid->getHeadPrimitive())
			{
				Humanoid* owner = humanoid;
				bool disabled = !value;
				owner->getHeadPrimitive()->setCanSleep(disabled);
			}
		}

		// Casts a ray into the world and returns the part it hits, if any.
		// 00643f10
		boost::shared_ptr<PartInstance> HumanoidState::floorPartFromRay(const G3D::Ray& ray, float maxDistance)
		{
			float distance;
			Primitive* hit = humanoid->getWorld()->getContactManager().getHitLegacy(
			    ray, NULL, this, floorTouchInWorld, distance, maxDistance);
			boost::shared_ptr<PartInstance> result;
			if (hit)
				result = shared_from(PartInstance::fromPrimitive(hit));
			return result;
		}

		// Returns true if the torso or head is intersecting anything outside the character.
		// 006444f0
		bool HumanoidState::onFloorStep()
		{
			if (World* world = humanoid->getWorld())
			{
				std::vector<Primitive*> primitives;
				humanoid->getPrimitives(primitives);
				std::set<Primitive*> ignore(primitives.begin(), primitives.end());
				if (humanoid->getTorsoPrimitive() &&
				    world->getContactManager().intersectingOthers(humanoid->getTorsoPrimitive(), ignore, 0.0f))
					return true;
				if (humanoid->getHeadPrimitive() &&
				    world->getContactManager().intersectingOthers(humanoid->getHeadPrimitive(), ignore, 0.0f))
					return true;
			}
			return false;
		}

		// Updates limb flags, finds the floor and its motion, and checks for climbables before a step.
		// 006451c0
		void HumanoidState::preStep(float dt)
		{
			PartInstance* oldFloor = floorPart.get();
			floorFound = false;
			floorPart.reset();
			floorTouchInWorld = G3D::Vector3::inf();
			value0c -= dt;

			setArmsFlag(query3());
			setLegsFlag(query4());
			setTorsoHeadFlag(query5());

			if (transitionTable[getStateType()][10] != 13 || transitionTable[getStateType()][11] != 13)
			{
				findFloor();
				if (floorPart)
				{
					humanoid->getWorld()->ticklePrimitive(floorPart->getPrimitive(), 0);
					if (oldFloor == floorPart.get())
					{
						previous = current;
						current = getFloorPrimitive()->getCoordinateFrame();
					}
					else
					{
						previous = getFloorPrimitive()->getCoordinateFrame();
						current = getFloorPrimitive()->getCoordinateFrame();
					}
				}
			}

			if (transitionTable[getStateType()][8] != 13 || transitionTable[getStateType()][9] != 13)
				floorFound = findClimbable(NULL);
		}

		// Creates the humanoid state object that matches the given state type.
		// 00643660
		HumanoidState* HumanoidState::create(int stateType, Humanoid* humanoid)
		{
			switch (stateType)
			{
			case 0:
				return new FallingDown(humanoid); // 0xa0, 00666e30
			case 1:
				return new GettingUp(humanoid); // 0xa8, 00667e20
			case 2:
				return new Jumping(humanoid); // 0xa8, 00667c40
			case 3:
				return new Freefall(humanoid); // 0xc0, 00667810
			case 4:
				return new Flying(humanoid); // 0xa8, 006674b0
			case 5:
				return new Landed(humanoid); // 0xcc, 00643550
			case 6:
				return new Running(humanoid); // 0xcc, 00666ac0
			case 7:
				return new RunningNoPhysics(humanoid); // 0x114, 00667370
			case 8:
				return new StrafingNoPhysics(humanoid); // 0x114, 00667210
			case 9:
				return new Climbing(humanoid); // 0xcc, 006435a0
			case 10:
				return new Seated(humanoid); // 0xa0, 00667010
			case 11:
				return new Dead(humanoid); // 0xa0, 00666d30
			default:
				return new Running(humanoid); // 0xcc, 00666ac0
			}
		}

		// 00643280
		HumanoidState* HumanoidState::createDefault(Humanoid* humanoid)
		{
			return new Running(humanoid);
		}

		// True when the torso has tilted far from upright.
		bool HumanoidState::tipped() const
		{
			if (getRatio() < 0.85f)
				return true;
			return false;
		}

		// True when the torso is close to upright.
		bool HumanoidState::upright() const
		{
			if (getRatio() > 0.9f)
				return true;
			return false;
		}
	}
}

bool RBX::HUMAN::HumanoidState::hasCharacterPart() const
{
	return RBX::Humanoid::getCharacterFromHumanoid(humanoid)->findFirstDescendantOfType<RBX::BodyMover>() != NULL;
}

namespace RBX
{
	namespace HUMAN
	{
		// Walks the transition table, switching to each new state whose event condition holds.
		void HumanoidState::transition(std::auto_ptr<HumanoidState>& state, float dt)
		{
			int current = state->getStateType();
			for (int i = 0; i < 17; ++i)
			{
				int next;
				if (GameSettings::singleton().funnyPhysics)
					next = 7;
				else
				{
					next = transitionTable[current][i];
					if (next == 13)
						continue;
				}
				if (next != current && state->canTransition(i))
				{
					Humanoid* owner = state->humanoid;
					state.reset();
					HumanoidState* created = create(next, owner);
					state.reset(created);
					created->preStep(dt);
					return;
				}
			}
		}

		// Runs one tick: pre-step, state transitions, then the current state's step.
		void HumanoidState::stepState(std::auto_ptr<HumanoidState>& state, float dt, Controller* controller)
		{
			state->preStep(dt);
			transition(state, dt);
			state->onStep(dt, controller);
		}

		// Returns the floor part's velocity at the contact point, scaled by world throttle.
		Velocity HumanoidState::getFloorVelocity(float dt)
		{
			PartInstance* part = floorPart.get();
			Primitive* prim = part ? part->getPrimitive() : NULL;
			if (prim)
			{
				World* world = humanoid->getWorld();
				Velocity v = prim->getBody()->getPV().velocityAtPoint(floorTouchInWorld);
				float t = world->throttlePercentage;
				v.linear *= t;
				v.rotational *= t;
				return v;
			}
			return Velocity::zero();
		}

		// Sets the throttle flag on the bodies of the head, torso and limbs.
		void HumanoidState::setLimbFlag(bool value)
		{
			if (!humanoid)
				return;
			if (humanoid->getHead())
				humanoid->getHead()->getPrimitive()->getBody()->setCanThrottle(value);
			if (humanoid->getTorso())
				humanoid->getTorso()->getPrimitive()->getBody()->setCanThrottle(value);
			if (humanoid->getRightArm())
				humanoid->getRightArm()->getPrimitive()->getBody()->setCanThrottle(value);
			if (humanoid->getLeftArm())
				humanoid->getLeftArm()->getPrimitive()->getBody()->setCanThrottle(value);
			if (humanoid->getRightLeg())
				humanoid->getRightLeg()->getPrimitive()->getBody()->setCanThrottle(value);
			if (humanoid->getLeftLeg())
				humanoid->getLeftLeg()->getPrimitive()->getBody()->setCanThrottle(value);
		}

		// 006439b0 (registry func_006439b0; declared INFERRED in humanoid/HumanoidState.h; callers tipped 00643a30 and
		float HumanoidState::getRatio() const
		{
			if (Body* torso = humanoid->getTorsoBody())
				return torso->getCoordinateFrame().vectorToObjectSpace(G3D::Vector3::unitY()).y;
			return 1.0f;
		}

		// Ray-test filter that skips dragged, sleep-capable and own-assembly primitives.
		HitTestFilter::Result HumanoidState::filterResult(const Primitive* testMe) const
		{
			const Primitive* torso = humanoid->getTorsoPrimitive();
			HitTestFilter::Result result = HitTestFilter::INCLUDE_PRIM;
			if (testMe->getDragging() || testMe->getCanSleep() ||
			    (torso && torso->getAssembly() == testMe->getAssembly()))
				result = HitTestFilter::IGNORE_PRIM;
			return result;
		}

		// Returns the height the torso should sit at above the floor, given torso and leg sizes.
		float HumanoidState::getDesiredAltitude()
		{
			float altitude = floorTouchInWorld.y;
			if (humanoid->getTorsoPrimitive())
				altitude += humanoid->getTorsoPrimitive()->getGeometry()->getGridSize().y * 0.5f;
			if (humanoid->getLeftLegPrimitive())
				return humanoid->getLeftLegPrimitive()->getGeometry()->getGridSize().y + altitude;
			if (humanoid->getRightLegPrimitive())
				return humanoid->getRightLegPrimitive()->getGeometry()->getGridSize().y + altitude;
			return altitude;
		}

		// True if the instance is anywhere below the given ancestor.
		static inline bool donorIsDescendentOf(const Instance* instance, const Instance* ancestor)
		{
			Instance* thisParent = instance->getParent();
			if (ancestor == thisParent)
				return true;
			if (thisParent)
				return thisParent->isDescendentOf(ancestor);
			else
				return false;
		}

		// Checks for touching parts in a box just in front of the torso that could be climbed.
		bool HumanoidState::climbableInFront(Adorn* adorn)
		{
			const G3D::CoordinateFrame& torso = humanoid->getTorsoBody()->getCoordinateFrame();
			GeometryService* geometryService = ServiceProvider::create<GeometryService>(humanoid);
			G3D::Vector3 center = torso.translation + torso.lookVector() * 2.0f * 0.5f;
			Extents extents(center - G3D::Vector3(1.0f, 2.7f, 1.0f), center + G3D::Vector3(1.0f, 0.0f, 1.0f));
			array14.fastClear();
			geometryService->getPartsTouchingExtents(extents, NULL, array14);

			Instance* character = humanoid->getParent();
			int count = array14.size();
			for (int i = 0; i < count; ++i)
			{
				PartInstance* part = array14[i];
				if (!donorIsDescendentOf(part, character))
				{
					if (adorn)
						Draw::selectionBox(part->getPart(), adorn, G3D::Color4(G3D::Color3::red()));
					return true;
				}
			}
			if (adorn)
			{
				adorn->setObjectToWorldMatrix(G3D::CoordinateFrame());
				adorn->box(
				    G3D::AABox(extents.min(), extents.max()), G3D::Color4(1.0f, 0.2f, 0.2f, 0.5f), G3D::Color4::zero());
			}
			return false;
		}

		// Casts rays below the torso to find the floor part and contact point.
		void HumanoidState::findFloor()
		{
			if (!humanoid->getTorsoBody())
				return;
			const G3D::CoordinateFrame& torsoFrame = humanoid->getTorsoPrimitive()->getCoordinateFrame();
			G3D::Vector3 halfSize = humanoid->getTorsoPrimitive()->getGeometry()->getGridSize() * 0.5f;
			float maxDistance = 1.0f;
			float legFactor = floorPart ? 1.5f : 1.1f;
			if (humanoid->getLeftLegPrimitive())
				maxDistance = humanoid->getLeftLegPrimitive()->getGeometry()->getGridSize().y * legFactor + 1.0f;
			else if (humanoid->getRightLegPrimitive())
				maxDistance = humanoid->getRightLegPrimitive()->getGeometry()->getGridSize().y * legFactor + 1.0f;

			G3D::Vector3 bottom = torsoFrame.pointToWorldSpace(G3D::Vector3(0.0f, -halfSize.y, 0.0f));
			G3D::Ray ray = G3D::Ray::fromOriginAndDirection(bottom, -G3D::Vector3::unitY());
			if (floorPart = floorPartFromRay(ray, maxDistance))
				return;

			for (int x = -1; x <= 1; x += 2)
			{
				for (int z = -1; z <= 1; z += 2)
				{
					bottom = torsoFrame.pointToWorldSpace(G3D::Vector3(x * halfSize.x, -halfSize.y, z * halfSize.z));
					ray = G3D::Ray::fromOriginAndDirection(bottom, -G3D::Vector3::unitY());
					if (floorPart = floorPartFromRay(ray, maxDistance))
						return;
				}
			}
		}

		// Casts rays up the front of the torso to decide whether there is a ladder-like surface.
		bool HumanoidState::findClimbable(Adorn* adorn)
		{
			Body* torsoBody = humanoid->getTorsoBody();
			if (!torsoBody || !climbableInFront(adorn))
				return false;

			const G3D::CoordinateFrame& torsoFrame = torsoBody->getCoordinateFrame();
			G3D::Vector3 look = torsoFrame.lookVector();
			GeometryService* geometryService = ServiceProvider::create<GeometryService>(humanoid);
			float bottom = 0.0f;
			float span = 0.0f;
			bool first = true;
			bool inSpan = false;
			G3D::Color3 color = G3D::Color3::orange();
			G3D::Vector3 direction = look * 2.0f;
			for (int i = 1; i < 18; ++i)
			{
				float height = i / 7.0f;
				G3D::Vector3 offset(0.0f, height - 2.7f, 0.0f);
				G3D::Ray ray;
				G3D::Vector3 origin = torsoFrame.translation + offset;
				ray.origin = origin;
				ray.direction = direction;
				G3D::Vector3 hit = geometryService->getHitLocationFilterStairs(humanoid->getParent(), ray);
				if ((hit - origin).length() < 0.7f)
				{
					if (first)
					{
						first = false;
						bottom = height;
						inSpan = true;
						color = G3D::Color3::green();
					}
				}
				else if (inSpan)
				{
					inSpan = false;
					span = height - bottom;
					color = G3D::Color3::red();
				}
				if (adorn)
				{
					G3D::CoordinateFrame frame(G3D::Matrix3::identity(), torsoFrame.translation);
					adorn->setObjectToWorldMatrix(frame);
					G3D::Ray drawRay = G3D::Ray::fromOriginAndDirection(origin - torsoFrame.translation, hit - origin);
					adorn->ray(drawRay, G3D::Color4(color, 1.0f), 1.0f);
				}
			}

			if (bottom < 2.45f && span > 0.0f && span < 2.45f)
			{
				if (adorn)
					DrawAdorn::cylinder(adorn,
					    G3D::CoordinateFrame(torsoFrame.translation + G3D::Vector3(0.0f, 5.0f, 0.0f)), 1, 0.2f, 1.0f,
					    G3D::Color3::purple());
				return true;
			}
			return false;
		}

		// Debug drawing of the floor part, contact point and climb tests.
		void HumanoidState::render3dAdorn(Adorn* adorn)
		{
			if (flag10 && Network::Players::backendProcessing(humanoid, true))
			{
				findClimbable(adorn);
				if (floorPart)
				{
					Draw::selectionBox(floorPart->getPart(), adorn, G3D::Color4(G3D::Color3::white(), 1.0f));
					DrawAdorn::cylinder(adorn, G3D::CoordinateFrame(floorTouchInWorld), 1, 0.2f, 1.0f, G3D::Color3::white());
				}

				if (humanoid->getHead())
				{
					adorn->drawFont2D(getName().toString(), G3D::Vector2(100.0f, 100.0f), 48.0f, G3D::Color4(G3D::Color3::white(), 1.0f),
					    G3D::Color4(G3D::Color3::black(), 1.0f), Adorn::XALIGN_LEFT, Adorn::YALIGN_BOTTOM, Adorn::PROPORTIONAL_SPACING);
				}
			}
		}

	// Evaluates whether the condition for a given transition event is currently true.
	bool HumanoidState::canTransition(int event)
	{
		switch (event)
		{
		case 0:
			return humanoid->imDead;
		case 1:
			return humanoid->getJump();
		case 4:
			return humanoid->getSit();
		case 5:
			return !humanoid->getSit();
		case 6:
			return tipped();
		case 7:
			return upright();
		case 8:
			return floorFound;
		case 9:
			return !floorFound;
		case 2:
			return humanoid->getStrafe();
		case 3:
			return !humanoid->getStrafe();
		case 11:
			return floorPart.get() != NULL;
		case 10:
			return floorPart.get() == NULL;
		case 12:
			return onFloorStep();
		case 13:
			return !onFloorStep();
		case 15:
			return value0c <= 0.0f;
		case 14:
			return flag11;
		case 16:
			return hasCharacterPart();
		default:
			return false;
		}
	}
}
}
