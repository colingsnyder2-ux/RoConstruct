// BROWSER DEVIATION: read-only access to real 2008 world primitives for
// experimental solver adapters. This does not change or step the game world.
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8world/Primitive.h"
#include "v8world/Joints2008.h"
#include "v8world/World.h"
#include "v8datamodel/Workspace.h"
#include "world2008_snapshot.h"
#include "world2008_jolt.h"
#include "world2008_bullet.h"
#include "pgs2016_backend.h"
#include <algorithm>
#include <array>
#include <map>
#include <set>
#include "solver_mode.h"
#include "v8kernel/Constants.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/BodyMovers.h"
#include <cmath>
#include <cstddef>
#include <cstring>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "humanoid/HumanoidStates2.h"
#include "Network/Players.h"   // MP write-back ownership (clientIsPresent / findLocalCharacter)
#include "v8datamodel/ModelInstance.h"

extern "C" bool rbxBrowserAssemblyAnchored(const void* assembly);

namespace {
void copy3(float out[3], const G3D::Vector3& value) {
    out[0] = value.x; out[1] = value.y; out[2] = value.z;
}
// Jolt/Bullet RotateV drive. RotateVJoint::stepWorld 00645d00 advances
// channelValue radians per UI step (1/30 s), so target spin = channel * 30
// rad/s (body 1 relative to body 0 about jointCoord0.z, as in the PGS rows).
// Encoded in the Motor fields so the adapters' servo, speed =
// clamp((desired - current) * 4, +-maxVelocity), yields exactly the target;
// channel 0 -> speed 0 with the motor enabled (holds, like the kernel).
struct RotateVDrivePeek : RBX::RotateJoint {
    static float channel(RBX::RotateJoint* j) { return (j->*(&RotateVDrivePeek::getChannelValue))(0); }
};
void fill_rotatev_drive(RBX::Joint* joint, RcWorld2008Joint& dst) {
    float target = RotateVDrivePeek::channel(static_cast<RBX::RotateJoint*>(joint)) * 30.0f;
    if (!std::isfinite(target)) target = 0.f;
    target = std::max(-200.f, std::min(200.f, target));
    dst.motor_enabled = 1;
    dst.motor_current_angle = 0.f;
    dst.motor_desired_angle = target * 0.25f;
    dst.motor_max_velocity = target != 0.f ? std::fabs(target) : 1.f;
}
}

// Reflection property read by registered name (layout-independent; the
// donor/native header layouts disagree with the linked runtime classes).
template<typename T>
bool read_mover_prop(const RBX::Instance* inst, const RBX::Name& name, T& out) {
    auto it = inst->findProperty(name);
    if (it == inst->properties_end()) return false;
    // NOTE: ConstIterator::operator* is broken in this header profile
    // (constructs non-const Property from a const instance); go through the
    // descriptor directly.
    const auto* typed = dynamic_cast<const RBX::Reflection::TypedPropertyDescriptor<T>*>(&it.getDescriptor());
    if (!typed) return false;
    out = typed->getValue(inst);
    return true;
}
template<typename T>
bool read_mover_prop(const RBX::Instance* inst, const char* name, T& out) {
    return read_mover_prop(inst, RBX::Name::lookup(name), out);
}
// Per-tick call sites: Name::lookup(const char*) builds a std::string and
// searches the dictionary on every call; names are interned, so resolve once.
#define RC_CACHED_NAME(literal) ([]() -> const RBX::Name& { static const RBX::Name& n = RBX::Name::lookup(literal); return n; }())

namespace {
int snapshot_core(RBX::World* world, RcWorld2008Primitive* out, uint32_t capacity, uint32_t* count,
                  bool light = false, const std::vector<RBX::Primitive*>* only = nullptr,
                  bool poses = true) {
    if (!world || !count || (capacity && !out)) return 0;
    const G3D::Array<RBX::Primitive*>& primitives = world->getPrimitives();
    *count = static_cast<uint32_t>(only ? only->size() : primitives.size());
    if (!capacity) return 1;
    if (capacity < *count) return 0;
    for (uint32_t i = 0; i < *count; ++i) {
        RBX::Primitive* primitive = only ? (*only)[i] : primitives[static_cast<int>(i)];
        if (!primitive || !primitive->getBody() || !primitive->getGeometry()) return 0;
        RBX::Body* body = primitive->getBody();
        RBX::Assembly* assembly = primitive->getAssembly();
        RcWorld2008Primitive& dst = out[i];
        dst.primitive_id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(primitive));
        dst.assembly_id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(assembly));
        // getPrimitiveType() is not linked in the browser; its geometry's
        // existing virtual method provides the same 2008 type value.
        dst.geometry_type = static_cast<uint32_t>(primitive->getGeometry()->getGeometryType());
        // Per-primitive anchor, NOT assembly-anchored: a part with
        // Anchor=false jointed to an anchored base (e.g. a Motor arm) is
        // still movable in 2008 (motor/rotate joints drive it), so adapters
        // must decide static-ness per primitive. Parts welded into an
        // anchored assembly stay put through their fixed joints instead.
        dst.anchored = primitive->getAnchor();
        // The script-facing Part.CanCollide is the inverse of the 2008
        // primitive's +0xab flag (named canSleep in the recovered header),
        // additionally disabled while dragging. +0xac is a separate runtime
        // collision flag and does not reflect a script-set CanCollide value.
        dst.can_collide = !primitive->getDragging() && !primitive->getCanSleep();
        // A lone part also has an internal joint with a null opposite
        // primitive. Count only links to another actual part.
        // (Skipped in light mode: resync/PGS consumers don't use it.)
        dst.joint_count = 0;
        if (!light) {
            for (int j = 0; j < primitive->getNumJoints2(); ++j) {
                RBX::Joint* joint = primitive->getJoint(j);
                if (joint && joint->otherPrimitive(primitive)) ++dst.joint_count;
            }
        }
        copy3(dst.size, primitive->getGridSize());
        // Cylinder parts share the Ball geometry in 2008; distinguish them by
        // Part.Shape (PartType: Ball=0, Block=1, Cylinder=2) and store the
        // script size as (diameterY, heightX, diameterZ) for adapters.
        if (dst.geometry_type == 1) {
            if (RBX::PartInstance* part = dynamic_cast<RBX::PartInstance*>(primitive->getOwner())) {
                if (static_cast<int>(part->getPartType()) == 2) {
                    G3D::Vector3 sz;
                    if (read_mover_prop(part, RC_CACHED_NAME("size"), sz) && sz.x > 0 && sz.y > 0 && sz.z > 0) {
                        dst.geometry_type = 4;
                        dst.size[0] = sz.y; dst.size[1] = sz.x; dst.size[2] = sz.z;
                    }
                }
            }
        }
        dst.friction = primitive->getFriction();
        dst.elasticity = primitive->getElasticity();
        // poses=false (topology signature, which hashes none of the rest):
        // getCoordinateFrame runs updatePV on every welded child.
        if (!poses) continue;
        const G3D::CoordinateFrame& frame = primitive->getCoordinateFrame();
        copy3(dst.position, frame.translation);
        for (int row = 0; row < 3; ++row)
            for (int col = 0; col < 3; ++col) dst.rotation[row * 3 + col] = frame.rotation[row][col];
        const RBX::Velocity& velocity = body->getVelocity();
        copy3(dst.linear_velocity, velocity.linear);
        copy3(dst.angular_velocity, velocity.rotational);
        dst.mass = !dst.anchored ? body->getMass() : 0.f;
    }
    return 1;
}
}

extern "C" int rc_world2008_snapshot(uintptr_t id, RcWorld2008Primitive* out,
                                    uint32_t capacity, uint32_t* count) {
    RBX::Workspace* workspace = dynamic_cast<RBX::Workspace*>(reinterpret_cast<RBX::Instance*>(id));
    return workspace && workspace->getWorld()
        ? snapshot_core(workspace->getWorld(), out, capacity, count) : 0;
}

extern "C" int rc_world2008_snapshot_world(uintptr_t id, RcWorld2008Primitive* out,
                                           uint32_t capacity, uint32_t* count) {
    return snapshot_core(reinterpret_cast<RBX::World*>(id), out, capacity, count);
}

namespace {
int joints_core(RBX::World* world, RcWorld2008Joint* out, uint32_t capacity, uint32_t* count,
                bool frames = true) {
    if (!world || !count || (capacity && !out)) return 0;
    const G3D::Array<RBX::Primitive*>& primitives = world->getPrimitives();
    uint32_t total = 0;
    for (int i = 0; i < primitives.size(); ++i) {
        RBX::Primitive* primitive = primitives[i];
        if (!primitive) return 0;
        for (int j = 0; j < primitive->getNumJoints2(); ++j) {
            RBX::Joint* joint = primitive->getJoint(j);
            if (!joint || joint->getPrimitive(0) == nullptr || joint->getPrimitive(1) == nullptr) continue;
            // Both ends list the joint; take it from primitive 0 (a hash set
            // of 7k joints here was several % of a Bullet frame).
            if (joint->getPrimitive(0) != primitive) continue;
            if (total < capacity) {
                RcWorld2008Joint& dst = out[total];
                dst.joint_id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(joint));
                dst.primitive_a = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(joint->getPrimitive(0)));
                dst.primitive_b = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(joint->getPrimitive(1)));
                dst.type = static_cast<uint32_t>(joint->getJointType());
                // World hinge pivot/axis from jointCoord0 (RotateJoint::putInKernel).
                // (frames=false: the signature ignores them; 7k matrix products.)
                if (frames) {
                    const G3D::CoordinateFrame world0 = joint->getPrimitive(0)->getCoordinateFrame() * joint->getJointCoord(0);
                    copy3(dst.hinge_pivot, world0.translation);
                    copy3(dst.hinge_axis, world0.rotation.getColumn(2));
                }
                dst.motor_desired_angle = dst.motor_max_velocity = dst.motor_current_angle = 0.f;
                dst.motor_enabled = 0;
                if (dst.type == RBX::Joint::MOTOR_JOINT) {
                    RBX::MotorJoint* motor = static_cast<RBX::MotorJoint*>(joint);
                    dst.motor_enabled = 1;
                    dst.motor_desired_angle = motor->desiredAngle;
                    dst.motor_max_velocity = motor->maxVelocity;
                    dst.motor_current_angle = motor->getCurrentAngle();
                } else if (dst.type == RBX::Joint::ROTATE_V_JOINT) {
                    fill_rotatev_drive(joint, dst);
                }
            }
            ++total;
        }
    }
    *count = total;
    return !capacity || capacity >= total;
}
}

namespace {
// One Motor/RotateV joint's live drive values (joint type already checked).
void fill_motor_joint(RBX::Joint* joint, RcWorld2008Joint& dst) {
    const int jtype = joint->getJointType();
    std::memset(&dst, 0, sizeof(dst));
    dst.joint_id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(joint));
    dst.primitive_a = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(joint->getPrimitive(0)));
    dst.primitive_b = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(joint->getPrimitive(1)));
    dst.type = static_cast<uint32_t>(jtype);
    if (jtype == RBX::Joint::ROTATE_V_JOINT) {
        fill_rotatev_drive(joint, dst);
    } else {
        RBX::MotorJoint* motor = static_cast<RBX::MotorJoint*>(joint);
        dst.motor_enabled = 1;
        dst.motor_desired_angle = motor->desiredAngle;
        dst.motor_max_velocity = motor->maxVelocity;
        dst.motor_current_angle = motor->getCurrentAngle();
    }
}
int motor_joints_core(RBX::World* world, RcWorld2008Joint* out, uint32_t capacity, uint32_t* count) {
    if (!world || !count || (capacity && !out)) return 0;
    const G3D::Array<RBX::Primitive*>& primitives = world->getPrimitives();
    uint32_t total = 0;
    static std::unordered_set<RBX::Joint*> processed;   // per tick; reused buckets
    processed.clear();
    for (int i = 0; i < primitives.size(); ++i) {
        RBX::Primitive* primitive = primitives[i];
        if (!primitive) continue;
        for (int j = 0; j < primitive->getNumJoints2(); ++j) {
            RBX::Joint* joint = primitive->getJoint(j);
            if (!joint || joint->getPrimitive(0) == nullptr || joint->getPrimitive(1) == nullptr) continue;
            const int jtype = joint->getJointType();
            if (jtype != RBX::Joint::MOTOR_JOINT && jtype != RBX::Joint::ROTATE_V_JOINT) continue;
            if (joint->getPrimitive(0) != primitive && joint->getPrimitive(1) != primitive) continue;
            if (!processed.insert(joint).second) continue;
            if (total < capacity) fill_motor_joint(joint, out[total]);
            ++total;
        }
    }
    *count = total;
    return !capacity || capacity >= total;
}
}

extern "C" int rc_world2008_joints(uintptr_t id, RcWorld2008Joint* out,
                                   uint32_t capacity, uint32_t* count) {
    RBX::Workspace* workspace = dynamic_cast<RBX::Workspace*>(reinterpret_cast<RBX::Instance*>(id));
    return workspace && workspace->getWorld()
        ? joints_core(workspace->getWorld(), out, capacity, count) : 0;
}

extern "C" int rc_world2008_joints_world(uintptr_t id, RcWorld2008Joint* out,
                                         uint32_t capacity, uint32_t* count) {
    return joints_core(reinterpret_cast<RBX::World*>(id), out, capacity, count);
}

namespace {
// Quaternion (x,y,z,w) to G3D rotation elements, row-major [row][col] to
// match the matrix->quaternion conversion in world2008_jolt.cpp.
void quat_to_rotation(const float q[4], G3D::Matrix3& out) {
    const float x = q[0], y = q[1], z = q[2], w = q[3];
    const float x2 = x + x, y2 = y + y, z2 = z + z;
    const float xx = x * x2, xy = x * y2, xz = x * z2;
    const float yy = y * y2, yz = y * z2, zz = z * z2;
    const float wx = w * x2, wy = w * y2, wz = w * z2;
    out[0][0] = 1.f - (yy + zz); out[0][1] = xy - wz;       out[0][2] = xz + wy;
    out[1][0] = xy + wz;       out[1][1] = 1.f - (xx + zz); out[1][2] = yz - wx;
    out[2][0] = xz - wy;       out[2][1] = yz + wx;       out[2][2] = 1.f - (xx + yy);
}
}

namespace {
// Solver operations for the shared tick/apply/mover machinery (modes 2/3).
// RcBulletState and RcJoltState have identical layouts (13 floats).
struct TickOps {
    bool (*get_state)(void*, uint32_t, RcJoltState*);
    bool (*add_force)(void*, uint32_t, const float*);
    bool (*add_force_at)(void*, uint32_t, const float*, const float*);
    bool (*add_torque)(void*, uint32_t, const float*);
    int (*resync)(void*, const RcWorld2008Primitive*, uint32_t);
    bool (*step)(void*, float, int);
    uint32_t (*drain_touches)(void*, uint32_t*, uint32_t);
    bool (*any_active)(void*);
};
static_assert(sizeof(RcBulletState) == sizeof(RcJoltState), "state layouts must match");
namespace {
bool jolt_get_state(void* s, uint32_t p, RcJoltState* o) { return rc_world2008_jolt_state((RcWorld2008Jolt*)s, p, o); }
bool jolt_add_force(void* s, uint32_t p, const float* f) { return rc_world2008_jolt_add_force((RcWorld2008Jolt*)s, p, f); }
bool jolt_add_force_at(void* s, uint32_t p, const float* f, const float* pt) { return rc_world2008_jolt_add_force_at((RcWorld2008Jolt*)s, p, f, pt); }
bool jolt_add_torque(void* s, uint32_t p, const float* f) { return rc_world2008_jolt_add_torque((RcWorld2008Jolt*)s, p, f); }
int jolt_resync(void* s, const RcWorld2008Primitive* p, uint32_t n) { return rc_world2008_jolt_resync((RcWorld2008Jolt*)s, p, n); }
bool jolt_step_op(void* s, float dt, int n) { return rc_world2008_jolt_step((RcWorld2008Jolt*)s, dt, n); }
bool bullet_get_state(void* s, uint32_t p, RcJoltState* o) { return rc_world2008_bullet_state((RcWorld2008Bullet*)s, p, reinterpret_cast<RcBulletState*>(o)); }
bool bullet_add_force(void* s, uint32_t p, const float* f) { return rc_world2008_bullet_add_force((RcWorld2008Bullet*)s, p, f); }
bool bullet_add_force_at(void* s, uint32_t p, const float* f, const float* pt) { return rc_world2008_bullet_add_force_at((RcWorld2008Bullet*)s, p, f, pt); }
bool bullet_add_torque(void* s, uint32_t p, const float* f) { return rc_world2008_bullet_add_torque((RcWorld2008Bullet*)s, p, f); }
int bullet_resync(void* s, const RcWorld2008Primitive* p, uint32_t n) { return rc_world2008_bullet_resync((RcWorld2008Bullet*)s, p, n); }
bool bullet_step_op(void* s, float dt, int n) { return rc_world2008_bullet_step((RcWorld2008Bullet*)s, dt, n); }
uint32_t jolt_drain_touches(void* s, uint32_t* o, uint32_t c) { return rc_world2008_jolt_drain_touches((RcWorld2008Jolt*)s, o, c); }
uint32_t bullet_drain_touches(void* s, uint32_t* o, uint32_t c) { return rc_world2008_bullet_drain_touches((RcWorld2008Bullet*)s, o, c); }
bool jolt_any_active(void* s) { return rc_world2008_jolt_any_active((RcWorld2008Jolt*)s); }
bool bullet_any_active(void* s) { return rc_world2008_bullet_any_active((RcWorld2008Bullet*)s); }
const TickOps JOLT_OPS{&jolt_get_state, &jolt_add_force, &jolt_add_force_at, &jolt_add_torque, &jolt_resync, &jolt_step_op, &jolt_drain_touches, &jolt_any_active};
const TickOps BULLET_OPS{&bullet_get_state, &bullet_add_force, &bullet_add_force_at, &bullet_add_torque, &bullet_resync, &bullet_step_op, &bullet_drain_touches, &bullet_any_active};
}

bool shadow_frame(void* shadow, bool (*get_state)(void*, uint32_t, RcJoltState*),
                  RBX::Primitive* primitive, G3D::CoordinateFrame& frame,
                  RBX::Velocity& velocity, RcJoltState* raw_state = nullptr) {
    RcJoltState state;
    const uint32_t pid = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(primitive));
    if (!get_state(shadow, pid, &state)) return false;
    for (int k = 0; k < 4; ++k) if (!std::isfinite(state.rotation[k])) return false;
    for (int k = 0; k < 3; ++k) if (!std::isfinite(state.position[k]) || !std::isfinite(state.linear_velocity[k]) ||
                                    !std::isfinite(state.angular_velocity[k])) return false;
    if (raw_state) *raw_state = state;
    quat_to_rotation(state.rotation, frame.rotation);
    frame.translation = G3D::Vector3(state.position[0], state.position[1], state.position[2]);
    velocity.linear = G3D::Vector3(state.linear_velocity[0], state.linear_velocity[1], state.linear_velocity[2]);
    velocity.rotational = G3D::Vector3(state.angular_velocity[0], state.angular_velocity[1], state.angular_velocity[2]);
    return true;
}

// Root primitive of an assembly via the offsets Primitive::setCoordinateFrame
// 005e826b uses: [assembly+0x24] root clump, [clump+0x1c] root primitive
// (AssemblyLayout.h). RBX::Assembly is incomplete in this TU.
RBX::Primitive* assembly_root(RBX::Primitive* primitive) {
    RBX::Assembly* assembly = primitive->getAssembly();
    if (!assembly) return primitive;
    const char* root_clump = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(assembly) + 0x24);
    if (!root_clump) return primitive;
    return *reinterpret_cast<RBX::Primitive* const*>(root_clump + 0x1c);
}
}

extern "C" int rbx_play_solo();   // BrowserClientEntry.cpp

namespace {
int apply_core(void* shadow, RBX::World* world, const TickOps& ops,
               const std::unordered_set<uint32_t>* skip_ids = nullptr,
               std::unordered_map<uint32_t, RcJoltState>* applied_cache = nullptr,
               const std::vector<RBX::Primitive*>* roots = nullptr,
               const std::vector<RBX::Joint*>* motors = nullptr) {
    if (!shadow || !world) return -1;
    { const uint32_t m = rc_physics_mode(); if (m < RC_PHYSICS_2016_PGS || m > RC_PHYSICS_BULLET) return -1; }
    const G3D::Array<RBX::Primitive*>& primitives = world->getPrimitives();
    int written = 0;
    // Primitives whose derived PVs phase 3 must refresh (written roots and the
    // motor children whose link angles changed). Refreshing every primitive
    // each tick is O(world) pure overhead on dense scenes.
    static std::vector<RBX::Primitive*> touched;   // reused per call (not reentrant)
    touched.clear();
    // Phase 1: unassembled and assembly-root primitives take their shadow
    // frame directly (the PartInstance::setPhysics path). Body::setPv and
    // Body::setVelocity refuse child bodies, so assembled non-roots are
    // reached through their root plus link angles below — the same
    // mechanism the live receiver uses (root frame + motor angles).
    const int candidates = roots ? static_cast<int>(roots->size()) : primitives.size();
    for (int i = 0; i < candidates; ++i) {
        RBX::Primitive* primitive = roots ? (*roots)[i] : primitives[i];
        if (!primitive || !primitive->getBody() || primitive->getAnchor()) continue;
        if (skip_ids && skip_ids->count(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(primitive)))) continue;
        if (assembly_root(primitive) != primitive) continue;
        G3D::CoordinateFrame frame; RBX::Velocity velocity; RcJoltState now;
        if (!shadow_frame(shadow, ops.get_state, primitive, frame, velocity, &now)) continue;
        const uint32_t pid = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(primitive));
        if (applied_cache) {
            auto cit = applied_cache->find(pid);
            if (cit != applied_cache->end() && std::memcmp(&cit->second, &now, sizeof(RcJoltState)) == 0)
                continue;   // settled: pose+velocity identical to last write
            applied_cache->operator[](pid) = now;
        }
        primitive->setCoordinateFrame(frame);
        if (!primitive->getBody()->getParent()) primitive->getBody()->setVelocity(velocity);
        touched.push_back(primitive);
        ++written;
    }
    // Phase 2: motor joints. RevoluteLink::computeChildInParent (00613cc0):
    //   childInParent = (Math::rotateAboutZ(parentCoord.rotation, angle) with
    //                    parentCoord.translation) * childCoordInverse
    // and rotateAboutZ(m, t) = m * Rz(t) (005dddc0), so with
    //   M = childCoord * parentWorld^-1 * childWorldDesired
    // the angle is atan2 of (parentCoord.rotation^-1 * M.rotation).
    // parent/child follow MotorJoint::resetLink's reversed test.
    const auto apply_motor = [&](RBX::Joint* joint) {
        if (!joint || joint->getJointType() != RBX::Joint::MOTOR_JOINT ||
            joint->getPrimitive(0) == nullptr || joint->getPrimitive(1) == nullptr) return;
            RBX::MotorJoint* motor = static_cast<RBX::MotorJoint*>(joint);
            RBX::Primitive* p0 = joint->getPrimitive(0), *p1 = joint->getPrimitive(1);
            if (!p0->getBody() || !p1->getBody()) return;
            const bool reversed = p1->getBody()->getParent() != p0->getBody();
            RBX::Primitive* parent_prim = reversed ? p1 : p0;
            RBX::Primitive* child_prim = reversed ? p0 : p1;
            if (child_prim->getAnchor()) return;
            if (skip_ids && skip_ids->count(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(child_prim)))) return;
            G3D::CoordinateFrame desired; RBX::Velocity velocity;
            if (!shadow_frame(shadow, ops.get_state, child_prim, desired, velocity)) return;
            const G3D::CoordinateFrame& parent_coord = joint->getJointCoord(reversed ? 1 : 0);
            const G3D::CoordinateFrame& child_coord = joint->getJointCoord(reversed ? 0 : 1);
            const G3D::CoordinateFrame parent_world = parent_prim->getCoordinateFrame();
            const G3D::CoordinateFrame m = child_coord * (parent_world.inverse() * desired);
            const G3D::Matrix3 rz = parent_coord.rotation.inverse() * m.rotation;
            // A live MotorJoint is commanded by MotorJoint::stepUi (ClumpStage::stepUi
            // advances currentAngle toward desiredAngle). Writing the shadow's measured
            // angle back here undoes that command every tick, so the limb never moves.
            // Only mirror the solved angle for motors the 2008 side is not driving.
            if (!(motor->maxVelocity > 0.f))
                motor->setCurrentAngle(std::atan2(rz[1][0], rz[0][0]));
        touched.push_back(child_prim);   // link angle changed either way
    };
    if (motors) {
        for (RBX::Joint* joint : *motors) apply_motor(joint);
    } else {
        static std::unordered_set<RBX::Joint*> processed_motors;
        processed_motors.clear();
        for (int i = 0; i < primitives.size(); ++i) {
            RBX::Primitive* primitive = primitives[i];
            if (!primitive) continue;
            for (int j = 0; j < primitive->getNumJoints2(); ++j) {
                RBX::Joint* joint = primitive->getJoint(j);
                if (!joint || joint->getJointType() != RBX::Joint::MOTOR_JOINT ||
                    (joint->getPrimitive(0) != primitive && joint->getPrimitive(1) != primitive)) continue;
                if (processed_motors.insert(joint).second) apply_motor(joint);
            }
        }
    }
    // Phase 3: refresh derived PVs so snapshot/readback sees link results.
    for (RBX::Primitive* primitive : touched)
        if (primitive) (void)primitive->getCoordinateFrame();
    return written;
}
}

extern "C" int rc_world2008_jolt_apply(RcWorld2008Jolt* shadow, uintptr_t id) {
    RBX::Workspace* workspace = dynamic_cast<RBX::Workspace*>(reinterpret_cast<RBX::Instance*>(id));
    return workspace && workspace->getWorld()
        ? apply_core(shadow, workspace->getWorld(), JOLT_OPS) : -1;
}

extern "C" int rc_world2008_jolt_apply_world(RcWorld2008Jolt* shadow, uintptr_t id) {
    return apply_core(shadow, reinterpret_cast<RBX::World*>(id), JOLT_OPS);
}

// ---- BodyMovers (kernel connectors in 2008; translated in the Jolt tick) ----
// In the 2008 kernel these instances register as connectors and computeForce
// runs per kernel step. Jolt mode skips the kernel, so the tick applies the
// same force laws itself (BodyMovers.cpp / RocketControl.cpp / BodyGyro.cpp).
// Fields are private in BodyMovers.h; offsets below are the documented ones
// from that header (+0x148 kP, ... per class).
namespace {
struct MoverRec {
    uint32_t prim = 0, kind = 0; // 1 Position, 2 Velocity, 3 AngularVelocity, 4 Force, 5 Thrust, 6 Gyro
    float a[3] = {}, b[3] = {}, rot[9] = {}, inertia[3] = {};
    float kP = 0, kD = 0, maxv[3] = {};
};
enum { MOVER_POSITION = 1, MOVER_VELOCITY = 2, MOVER_ANGVEL = 3, MOVER_FORCE = 4, MOVER_THRUST = 5, MOVER_GYRO = 6 };

// Mover parameters are read through reflection by registered property names
// (read_mover_prop, defined above snapshot_core).
void copy3f(float out[3], const G3D::Vector3& in) { out[0] = in.x; out[1] = in.y; out[2] = in.z; }

std::vector<MoverRec> collect_movers(RBX::World* world) {
    std::vector<MoverRec> out;
    const G3D::Array<RBX::Primitive*>& primitives = world->getPrimitives();
    for (int i = 0; i < primitives.size(); ++i) {
        RBX::Primitive* prim = primitives[i];
        if (!prim) continue;
        RBX::PartInstance* part = dynamic_cast<RBX::PartInstance*>(prim->getOwner());
        if (!part || !prim->getBody()) continue;
        const uint32_t pid = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(prim));
        const size_t nchild = part->numChildren();
        if (!nchild) continue;
        const G3D::Vector3 inertia = prim->getBody()->getBranchIBodyV3();
        for (size_t ci = 0; ci < nchild; ++ci) {
            RBX::Instance* child = part->getChild(ci);
            MoverRec rec; rec.prim = pid;
            rec.inertia[0] = inertia.x; rec.inertia[1] = inertia.y; rec.inertia[2] = inertia.z;
            G3D::Vector3 v3;
            if (dynamic_cast<RBX::BodyPosition*>(child)) {
                rec.kind = MOVER_POSITION;
                read_mover_prop(child, "P", rec.kP);
                read_mover_prop(child, "D", rec.kD);
                if (read_mover_prop(child, "maxForce", v3)) copy3f(rec.maxv, v3);
                if (read_mover_prop(child, "position", v3)) copy3f(rec.a, v3);
            } else if (dynamic_cast<RBX::BodyVelocity*>(child)) {
                rec.kind = MOVER_VELOCITY;
                read_mover_prop(child, "P", rec.kP);
                if (read_mover_prop(child, "maxForce", v3)) copy3f(rec.maxv, v3);
                if (read_mover_prop(child, "velocity", v3)) copy3f(rec.a, v3);
            } else if (dynamic_cast<RBX::BodyAngularVelocity*>(child)) {
                rec.kind = MOVER_ANGVEL;
                read_mover_prop(child, "P", rec.kP);
                if (read_mover_prop(child, "maxTorque", v3)) copy3f(rec.maxv, v3);
                if (read_mover_prop(child, "angularvelocity", v3)) copy3f(rec.a, v3);
            } else if (dynamic_cast<RBX::BodyForce*>(child)) {
                rec.kind = MOVER_FORCE;
                if (read_mover_prop(child, "force", v3)) copy3f(rec.a, v3);
            } else if (dynamic_cast<RBX::BodyThrust*>(child)) {
                rec.kind = MOVER_THRUST;
                if (read_mover_prop(child, "force", v3)) copy3f(rec.a, v3);
                if (read_mover_prop(child, "location", v3)) copy3f(rec.b, v3);
            } else if (dynamic_cast<RBX::BodyGyro*>(child)) {
                rec.kind = MOVER_GYRO;
                read_mover_prop(child, "P", rec.kP);
                read_mover_prop(child, "D", rec.kD);
                if (read_mover_prop(child, "maxTorque", v3)) copy3f(rec.maxv, v3);
                G3D::CoordinateFrame cf;
                if (read_mover_prop(child, "cframe", cf)) {
                    for (int r = 0; r < 3; ++r) for (int c = 0; c < 3; ++c) rec.rot[r * 3 + c] = cf.rotation[r][c];
                    copy3f(rec.a, cf.translation);
                }
            } else continue;
            out.push_back(rec);
        }
    }
    return out;
}

G3D::Vector3 clamp3(const G3D::Vector3& v, const float* maxv) {
    return G3D::Vector3(std::max(-maxv[0], std::min(maxv[0], v.x)),
                        std::max(-maxv[1], std::min(maxv[1], v.y)),
                        std::max(-maxv[2], std::min(maxv[2], v.z)));
}
G3D::Vector3 vec3(const float* v) { return G3D::Vector3(v[0], v[1], v[2]); }
void put3(float* out, const G3D::Vector3& v) { out[0] = v.x; out[1] = v.y; out[2] = v.z; }

// The 2008 kernel integrates connector forces implicitly; Jolt's AddForce is
// explicit and the PD gains (kP up to 10000) are unstable at tick dt when
// applied literally. The PD movers below therefore use the implicit form of
// the same law (identical steady state and force clamp, stable at any dt):
//   velocity:      dv = (target-v)*kP*dt/(1+kP*dt)
//   position:      v' = (v + dt*kP*(target-pos))/(1+dt*kD), dv = v'-v
//   angular vel.:  dw = (target-w)*kP*dt/(1+kP*dt)
// Forces are then F = m*dv/dt (clamped to maxForce*dt/m per component),
// which AddForce integrates to exactly dv. BodyForce/BodyThrust have no
// feedback term and stay explicit.
// Velocity deltas one mover produces this step (implicit PD forms; see the
// note above apply_movers). Shared by the force-based solvers (converted to
// force/torque) and the PGS tick (added to integrated velocities directly).
void mover_deltas(const MoverRec& rec, const G3D::Vector3& pos, const G3D::Vector3& vel,
                  const G3D::Vector3& angvel, const G3D::Matrix3& rot, float mass,
                  float dt, G3D::Vector3& dv_out, G3D::Vector3& dw_out) {
    dv_out = G3D::Vector3::zero(); dw_out = G3D::Vector3::zero();
    if (mass <= 0.f || dt <= 0.f) return;
    const auto clamp_dv = [&rec, mass, dt](const G3D::Vector3& dv) {
        const float lim[3] = {rec.maxv[0] * dt / mass, rec.maxv[1] * dt / mass, rec.maxv[2] * dt / mass};
        return clamp3(dv, lim);
    };
    switch (rec.kind) {
        case MOVER_POSITION: { // implicit (target-pos)*kP - vel*kD (Fn_00630140)
            const G3D::Vector3 vprime = (vel + (vec3(rec.a) - pos) * (rec.kP * dt)) / (1.0f + rec.kD * dt);
            dv_out = clamp_dv(vprime - vel);
            break; }
        case MOVER_VELOCITY: { // implicit (target-vel)*kP (RocketControl.cpp)
            // Solve against the velocity after gravity for this step. Without
            // it a zero-velocity mover drifts down by g*dt each substep,
            // especially when Bullet runs at 120 Hz.
            const G3D::Vector3 predicted = vel + G3D::Vector3(0, RBX::Constants::getKmsGravity().y * 20.f * dt, 0);
            dv_out = clamp_dv((vec3(rec.a) - predicted) * (rec.kP * dt / (1.0f + rec.kP * dt)));
            break;
        }
        case MOVER_ANGVEL: // implicit (target-angvel)*kP (RocketControl.cpp)
            dw_out = clamp_dv((vec3(rec.a) - angvel) * (rec.kP * dt / (1.0f + rec.kP * dt)));
            break;
        case MOVER_FORCE: // F*dt/m (Fn_00630570)
            dv_out = vec3(rec.a) * (dt / mass);
            break;
        case MOVER_THRUST: { // worldForce/worldPos through the part frame (Fn_00630610)
            const G3D::Vector3 wf = rot * vec3(rec.a);
            const G3D::Vector3 torque = (rot * vec3(rec.b)).cross(wf);
            dv_out = wf * (dt / mass);
            const G3D::Vector3 inv_body(rec.inertia[0] > 0 ? 1.0f / rec.inertia[0] : 0.f,
                                        rec.inertia[1] > 0 ? 1.0f / rec.inertia[1] : 0.f,
                                        rec.inertia[2] > 0 ? 1.0f / rec.inertia[2] : 0.f);
            const G3D::Vector3 tb = rot.inverse() * torque;
            dw_out = rot * G3D::Vector3(inv_body.x * tb.x, inv_body.y * tb.y, inv_body.z * tb.z) * dt;
            break; }
        case MOVER_GYRO: { // BodyGyro.cpp balance+orientation, implicit damping, branch torque assumed 0
            G3D::Matrix3 target;
            for (int r = 0; r < 3; ++r) for (int c = 0; c < 3; ++c) target[r][c] = rec.rot[r * 3 + c];
            const G3D::Vector3 up = target.getColumn(1), look = target.getColumn(2) * -1.0f;
            const G3D::Matrix3 inv = rot.inverse();
            const G3D::Vector3 localY = inv * up, localZNeg = inv * look, angBody = inv * angvel;
            G3D::Vector3 err = G3D::Vector3::zero();
            if (!G3D::fuzzyEq(rec.maxv[0], 0.f) || !G3D::fuzzyEq(rec.maxv[2], 0.f)) {
                err.x = localY.z; err.z = -localY.x;
            }
            if (!G3D::fuzzyEq(rec.maxv[1], 0.f)) err.y = -localZNeg.x;
            const G3D::Vector3 dw_body = (angBody + err * (rec.kP * dt)) / (1.0f + rec.kD * dt) - angBody;
            dw_out = rot * dw_body;
            break; }
        default: break;
    }
}

void apply_movers(void* shadow, const TickOps& ops, const std::vector<RcWorld2008Primitive>& prims,
                  const std::vector<MoverRec>& movers, float dt) {
    if (movers.empty()) return;
    static std::unordered_map<uint32_t, const RcWorld2008Primitive*> prim_by_id;   // mover prims only
    static std::vector<uint32_t> ids;
    prim_by_id.clear(); ids.clear();
    for (const MoverRec& rec : movers) ids.push_back(rec.prim);
    std::sort(ids.begin(), ids.end());
    for (const RcWorld2008Primitive& p : prims)
        if (std::binary_search(ids.begin(), ids.end(), p.primitive_id)) prim_by_id.emplace(p.primitive_id, &p);
    for (const MoverRec& rec : movers) {
        auto found = prim_by_id.find(rec.prim);
        const RcWorld2008Primitive* prim = found == prim_by_id.end() ? nullptr : found->second;
        if (!prim || prim->anchored || prim->mass <= 0.f) continue;
        RcJoltState state;
        if (!ops.get_state(shadow, rec.prim, &state)) continue;
        const G3D::Vector3 pos = vec3(state.position), vel = vec3(state.linear_velocity),
                           angvel = vec3(state.angular_velocity);
        G3D::Matrix3 rot; quat_to_rotation(state.rotation, rot);
        G3D::Vector3 dv, dw;
        mover_deltas(rec, pos, vel, angvel, rot, prim->mass, dt, dv, dw);
        if (dv.dot(dv) > 0.f) {
            const G3D::Vector3 force = dv * (prim->mass / dt);
            float f[3]; put3(f, force); ops.add_force(shadow, rec.prim, f);
        }
        if (dw.dot(dw) > 0.f) {
            const G3D::Vector3 dw_body = rot.inverse() * dw;
            const G3D::Vector3 torque = rot * G3D::Vector3(rec.inertia[0] * dw_body.x, rec.inertia[1] * dw_body.y, rec.inertia[2] * dw_body.z) * (1.0f / dt);
            float f[3]; put3(f, torque); ops.add_torque(shadow, rec.prim, f);
        }
    }
}
}

// ---- Solo Humanoid locomotion (RunningBase move force) ----
// Humanoid::onEvent (RunService Stepped) runs stepState in ALL modes, which
// sets desiredVelocity from input; without the kernel nobody integrates the
// resulting force. The tick applies the RunningBase::onComputeForce move
// law (RunningBaseForce.cpp 00666550) itself:
//   accel = clamp((floorVel + desiredVel - branchVel) * 1250, min/maxMoveForce)
//   force = accel * min(rootBranchMass, floorBranchMass), xz scaled by
//           floorFriction^2 when friction < 0.3; y only when desiredVel.y > 0
//   altitude (desiredAltitude != 0): extra lift toward the target height.
// RunningBase fields are accessed through their compiled types after checking
// the dynamic state; other Humanoid states have different layouts. The two
// Humanoid offsets remain specific to the current browser build: currentState
// at +0x1b8 and walkRotationalVelocity at +0x148.
struct HumanoidRec {
    RBX::Instance* humanoid = nullptr;
    uint32_t root_prim = 0;
};
struct LocoAccel {
    uint32_t root_prim = 0;
    G3D::Vector3 accel;
    G3D::Vector3 torque;
    float mass_eff = 0.f;
    // The same rigid-body acceleration field split over every assembly part
    // (Jolt/Bullet simulate the parts separately; a whole-character force on
    // the torso alone has to travel through the hinges: tilt + 2x jumps).
    struct Part { uint32_t prim; G3D::Vector3 force, torque; };
    std::vector<Part> parts;
};

// Rigid motion (linear accel of the COM, angular accel alpha) as per-part
// forces and torques: they sum to M*accel and Iw*alpha about the COM, so the
// joints carry no load from the locomotion control.
void split_locomotion(LocoAccel& la, const std::vector<const RcWorld2008Primitive*>& body,
                      const G3D::Vector3& com, const G3D::Vector3& alpha) {
    for (const RcWorld2008Primitive* p : body) {
        const float m = p->mass, hx = p->size[0] * 0.5f, hy = p->size[1] * 0.5f, hz = p->size[2] * 0.5f;
        const float Ib[3] = {m / 3.0f * (hy * hy + hz * hz), m / 3.0f * (hx * hx + hz * hz), m / 3.0f * (hx * hx + hy * hy)};
        G3D::Vector3 torque = G3D::Vector3::zero();
        for (int k = 0; k < 3; ++k) {
            const G3D::Vector3 axis(p->rotation[k], p->rotation[3 + k], p->rotation[6 + k]);
            torque += axis * (Ib[k] * axis.dot(alpha));
        }
        la.parts.push_back({p->primitive_id, (la.accel + alpha.cross(vec3(p->position) - com)) * m, torque});
    }
}

std::vector<HumanoidRec> collect_humanoids(RBX::World* world) {
    std::vector<HumanoidRec> out;
    // MP: the receiver drives every character except the local one, which
    // this client owns and writes back (humanoid_prim_ids). Drive only that
    // one; the server (no client present) drives none (skip-apply).
    const RBX::Instance* only = nullptr;
    if (rbx_play_solo() == 0) {
        const RBX::Instance* context = nullptr;
        const G3D::Array<RBX::Primitive*>& prims = world->getPrimitives();
        for (int i = 0; i < prims.size() && !context; ++i)
            if (prims[i]) context = dynamic_cast<RBX::PartInstance*>(prims[i]->getOwner());
        if (!context || !RBX::Network::Players::clientIsPresent(context, true)) return out;
        only = RBX::Network::Players::findLocalCharacter(context);
        if (!only) return out;
    }
    std::set<RBX::Instance*> seen;
    // Memoized per ancestor: findFirstChildByName2 is a linear child scan, so
    // per-prim ancestor walks are O(prims x workspaceChildren) on big maps.
    std::unordered_map<RBX::Instance*, RBX::Instance*> hum_by_ancestor;
    const auto humanoid_of = [&hum_by_ancestor](RBX::Instance* a) -> RBX::Instance* {
        auto it = hum_by_ancestor.find(a);
        if (it != hum_by_ancestor.end()) return it->second;
        RBX::Instance* found = nullptr;
        auto hum = a->findFirstChildByName2("Humanoid", false);
        if (hum && hum->getClassName().toString() == "Humanoid") found = hum.get();
        hum_by_ancestor.emplace(a, found);
        return found;
    };
    const G3D::Array<RBX::Primitive*>& primitives = world->getPrimitives();
    for (int i = 0; i < primitives.size(); ++i) {
        RBX::Primitive* prim = primitives[i];
        if (!prim) continue;
        RBX::PartInstance* part = dynamic_cast<RBX::PartInstance*>(prim->getOwner());
        if (!part || (only && !part->isDescendentOf(only))) continue;
        for (RBX::Instance* a = part->getParent(); a; a = a->getParent()) {
            RBX::Instance* hum = humanoid_of(a);
            if (!hum || seen.count(hum)) continue;
            seen.insert(hum);
            auto torso = a->findFirstChildByName2("Torso", false);
            RBX::PartInstance* torsoPart = torso ? dynamic_cast<RBX::PartInstance*>(torso.get()) : nullptr;
            if (!torsoPart || !torsoPart->getPrimitive()) continue;
            RBX::Primitive* root = assembly_root(torsoPart->getPrimitive());
            HumanoidRec rec;
            rec.humanoid = hum;
            rec.root_prim = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(root));
            out.push_back(rec);
            break;
        }
    }
    return out;
}

template<typename LinVelFn, typename AngVelFn>
std::vector<LocoAccel> locomotion_accels(const std::vector<HumanoidRec>& hums,
                                         const std::vector<RcWorld2008Primitive>& prims,
                                         LinVelFn branch_velocity, AngVelFn branch_angular, float dt) {
    std::vector<LocoAccel> out;
    const float grav = RBX::Constants::getKmsGravity().y * 20.0f;
    const auto find_prim = [&prims](uint32_t id) -> const RcWorld2008Primitive* {
        for (const RcWorld2008Primitive& p : prims) if (p.primitive_id == id) return &p;
        return nullptr;
    };
    for (const HumanoidRec& h : hums) {
        // Validate by root-prim presence BEFORE dereferencing the cached
        // humanoid pointer: tools that destroy character parts (Dismantle)
        // free the Humanoid with its Model, and its root prim goes with it.
        const RcWorld2008Primitive* rootRec = find_prim(h.root_prim);
        if (!rootRec || rootRec->mass <= 0.f) continue;
        // 2008 RunningBase/Balancing act on the root BRANCH: the whole
        // character assembly (torso + Motor-jointed limbs + head) is one
        // kernel body, so forces scale by the assembly mass and torques by
        // the assembly inertia about its COM. The shadows simulate the limbs
        // as separate hinged bodies; torso-only mass/inertia left the walk,
        // jump, yaw and upright control 3-4x too weak (Jolt/Bullet tipped
        // over, never turned to face the walk direction, jump never left
        // the ground). Inertia: world tensor, parallel-axis per box prim.
        float asmMass = 0.f;
        G3D::Vector3 com = G3D::Vector3::zero();
        if (rootRec->assembly_id)
            for (const RcWorld2008Primitive& p : prims)
                if (p.assembly_id == rootRec->assembly_id && !p.anchored && p.mass > 0.f) {
                    asmMass += p.mass; com += vec3(p.position) * p.mass;
                }
        if (asmMass <= 0.f) { asmMass = rootRec->mass; com = vec3(rootRec->position); }
        else com /= asmMass;
        std::vector<const RcWorld2008Primitive*> body;
        if (rootRec->assembly_id)
            for (const RcWorld2008Primitive& p : prims)
                if (p.assembly_id == rootRec->assembly_id && !p.anchored && p.mass > 0.f) body.push_back(&p);
        if (body.empty()) body.push_back(rootRec);
        float Iw[3][3] = {};
        const auto add_inertia = [&Iw, &com](const RcWorld2008Primitive& p) {
            const float m = p.mass, hx = p.size[0] * 0.5f, hy = p.size[1] * 0.5f, hz = p.size[2] * 0.5f;
            const float Ib[3] = {m / 3.0f * (hy * hy + hz * hz), m / 3.0f * (hx * hx + hz * hz), m / 3.0f * (hx * hx + hy * hy)};
            const G3D::Vector3 d = vec3(p.position) - com;
            for (int r = 0; r < 3; ++r) for (int c = 0; c < 3; ++c) {
                float s = 0.f;
                for (int k = 0; k < 3; ++k) s += p.rotation[r * 3 + k] * Ib[k] * p.rotation[c * 3 + k];
                Iw[r][c] += s + m * ((r == c ? d.dot(d) : 0.f) - d[r] * d[c]);
            }
        };
        if (rootRec->assembly_id && asmMass > rootRec->mass) {
            for (const RcWorld2008Primitive& p : prims)
                if (p.assembly_id == rootRec->assembly_id && !p.anchored && p.mass > 0.f) add_inertia(p);
        } else {
            add_inertia(*rootRec);
        }
        const auto Imul = [&Iw](const G3D::Vector3& v) {
            return G3D::Vector3(Iw[0][0] * v.x + Iw[0][1] * v.y + Iw[0][2] * v.z,
                                Iw[1][0] * v.x + Iw[1][1] * v.y + Iw[1][2] * v.z,
                                Iw[2][0] * v.x + Iw[2][1] * v.y + Iw[2][2] * v.z);
        };
        float health = 1.f;
        bool hr = read_mover_prop(h.humanoid, RC_CACHED_NAME("Health"), health);
        bool platform = false;
        bool pr = read_mover_prop(h.humanoid, RC_CACHED_NAME("PlatformStand"), platform);
        if (hr && health <= 0.f) continue;
        if (pr && platform) continue;
        auto* state = *reinterpret_cast<RBX::HUMAN::HumanoidState**>(reinterpret_cast<char*>(h.humanoid) + 0x1b8);
        if (state && state->getStateType() == 2) { // Jumping, not RunningBase
            if (!state->flag11 && state->floorPart) {
                const G3D::Vector3 velocity = branch_velocity(h.root_prim);
                // The original jump drives toward 50 studs/s for as long as
                // the state is Jumping. Integrate the same velocity target
                // implicitly for the shadow. No early flag11 cut-off at
                // 49 studs/s: PGS (dt 1/240) crossed it in two substeps and
                // jumped 17% low; Jolt/Bullet never reached it anyway.
                LocoAccel jump;
                jump.root_prim = h.root_prim;
                jump.mass_eff = asmMass;   // whole character
                jump.accel = G3D::Vector3(0, std::max(0.f, (50.f - velocity.y) / (dt + 1.f / 5000.f)), 0);
                jump.torque = G3D::Vector3::zero();
                split_locomotion(jump, body, com, G3D::Vector3::zero());
                out.push_back(jump);
            }
            continue;
        }
        // Running's fields do not exist in jumping, freefall, or seated states.
        auto* running = state ? dynamic_cast<RBX::HUMAN::RunningBase*>(state) : nullptr;
        auto* balancing = state ? dynamic_cast<RBX::HUMAN::Balancing*>(state) : nullptr;
        auto* freefall = state ? dynamic_cast<RBX::HUMAN::Freefall*>(state) : nullptr;
        if (!balancing || (!running && !freefall && state->getStateType() != 1)) continue;
        const G3D::Vector3 desired = running ? running->desiredVelocity : freefall ? freefall->desiredVelocity : G3D::Vector3::zero();
        const G3D::Vector3 floorVel = running ? running->floorVelocity : G3D::Vector3::zero();
        const float desiredAlt = running ? running->desiredAltitude : 0.f;
        if (!std::isfinite(desired.x + desired.y + desired.z + floorVel.x + floorVel.y + floorVel.z + desiredAlt)) continue;
        // Layout garbage guard: legitimate desired/floor velocities are walk
        // speeds (<= ~32 studs/s); anything larger means the calibrated
        // offsets missed on this build — skip locomotion rather than launch.
        if (desired.magnitude() > 64.f || floorVel.magnitude() > 64.f) continue;
        const G3D::Vector3 branchVel = branch_velocity(h.root_prim);
        // NOTE: floorPart (+0x24) is deliberately not dereferenced: tools that
        // destroy parts (Dismantle) can free it between the pointer read and
        // use. massEff therefore stays the root branch (assembly) mass and
        // the floor-friction xz scale is skipped (both are second-order here).
        const float massEff = asmMass;
        G3D::Vector3 accel;
        const float moveGain = 1250.f / (1.f + 1250.f * dt);
        accel.x = (running || freefall) ? std::max(-1000.f, std::min(1000.f, (floorVel.x + desired.x - branchVel.x) * moveGain)) : 0.f;
        accel.z = (running || freefall) ? std::max(-1000.f, std::min(1000.f, (floorVel.z + desired.z - branchVel.z) * moveGain)) : 0.f;
        accel.y = 0.f;
        if (desired.y > 0.f) {
            // Climbing (desired.y > 0): the same backward-Euler gain as x/z.
            // The explicit 1250/s gain saturated the 10000 clamp and threw
            // the character up at ~80 studs/s in one shadow step.
            const float delta = (desired.y - branchVel.y) * moveGain - grav;
            accel.y += std::max(0.f, std::min(10000.f, delta));
        }
        if (desiredAlt != 0.f) {
            // Backward Euler for the stiff hover spring and damper; the
            // explicit 1250/s damper adds energy at the shadow timestep.
            // Gravity cancel stays outside the implicit divisor: dividing it
            // too left the character sunk (0.23 studs Jolt/Bullet) and bobbing.
            const float altAccel = ((desiredAlt - rootRec->position[1] - branchVel.y * dt) * 10000.f - branchVel.y * 1250.f)
                                 / (1.f + 1250.f * dt + 10000.f * dt * dt) - grav;
            accel.y += std::max(0.f, std::min(altAccel, 10000.f));
        }
        // Balancing + yaw torques (HumanoidStates2 Balancing, RunningBaseForce
        // 00666550). Old branch torque assumed 0: the saturation rule then
        // collapses to the desired torque on every axis (see donor code).
        G3D::Vector3 torque = G3D::Vector3::zero();
        {
            G3D::Matrix3 R;
            for (int r = 0; r < 3; ++r) for (int c = 0; c < 3; ++c) R[r][c] = rootRec->rotation[r * 3 + c];
            const G3D::Vector3 branchAng = branch_angular(h.root_prim);
            const float kP = balancing->kP;
            const float kD = balancing->kD;
            if (std::isfinite(kP) && std::isfinite(kD) && kP >= 100.f && kP <= 20000.f && kD >= 0.f && kD <= 5000.f) {
                const G3D::Vector3 up = R.getColumn(1);
                const G3D::Vector3 axis = G3D::Vector3(0, 1, 0).cross(up);
                // Balancing::onComputeForce applies, per body axis,
                //   torque_i = -(kP * axis_i + kD * w_i) * I_i
                // with I = the BRANCH (assembly) moment. That is the same as
                // the world-frame tensor law below, with Iw the assembly
                // inertia about its COM (computed above). The previous
                // torso-only I was ~1/4 of the character's pitch/roll moment,
                // so in Jolt/Bullet (limbs are separate hinged bodies that
                // the torque must drag along) the character tipped over.
                // Implicit (backward-Euler) scaling keeps kP/kD stable at the
                // shadow substep. The yaw servo below uses the same branch
                // moment (Iw[1][1]) so the character turns to face its walk
                // direction instead of crabbing sideways with the torso-only
                // moment (2008 kernel: the whole assembly is one rigid body).
                const float damping = 1.f / (1.f + kD * dt + kP * dt * dt);
                torque = Imul((axis * -kP - branchAng * kD) * damping);
            }
            const float walkRot = running ? *reinterpret_cast<const float*>(reinterpret_cast<const char*>(h.humanoid) + 0x148) : 0.f;
            const float desiredYRot = running ? running->desiredYRotation : freefall ? freefall->desiredYRotationalVelocity : 0.f;
            const float floorRotVel = running ? running->floorRotationalVelocity : 0.f;
            if (std::isfinite(walkRot + desiredYRot + floorRotVel)) {
                float torqueY = (walkRot * 4.0f + desiredYRot + floorRotVel - branchAng.y) * Iw[1][1] * (7500.0f / (1.f + 7500.f * dt));
                const float maxT = Iw[1][1] * 160000.0f;
                torqueY = std::max(-maxT, std::min(maxT, torqueY));
                torque.y += torqueY;
            }
        }
        LocoAccel la;
        la.root_prim = h.root_prim; la.accel = accel; la.torque = torque; la.mass_eff = massEff;
        const G3D::Matrix3 inertia(Iw[0][0], Iw[0][1], Iw[0][2], Iw[1][0], Iw[1][1], Iw[1][2], Iw[2][0], Iw[2][1], Iw[2][2]);
        split_locomotion(la, body, com, inertia.inverse() * torque);
        out.push_back(la);
    }
    return out;
}

bool accels_idle(const std::vector<LocoAccel>& accels) {
    for (const LocoAccel& la : accels)
        if (la.accel.magnitude() >= 5.0f || la.torque.magnitude() >= 50.0f) return false;
    return true;
}

void apply_locomotion(void* shadow, const TickOps& ops, const std::vector<LocoAccel>& accels) {
    for (const LocoAccel& la : accels) {
        for (const LocoAccel::Part& part : la.parts) {
            float f[3]; put3(f, part.force);
            ops.add_force(shadow, part.prim, f);
            if (part.torque.dot(part.torque) > 0.f) {
                put3(f, part.torque);
                ops.add_torque(shadow, part.prim, f);
            }
        }
    }
}


// Fires Part.Touched for began-contact prim-id pairs (2008 has no
// TouchEnded). Pairs are (primA, primB) primitive ids; both directions fire,
// matching PartInstance::onTouchThisStep semantics in the kernel path.
void fire_touches(RBX::World* world, const uint32_t* pairs, uint32_t count) {
    if (!count || !pairs) return;
    // Ids are validated against the live primitive list (shadow pairs can
    // name parts deleted since the last rebuild). Few ids per tick: sorted
    // vectors + binary search instead of per-call hash containers.
    static std::vector<uint32_t> wanted;
    static std::vector<std::pair<uint32_t, RBX::PartInstance*> > by_id;
    wanted.assign(pairs, pairs + count * 2);
    std::sort(wanted.begin(), wanted.end());
    wanted.erase(std::unique(wanted.begin(), wanted.end()), wanted.end());
    by_id.clear();
    const G3D::Array<RBX::Primitive*>& primitives = world->getPrimitives();
    for (int i = 0; i < primitives.size() && by_id.size() < wanted.size(); ++i) {
        RBX::Primitive* prim = primitives[i];
        if (!prim) continue;
        const uint32_t pid = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(prim));
        if (!std::binary_search(wanted.begin(), wanted.end(), pid)) continue;
        by_id.push_back(std::make_pair(pid, dynamic_cast<RBX::PartInstance*>(prim->getOwner())));
    }
    std::sort(by_id.begin(), by_id.end());
    const auto part_of = [](uint32_t pid) -> RBX::PartInstance* {
        auto it = std::lower_bound(by_id.begin(), by_id.end(), std::make_pair(pid, static_cast<RBX::PartInstance*>(nullptr)));
        return it != by_id.end() && it->first == pid ? it->second : nullptr;
    };
    for (uint32_t i = 0; i < count; ++i) {
        RBX::PartInstance* a = part_of(pairs[i * 2]);
        RBX::PartInstance* b = part_of(pairs[i * 2 + 1]);
        if (!a || !b || a == b) continue;
        a->onTouchThisStep(RBX::shared_from<RBX::PartInstance>(b));
        b->onTouchThisStep(RBX::shared_from<RBX::PartInstance>(a));
    }
}

// ---- 2016 PGS tick (mode 1) ----
// Snapshot prims/joints -> one solver body per dynamic assembly (gravity +
// mover/locomotion deltas) -> box/ball contact manifolds (SAT + face clipping)
// and cross-assembly joint rows (hinge/weld/RotateV/motor) -> rc_pgs2016_solve
// -> integrate assembly poses -> shared apply write-back of assembly roots.
// State: warm-start cache, sleep counters, Touched pair set (cleared on
// topology change by the tick's signature check).
namespace {
// One solver body per dynamic ASSEMBLY (the 2008 rigid unit: welded/snapped
// parts plus motor-linked children, which 2008 stepUi drives kinematically).
// Index 0 is the shared static body (anchored assemblies, asleep assemblies
// and multiplayer-owned characters). Contacts are generated per primitive
// (box/ball shapes) between different bodies; joint rows only exist for
// joints that cross bodies (rotate/hinge, RotateV/P, cross-assembly welds).
struct PgsWarm { float tangent[3] = {}; float velImp[3] = {}; float posImp[3] = {}; };
std::unordered_map<uint64_t, PgsWarm> g_pgs_warm;
std::set<uint64_t> g_pgs_active;   // contact pairs active last tick (Touched begin tracking)
// Sleeping, per assembly root: resting (|v|,|w| small) for kPgsSleepTicks
// -> static in the solve, not written back. Woken by an awake body touching
// it, a mover/locomotion, or an external pose/velocity change.
struct PgsRest { uint32_t ticks = 0; float pos[3] = {}; };
std::unordered_map<uint32_t, PgsRest> g_pgs_rest;
const uint32_t kPgsSleepTicks = 60;   // 0.25 s at the 240 Hz world step
// Every dynamic assembly asleep after the last pgs_step: the tick dispatcher may then skip the step.
bool g_pgs_all_asleep = false;
std::unordered_map<uint32_t, RcJoltState> g_pgs_states;

bool pgs_get_state(void*, uint32_t prim, RcJoltState* out) {
    auto it = g_pgs_states.find(prim);
    if (it == g_pgs_states.end() || !out) return false;
    *out = it->second;
    return true;
}
bool pgs_noop_force(void*, uint32_t, const float*) { return true; }
bool pgs_noop_force_at(void*, uint32_t, const float*, const float*) { return true; }
bool pgs_noop_torque(void*, uint32_t, const float*) { return true; }
int pgs_noop_resync(void*, const RcWorld2008Primitive*, uint32_t) { return 0; }
bool pgs_noop_step(void*, float, int) { return true; }
const TickOps PGS_OPS{&pgs_get_state, &pgs_noop_force, &pgs_noop_force_at, &pgs_noop_torque, &pgs_noop_resync, &pgs_noop_step, nullptr, nullptr};

void mat_to_quat(const G3D::Matrix3& R, float q[4]) {
    const float trace = R[0][0] + R[1][1] + R[2][2];
    if (trace > 0.f) {
        float s = std::sqrt(trace + 1.f) * 2.f;
        q[3] = 0.25f * s; q[0] = (R[2][1] - R[1][2]) / s; q[1] = (R[0][2] - R[2][0]) / s; q[2] = (R[1][0] - R[0][1]) / s;
    } else if (R[0][0] > R[1][1] && R[0][0] > R[2][2]) {
        float s = std::sqrt(1.f + R[0][0] - R[1][1] - R[2][2]) * 2.f;
        q[3] = (R[2][1] - R[1][2]) / s; q[0] = 0.25f * s; q[1] = (R[0][1] + R[1][0]) / s; q[2] = (R[0][2] + R[2][0]) / s;
    } else if (R[1][1] > R[2][2]) {
        float s = std::sqrt(1.f + R[1][1] - R[0][0] - R[2][2]) * 2.f;
        q[3] = (R[0][2] - R[2][0]) / s; q[0] = (R[0][1] + R[1][0]) / s; q[1] = 0.25f * s; q[2] = (R[1][2] + R[2][1]) / s;
    } else {
        float s = std::sqrt(1.f + R[2][2] - R[0][0] - R[1][1]) * 2.f;
        q[3] = (R[1][0] - R[0][1]) / s; q[0] = (R[0][2] + R[2][0]) / s; q[1] = (R[1][2] + R[2][1]) / s; q[2] = 0.25f * s;
    }
}
void store3(float* out, const G3D::Vector3& v) { out[0] = v.x; out[1] = v.y; out[2] = v.z; }
void quat_mul(const float* a, const float* b, float* out) {   // (x,y,z,w), Hamilton
    out[0] = a[3]*b[0] + a[0]*b[3] + a[1]*b[2] - a[2]*b[1];
    out[1] = a[3]*b[1] - a[0]*b[2] + a[1]*b[3] + a[2]*b[0];
    out[2] = a[3]*b[2] + a[0]*b[1] - a[1]*b[0] + a[2]*b[3];
    out[3] = a[3]*b[3] - a[0]*b[0] - a[1]*b[1] - a[2]*b[2];
}
// Inverse of a symmetric 3x3 (xx,yy,zz,xy,xz,yz); zero if singular.
void sym_inverse(const float* m, float* out) {
    const float a = m[0], b = m[3], c = m[4], d = m[1], e = m[5], f = m[2];
    const float A = d*f - e*e, B = c*e - b*f, C = b*e - c*d;
    const float det = a*A + b*B + c*C;
    if (!(std::fabs(det) > 1e-30f) || !std::isfinite(det)) { for (int k = 0; k < 6; ++k) out[k] = 0.f; return; }
    const float id = 1.f / det;
    out[0] = A * id; out[1] = (a*f - c*c) * id; out[2] = (a*d - b*b) * id;
    out[3] = B * id; out[4] = C * id; out[5] = (b*c - a*e) * id;
}
G3D::Vector3 sym_mul(const float* m, const G3D::Vector3& v) {   // (xx,yy,zz,xy,xz,yz) * v
    return G3D::Vector3(m[0]*v.x + m[3]*v.y + m[4]*v.z, m[3]*v.x + m[1]*v.y + m[5]*v.z, m[4]*v.x + m[5]*v.y + m[2]*v.z);
}

struct PgsBody {
    uint32_t root = 0;                  // assembly root primitive id (write-back target)
    G3D::Vector3 root_pos, com, vel, angvel, ivel, iangvel;
    G3D::Matrix3 root_rot;
    float mass = 0.f, invI[6] = {};
    float I[6] = {};
    bool awake = false;                 // simulated this tick (else static/asleep)
    bool has_root = false;
};
struct PgsShape {
    const RcWorld2008Primitive* prim;
    uint32_t body;
    G3D::Vector3 pos, half, lo, hi;
    G3D::Matrix3 rot;
    bool sphere;
};
struct PgsPoint { G3D::Vector3 point_a; float depth; uint32_t feature; };

const float kPgsMargin = 0.02f;   // contacts generated up to this separation

// Box-box SAT (15 axes) + reference-face clipping. n points A->B.
int box_box(const PgsShape& A, const PgsShape& B, G3D::Vector3& n, PgsPoint* out) {
    const G3D::Vector3 d = B.pos - A.pos;
    const G3D::Vector3 a[3] = {A.rot.getColumn(0), A.rot.getColumn(1), A.rot.getColumn(2)};
    const G3D::Vector3 b[3] = {B.rot.getColumn(0), B.rot.getColumn(1), B.rot.getColumn(2)};
    const float ha[3] = {A.half.x, A.half.y, A.half.z}, hb[3] = {B.half.x, B.half.y, B.half.z};
    float c[3][3], ac[3][3];
    for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) { c[i][j] = a[i].dot(b[j]); ac[i][j] = std::fabs(c[i][j]) + 1e-5f; }
    float best = -1e30f; int best_kind = -1, bi = 0, bj = 0; G3D::Vector3 best_axis;
    for (int i = 0; i < 3; ++i) {   // A faces
        const float s = std::fabs(d.dot(a[i])) - (ha[i] + hb[0]*ac[i][0] + hb[1]*ac[i][1] + hb[2]*ac[i][2]);
        if (s > kPgsMargin) return 0;
        if (s > best) { best = s; best_kind = 0; bi = i; best_axis = a[i]; }
    }
    for (int j = 0; j < 3; ++j) {   // B faces
        const float s = std::fabs(d.dot(b[j])) - (hb[j] + ha[0]*ac[0][j] + ha[1]*ac[1][j] + ha[2]*ac[2][j]);
        if (s > kPgsMargin) return 0;
        if (s > best + 1e-4f) { best = s; best_kind = 1; bj = j; best_axis = b[j]; }
    }
    const float face_best = best;
    for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) {   // edge x edge
        G3D::Vector3 ax = a[i].cross(b[j]);
        const float len = ax.magnitude();
        if (len < 1e-3f) continue;
        ax = ax / len;
        const float ra = ha[0]*std::fabs(a[0].dot(ax)) + ha[1]*std::fabs(a[1].dot(ax)) + ha[2]*std::fabs(a[2].dot(ax));
        const float rb = hb[0]*std::fabs(b[0].dot(ax)) + hb[1]*std::fabs(b[1].dot(ax)) + hb[2]*std::fabs(b[2].dot(ax));
        const float s = std::fabs(d.dot(ax)) - (ra + rb);
        if (s > kPgsMargin) return 0;
        // Prefer faces (stable manifolds) unless an edge is clearly better.
        if (s > best && s > face_best * 0.95f + 0.01f) { best = s; best_kind = 2; bi = i; bj = j; best_axis = ax; }
    }
    if (best_kind == 2) {
        n = best_axis.dot(d) < 0.f ? -best_axis : best_axis;
        G3D::Vector3 pa = A.pos, pb = B.pos;
        for (int k = 0; k < 3; ++k) {
            if (k != bi) pa += a[k] * (n.dot(a[k]) > 0.f ? ha[k] : -ha[k]);
            if (k != bj) pb += b[k] * (n.dot(b[k]) > 0.f ? -hb[k] : hb[k]);
        }
        // Closest points between lines pa + s*a[bi], pb + t*b[bj].
        const G3D::Vector3 r = pa - pb;
        const float cab = a[bi].dot(b[bj]), e = a[bi].dot(r), f = b[bj].dot(r), den = 1.f - cab * cab;
        float s = den > 1e-6f ? (cab * f - e) / den : 0.f;
        s = std::max(-ha[bi], std::min(ha[bi], s));
        float t = std::max(-hb[bj], std::min(hb[bj], f + cab * s));
        const G3D::Vector3 qa = pa + a[bi] * s, qb = pb + b[bj] * t;
        out[0].point_a = qa; out[0].depth = (qb - qa).dot(n); out[0].feature = 32 + bi * 3 + bj;
        return out[0].depth <= kPgsMargin ? 1 : 0;
    }
    // Face case: reference box R (face axis rf), incident box I.
    const bool refA = best_kind == 0;
    const PgsShape& R = refA ? A : B; const PgsShape& In = refA ? B : A;
    const G3D::Vector3* ra = refA ? a : b; const G3D::Vector3* ia = refA ? b : a;
    const float* rh = refA ? ha : hb; const float* ih = refA ? hb : ha;
    const int rf = refA ? bi : bj;
    // nr points from R toward In.
    G3D::Vector3 nr = ra[rf];
    if (nr.dot(In.pos - R.pos) < 0.f) nr = -nr;
    int inc = 0; float most = 0.f;
    for (int k = 0; k < 3; ++k) { const float v = std::fabs(ia[k].dot(nr)); if (v > most) { most = v; inc = k; } }
    const G3D::Vector3 inc_n = ia[inc].dot(nr) > 0.f ? -ia[inc] : ia[inc];
    const G3D::Vector3 inc_c = In.pos + inc_n * ih[inc];
    const int u = (inc + 1) % 3, v = (inc + 2) % 3;
    G3D::Vector3 poly[16], tmp[16];
    int np = 4;
    poly[0] = inc_c + ia[u] * ih[u] + ia[v] * ih[v];
    poly[1] = inc_c - ia[u] * ih[u] + ia[v] * ih[v];
    poly[2] = inc_c - ia[u] * ih[u] - ia[v] * ih[v];
    poly[3] = inc_c + ia[u] * ih[u] - ia[v] * ih[v];
    const G3D::Vector3 ref_c = R.pos + nr * rh[rf];
    for (int k = 0; k < 3 && np; ++k) {
        if (k == rf) continue;
        for (int sgn = -1; sgn <= 1 && np; sgn += 2) {
            // keep points with sgn*(p - R.pos).ra[k] <= rh[k]
            const G3D::Vector3 pn = ra[k] * (float)sgn;
            const float off = pn.dot(R.pos) + rh[k];
            int nn = 0;
            for (int p = 0; p < np; ++p) {
                const G3D::Vector3& P = poly[p]; const G3D::Vector3& Q = poly[(p + 1) % np];
                const float dp = pn.dot(P) - off, dq = pn.dot(Q) - off;
                if (dp <= 0.f) tmp[nn++] = P;
                if ((dp < 0.f && dq > 0.f) || (dp > 0.f && dq < 0.f)) tmp[nn++] = P + (Q - P) * (dp / (dp - dq));
                if (nn >= 15) break;
            }
            np = nn;
            for (int p = 0; p < np; ++p) poly[p] = tmp[p];
        }
    }
    n = refA ? nr : -nr;
    int count = 0;
    for (int p = 0; p < np && count < 8; ++p) {
        const float dep = (poly[p] - ref_c).dot(nr);   // < 0 penetrating
        if (dep > kPgsMargin) continue;
        // point_a lies on A; point_b = point_a + n*depth lies on B.
        out[count].point_a = refA ? poly[p] - nr * dep : poly[p];
        out[count].depth = dep;
        out[count].feature = (refA ? 0 : 16) + rf * 4 + (p & 3) + inc * 64 + p * 256;
        ++count;
    }
    return count;
}

// Ball (sphere, radius half.x) against box (or ball). n points A->B.
int sphere_contact(const PgsShape& A, const PgsShape& B, G3D::Vector3& n, PgsPoint* out) {
    if (A.sphere && B.sphere) {
        const G3D::Vector3 d = B.pos - A.pos;
        const float L = d.magnitude();
        n = L > 1e-6f ? d / L : G3D::Vector3(0, 1, 0);
        const float dep = L - A.half.x - B.half.x;
        if (dep > kPgsMargin) return 0;
        out[0].point_a = A.pos + n * A.half.x; out[0].depth = dep; out[0].feature = 1;
        return 1;
    }
    const bool sphereA = A.sphere;
    const PgsShape& S = sphereA ? A : B; const PgsShape& X = sphereA ? B : A;
    const float r = S.half.x;
    const G3D::Vector3 l = X.rot.transpose() * (S.pos - X.pos);
    const float h[3] = {X.half.x, X.half.y, X.half.z};
    float q[3] = {l.x, l.y, l.z};
    bool inside = true;
    for (int k = 0; k < 3; ++k) if (q[k] > h[k]) { q[k] = h[k]; inside = false; } else if (q[k] < -h[k]) { q[k] = -h[k]; inside = false; }
    G3D::Vector3 nl; float dist;
    if (!inside) {
        const G3D::Vector3 diff = l - G3D::Vector3(q[0], q[1], q[2]);
        const float L = diff.magnitude();
        if (L - r > kPgsMargin) return 0;
        nl = diff / L; dist = L - r;
    } else {
        const float la[3] = {l.x, l.y, l.z};
        int k = 0; float m = 1e30f;
        for (int j = 0; j < 3; ++j) { const float g = h[j] - std::fabs(la[j]); if (g < m) { m = g; k = j; } }
        float na[3] = {0.f, 0.f, 0.f}; na[k] = la[k] >= 0.f ? 1.f : -1.f;
        nl = G3D::Vector3(na[0], na[1], na[2]);
        q[k] = la[k] >= 0.f ? h[k] : -h[k];
        dist = -m - r;
    }
    const G3D::Vector3 nw = X.rot * nl;                       // box -> sphere
    const G3D::Vector3 boxp = X.pos + X.rot * G3D::Vector3(q[0], q[1], q[2]);
    if (sphereA) { n = -nw; out[0].point_a = S.pos + n * r; }
    else { n = nw; out[0].point_a = boxp; }
    out[0].depth = dist; out[0].feature = 2;
    return 1;
}

// Protected-member access to RotateJoint::getChannelValue (surface input
// Constant -> ParamB; Sin -> ParamA*sin(ParamB*t)).
struct RotateJointPeek : RBX::RotateJoint {
    static float channel(RBX::RotateJoint* j) { return (j->*(&RotateJointPeek::getChannelValue))(0); }
};
// Body (diagonal) inertia of one primitive at its own center, full masses.
G3D::Vector3 prim_inertia(const PgsShape& s, float m) {
    if (s.sphere) { const float i = 0.4f * m * s.half.x * s.half.x; return G3D::Vector3(i, i, i); }
    const G3D::Vector3 f = s.half * 2.0f;
    return G3D::Vector3(m * (f.y*f.y + f.z*f.z), m * (f.x*f.x + f.z*f.z), m * (f.x*f.x + f.y*f.y)) / 12.0f;
}

// One pass over world joints, each taken once from its primitive(0) (no dedup set, no world frames:
// pgs_step only uses the cross-assembly ones and recomputes their frames). joints_core cost ~40% of
// a Thrillville PGS tick (count + fill passes, unordered_set dedup).
const std::vector<RcWorld2008Joint>& pgs_joints(RBX::World* world) {
    static std::vector<RcWorld2008Joint> out;
    out.clear();
    const G3D::Array<RBX::Primitive*>& primitives = world->getPrimitives();
    for (int i = 0; i < primitives.size(); ++i) {
        RBX::Primitive* primitive = primitives[i];
        if (!primitive) continue;
        for (int j = 0; j < primitive->getNumJoints2(); ++j) {
            RBX::Joint* joint = primitive->getJoint(j);
            if (!joint || joint->getPrimitive(0) != primitive || !joint->getPrimitive(1)) continue;
            RcWorld2008Joint dst{};
            dst.joint_id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(joint));
            dst.primitive_a = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(primitive));
            dst.primitive_b = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(joint->getPrimitive(1)));
            dst.type = static_cast<uint32_t>(joint->getJointType());
            if (dst.type == RBX::Joint::MOTOR_JOINT) {
                RBX::MotorJoint* motor = static_cast<RBX::MotorJoint*>(joint);
                dst.motor_enabled = 1;
                dst.motor_desired_angle = motor->desiredAngle;
                dst.motor_max_velocity = motor->maxVelocity;
                dst.motor_current_angle = motor->getCurrentAngle();
            }
            out.push_back(dst);
        }
    }
    return out;
}
int pgs_step(RBX::World* world, float dt, const std::vector<MoverRec>& movers,
             const std::unordered_set<uint32_t>& skip_ids, const std::vector<LocoAccel>& accels) {
    g_pgs_all_asleep = false;
    // One snapshot pass into last tick's capacity; a second only when the world grew.
    static std::vector<RcWorld2008Primitive> prims;
    uint32_t pcount = 0;
    if (prims.empty()) prims.resize(1);
    if (!snapshot_core(world, prims.data(), static_cast<uint32_t>(prims.size()), &pcount, true)) {
        if (pcount <= prims.size()) return -1;
        prims.resize(pcount);
        if (!snapshot_core(world, prims.data(), pcount, &pcount, true)) return -1;
    }
    if (!pcount) return -1;
    const std::vector<RcWorld2008Joint>& joints = pgs_joints(world);
    const float gravity = RBX::Constants::getKmsGravity().y * 20.0f;

    // ---- bodies: group primitives by assembly ----
    std::vector<PgsBody> bodies(1);              // [0] = static
    std::vector<PgsShape> shapes(pcount);
    // Per tick, static to keep their buckets between ticks.
    static std::unordered_map<uint32_t, uint32_t> body_of_asm;   // assembly id -> body index
    static std::unordered_map<uint32_t, uint32_t> shape_of_prim; // primitive id -> shape index
    static std::unordered_set<uint32_t> static_asm;
    body_of_asm.clear(); shape_of_prim.clear(); static_asm.clear();
    body_of_asm.reserve(pcount); shape_of_prim.reserve(pcount);
    for (uint32_t pi = 0; pi < pcount; ++pi) {
        const RcWorld2008Primitive& p = prims[pi];
        if (p.anchored || p.mass <= 0.f || skip_ids.count(p.primitive_id)) static_asm.insert(p.assembly_id ? p.assembly_id : p.primitive_id);
    }
    for (uint32_t i = 0; i < pcount; ++i) {
        const RcWorld2008Primitive& p = prims[i];
        PgsShape& s = shapes[i];
        s.prim = &p;
        s.pos = vec3(p.position);
        for (int r = 0; r < 3; ++r) for (int c = 0; c < 3; ++c) s.rot[r][c] = p.rotation[r * 3 + c];
        s.sphere = p.geometry_type == 1;
        // ponytail: cylinders (geometry 4) and wedges collide as boxes; add
        // cylinder/wedge narrowphase if rolling cylinders matter.
        if (p.geometry_type == 4) s.half = G3D::Vector3(p.size[1] * 0.5f, p.size[0] * 0.5f, p.size[2] * 0.5f);
        else if (s.sphere) s.half = G3D::Vector3(p.size[0] * 0.5f, p.size[0] * 0.5f, p.size[0] * 0.5f);
        else s.half = G3D::Vector3(p.size[0] * 0.5f, p.size[1] * 0.5f, p.size[2] * 0.5f);
        float e3[3];
        for (int r = 0; r < 3; ++r)
            e3[r] = std::fabs(s.rot[r][0]) * s.half.x + std::fabs(s.rot[r][1]) * s.half.y + std::fabs(s.rot[r][2]) * s.half.z;
        const G3D::Vector3 ext(e3[0], e3[1], e3[2]);
        s.lo = s.pos - ext; s.hi = s.pos + ext;
        const uint32_t key = p.assembly_id ? p.assembly_id : p.primitive_id;
        uint32_t bi = 0;
        if (!static_asm.count(key)) {
            auto it = body_of_asm.find(key);
            if (it == body_of_asm.end()) { bi = static_cast<uint32_t>(bodies.size()); bodies.emplace_back(); body_of_asm.emplace(key, bi); }
            else bi = it->second;
            PgsBody& b = bodies[bi];
            b.mass += p.mass;
            b.com += s.pos * p.mass;
        }
        s.body = bi;
        shape_of_prim.emplace(p.primitive_id, i);
    }
    for (size_t bi = 1; bi < bodies.size(); ++bi) bodies[bi].com /= bodies[bi].mass;
    // Inertia about the assembly center + root/velocity from the root primitive.
    for (uint32_t i = 0; i < pcount; ++i) {
        const PgsShape& s = shapes[i];
        if (!s.body) continue;
        PgsBody& b = bodies[s.body];
        const RcWorld2008Primitive& p = prims[i];
        const G3D::Vector3 Ib = prim_inertia(s, p.mass);
        const G3D::Vector3 dd = s.pos - b.com;
        const float d2 = dd.dot(dd), da[3] = {dd.x, dd.y, dd.z};
        const int rr[6] = {0, 1, 2, 0, 0, 1}, cc[6] = {0, 1, 2, 1, 2, 2};
        for (int k = 0; k < 6; ++k) {
            const int r = rr[k], c = cc[k];
            float v = s.rot[r][0] * Ib.x * s.rot[c][0] + s.rot[r][1] * Ib.y * s.rot[c][1] + s.rot[r][2] * Ib.z * s.rot[c][2];
            v += p.mass * ((r == c ? d2 : 0.f) - da[r] * da[c]);
            b.I[k] += v;
        }
        RBX::Primitive* prim = reinterpret_cast<RBX::Primitive*>(static_cast<uintptr_t>(p.primitive_id));
        if (assembly_root(prim) == prim || !b.has_root) {
            b.has_root = assembly_root(prim) == prim;
            b.root = p.primitive_id;
            b.root_pos = s.pos; b.root_rot = s.rot;
            b.angvel = vec3(p.angular_velocity);
            b.vel = vec3(p.linear_velocity) + b.angvel.cross(b.com - s.pos);
        }
    }
    for (size_t bi = 1; bi < bodies.size(); ++bi) {
        PgsBody& b = bodies[bi];
        sym_inverse(b.I, b.invI);
        // Sleep state: wake on external teleport / velocity change.
        auto rit = g_pgs_rest.find(b.root);
        b.awake = true;
        if (rit != g_pgs_rest.end() && rit->second.ticks >= kPgsSleepTicks) {
            const G3D::Vector3 last = vec3(rit->second.pos);
            if ((last - b.root_pos).magnitude() < 0.01f && b.vel.magnitude() < 0.5f && b.angvel.magnitude() < 0.5f) b.awake = false;
            else rit->second.ticks = 0;
        }
        b.ivel = b.vel + G3D::Vector3(0, gravity * dt, 0);
        b.iangvel = b.angvel;
    }
    const auto wake = [&bodies](uint32_t bi) {
        if (!bi || bodies[bi].awake) return false;
        bodies[bi].awake = true;
        g_pgs_rest[bodies[bi].root].ticks = 0;
        return true;
    };
    const auto body_of = [&shapes](uint32_t pid) -> int64_t {
        auto it = shape_of_prim.find(pid);
        return it == shape_of_prim.end() ? -1 : shapes[it->second].body;
    };
    for (const MoverRec& rec : movers) {
        auto it = shape_of_prim.find(rec.prim);
        if (it == shape_of_prim.end() || !shapes[it->second].body) continue;
        const uint32_t bi = shapes[it->second].body;
        PgsBody& b = bodies[bi];
        wake(bi);
        const RcWorld2008Primitive* p = shapes[it->second].prim;
        G3D::Matrix3 rot; for (int r = 0; r < 3; ++r) for (int c = 0; c < 3; ++c) rot[r][c] = p->rotation[r * 3 + c];
        G3D::Vector3 dv, dw;
        const G3D::Vector3 ppos = vec3(p->position);
        mover_deltas(rec, ppos, b.vel + b.angvel.cross(ppos - b.com), b.angvel, rot, b.mass, dt, dv, dw);
        b.ivel += dv;
        b.iangvel += dw;
    }
    std::vector<char> upright(bodies.size(), 0);  // balancing characters: tip rate capped below
    for (const LocoAccel& la : accels) {
        const bool idle = la.accel.dot(la.accel) == 0.f && la.torque.dot(la.torque) == 0.f;
        for (const LocoAccel::Part& part : la.parts) {
            const int64_t bi = body_of(part.prim);
            if (bi <= 0) continue;
            PgsBody& b = bodies[bi];
            if (idle && !b.awake) continue;
            wake(static_cast<uint32_t>(bi));
            upright[bi] = 1;
            b.ivel += part.force * (dt / b.mass);
            // One rigid body here: the part force's lever arm about the COM is
            // torque too (split_locomotion's parallel-axis share; without it
            // upright/yaw control got ~1/4 of its torque and the body tipped).
            const G3D::Vector3 torque = part.torque + (shapes[shape_of_prim[part.prim]].pos - b.com).cross(part.force);
            b.iangvel += sym_mul(b.invI, torque) * dt;
        }
    }

    // Jointed bodies sleep and wake together.
    for (int pass = 0; pass < 3; ++pass) {
        bool changed = false;
        for (const RcWorld2008Joint& j : joints) {
            const int64_t ia = body_of(j.primitive_a), ib = body_of(j.primitive_b);
            if (ia < 0 || ib < 0 || ia == ib) continue;
            if (ia && ib && bodies[ia].awake != bodies[ib].awake) changed |= wake(static_cast<uint32_t>(bodies[ia].awake ? ib : ia));
        }
        if (!changed) break;
    }
    // Jointed primitive pairs never collide with each other (2008 kernel too).
    std::unordered_set<uint64_t> jointed;
    for (const RcWorld2008Joint& j : joints)
        jointed.insert((static_cast<uint64_t>(std::min(j.primitive_a, j.primitive_b)) << 32) | std::max(j.primitive_a, j.primitive_b));
    // ---- contacts: sorted sweep (x) of awake shapes against all shapes ----
    // Two sweep tiers by x extent: the query window reaches back by its tier's max extent, so one
    // 60-stud part no longer widens every brick's window (Thrillville: contacts were ~50% of a tick).
    std::vector<uint32_t> order[2];
    std::vector<uint32_t> big;               // huge shapes (baseplates) checked separately
    float max_ext[2] = {0.f, 0.f};
    for (uint32_t i = 0; i < pcount; ++i) {
        if (!prims[i].can_collide) continue;
        const float ex = shapes[i].hi.x - shapes[i].lo.x;
        if (ex > 64.f) { big.push_back(i); continue; }
        const int t = ex > 8.f;
        order[t].push_back(i); max_ext[t] = std::max(max_ext[t], ex);
    }
    for (auto& o : order)
        std::sort(o.begin(), o.end(), [&shapes](uint32_t x, uint32_t y) { return shapes[x].lo.x < shapes[y].lo.x; });
    struct PendingContact { uint32_t a, b, sa, sb; RcPgsContact contact; uint64_t warm_key; float tangent[3]; };
    std::vector<PendingContact> pending;
    std::vector<uint64_t> touch_pairs;
    const auto overlap = [](const PgsShape& x, const PgsShape& y) {
        return x.lo.x <= y.hi.x + kPgsMargin && y.lo.x <= x.hi.x + kPgsMargin && x.lo.y <= y.hi.y + kPgsMargin &&
               y.lo.y <= x.hi.y + kPgsMargin && x.lo.z <= y.hi.z + kPgsMargin && y.lo.z <= x.hi.z + kPgsMargin;
    };
    bool woke = false;
    const auto narrow = [&](uint32_t ia, uint32_t ib) {
        if (ia > ib) std::swap(ia, ib);
        const PgsShape& A = shapes[ia]; const PgsShape& B = shapes[ib];
        const uint32_t pa_id = std::min(A.prim->primitive_id, B.prim->primitive_id);
        const uint32_t pb_id = std::max(A.prim->primitive_id, B.prim->primitive_id);
        const uint64_t pair_key = (static_cast<uint64_t>(pa_id) << 32) | pb_id;
        if (jointed.count(pair_key)) return;
        PgsPoint pts[8]; G3D::Vector3 n;
        const int np = (A.sphere || B.sphere) ? sphere_contact(A, B, n, pts) : box_box(A, B, n, pts);
        if (!np) return;
        PgsBody& BA = bodies[A.body]; PgsBody& BB = bodies[B.body];
        // Wake a sleeping body touched by an awake moving one.
        for (int side = 0; side < 2; ++side) {
            const uint32_t me = side ? B.body : A.body, other = side ? A.body : B.body;
            if (me && !bodies[me].awake && other && bodies[other].awake &&
                (bodies[other].ivel - bodies[me].vel).magnitude() + bodies[other].iangvel.magnitude() * 2.f > 1.0f)
                woke |= wake(me);
        }
        touch_pairs.push_back(pair_key);
        for (int k = 0; k < np; ++k) {
            PendingContact pc{};
            pc.a = A.body; pc.b = B.body; pc.sa = ia; pc.sb = ib;
            RcPgsContact& c = pc.contact;
            store3(c.normal, n.unit());
            store3(c.point_a, pts[k].point_a);
            c.depth = pts[k].depth;
            store3(c.center_a, A.body ? BA.com : A.pos); store3(c.center_b, B.body ? BB.com : B.pos);
            if (A.body) { store3(c.linear_a, BA.vel); store3(c.angular_a, BA.angvel); store3(c.integrated_linear_a, BA.ivel); store3(c.integrated_angular_a, BA.iangvel); }
            if (B.body) { store3(c.linear_b, BB.vel); store3(c.angular_b, BB.angvel); store3(c.integrated_linear_b, BB.ivel); store3(c.integrated_angular_b, BB.iangvel); }
            c.friction = 0.5f * (A.prim->friction + B.prim->friction);
            c.restitution = std::min(1.f, std::max(0.f, 0.5f * (A.prim->elasticity + B.prim->elasticity)));
            pc.warm_key = pair_key ^ (static_cast<uint64_t>(pts[k].feature + 1) * 0x9E3779B97F4A7C15ULL);
            auto wit = g_pgs_warm.find(pc.warm_key);
            if (wit != g_pgs_warm.end())
                for (int j = 0; j < 3; ++j) {
                    c.cached_tangent[j] = wit->second.tangent[j];
                    c.velocity_impulses[j] = wit->second.velImp[j];
                    c.position_impulses[j] = wit->second.posImp[j];
                }
            pending.push_back(pc);
        }
    };
    for (int pass = 0; pass < 4; ++pass) {
        pending.clear(); touch_pairs.clear(); woke = false;
        const auto live = [&bodies, &shapes](uint32_t i) { return shapes[i].body && bodies[shapes[i].body].awake; };
        const auto consider = [&](uint32_t i, uint32_t j) {
            // i is an awake dynamic shape; process each pair once.
            if (shapes[i].body == shapes[j].body) return;
            if (live(j) && j < i) return;
            if (!overlap(shapes[i], shapes[j])) return;
            narrow(i, j);
        };
        // Big shapes (thousands on Thrillville) search the few awake shapes, not the reverse.
        std::vector<uint32_t> awake_order;
        float awake_ext = 0.f;
        for (uint32_t i = 0; i < pcount; ++i)
            if (prims[i].can_collide && live(i)) { awake_order.push_back(i); awake_ext = std::max(awake_ext, shapes[i].hi.x - shapes[i].lo.x); }
        std::sort(awake_order.begin(), awake_order.end(), [&shapes](uint32_t x, uint32_t y) { return shapes[x].lo.x < shapes[y].lo.x; });
        for (uint32_t j : big) {
            const PgsShape& b = shapes[j];
            auto it = std::lower_bound(awake_order.begin(), awake_order.end(), b.lo.x - awake_ext - kPgsMargin,
                                       [&shapes](uint32_t x, float v) { return shapes[x].lo.x < v; });
            for (; it != awake_order.end() && shapes[*it].lo.x <= b.hi.x + kPgsMargin; ++it)
                if (*it != j) consider(*it, j);
        }
        for (uint32_t i : awake_order) {
            const PgsShape& s = shapes[i];
            // order entries with lo.x in [s.lo.x - max_ext - margin, s.hi.x + margin]
            for (int t = 0; t < 2; ++t) {
                auto lo_it = std::lower_bound(order[t].begin(), order[t].end(), s.lo.x - max_ext[t] - kPgsMargin,
                                              [&shapes](uint32_t x, float v) { return shapes[x].lo.x < v; });
                for (auto it = lo_it; it != order[t].end() && shapes[*it].lo.x <= s.hi.x + kPgsMargin; ++it)
                    if (*it != i) consider(i, *it);
            }
        }
        if (!woke) break;
    }

    // ---- rows: joints first (the kernel requires collisions after joints) ----
    std::vector<RcPgsConstraint> constraints;
    std::vector<RcPgsRow> rows;
    const float inf = std::numeric_limits<float>::infinity();
    const float kBeta = 0.5f;
    const auto add_row = [&rows](const G3D::Vector3& lin, const G3D::Vector3& angA, const G3D::Vector3& angB,
                                 float vel_reaction, float pos_reaction, float lo, float hi) {
        RcPgsRow row{};
        store3(row.body_a, lin * -1.0f); store3(row.body_b, lin);
        store3(row.body_a + 3, angA * -1.0f); store3(row.body_b + 3, angB);
        row.velocity_reaction = vel_reaction; row.position_reaction = pos_reaction;
        row.velocity_min = lo; row.velocity_max = hi;
        row.position_min = lo == 0.f ? 0.f : -std::numeric_limits<float>::infinity();
        row.position_max = std::numeric_limits<float>::infinity();
        row.velocity_sor = row.position_sor = 1.f;
        rows.push_back(row);
    };
    const auto begin_con = [&constraints, &rows](uint32_t a, uint32_t b, uint8_t dims) {
        RcPgsConstraint con{}; con.body_a = a; con.body_b = b;
        con.row_offset = static_cast<uint32_t>(rows.size()); con.dimensions = dims; con.collision = 0;
        constraints.push_back(con);
    };
    for (const RcWorld2008Joint& j : joints) {
        const int64_t fa = body_of(j.primitive_a), fb = body_of(j.primitive_b);
        if (fa < 0 || fb < 0) continue;
        const uint32_t ia = static_cast<uint32_t>(fa), ib = static_cast<uint32_t>(fb);
        if (ia == ib) continue;   // same assembly (rigid) or both static
        const bool weld = j.type == 6 || j.type == 7;
        const bool hinge = (j.type >= 1 && j.type <= 3) || j.type == 8;
        if (!weld && !hinge) continue;   // glue: no rows (documented gap)
        if (!(ia && bodies[ia].awake) && !(ib && bodies[ib].awake)) continue;   // asleep/static pair
        RBX::Joint* joint = reinterpret_cast<RBX::Joint*>(static_cast<uintptr_t>(j.joint_id));
        const G3D::CoordinateFrame w0 = joint->getPrimitive(0)->getCoordinateFrame() * joint->getJointCoord(0);
        const G3D::CoordinateFrame w1 = joint->getPrimitive(1)->getCoordinateFrame() * joint->getJointCoord(1);
        const PgsBody& A = bodies[ia]; const PgsBody& B = bodies[ib];
        const G3D::Vector3 ca = ia ? A.com : w0.translation, cb = ib ? B.com : w1.translation;
        const G3D::Vector3 ra = w0.translation - ca, rb = w1.translation - cb;
        const G3D::Vector3 va = ia ? A.ivel + A.iangvel.cross(ra) : G3D::Vector3::zero();
        const G3D::Vector3 vb = ib ? B.ivel + B.iangvel.cross(rb) : G3D::Vector3::zero();
        const G3D::Vector3 wa = ia ? A.iangvel : G3D::Vector3::zero(), wb = ib ? B.iangvel : G3D::Vector3::zero();
        const G3D::Vector3 err = w1.translation - w0.translation;
        const G3D::Vector3 ax3[3] = {G3D::Vector3(1,0,0), G3D::Vector3(0,1,0), G3D::Vector3(0,0,1)};
        begin_con(ia, ib, 3);
        for (const G3D::Vector3& ax : ax3)
            add_row(ax, ra.cross(ax), rb.cross(ax), -(vb - va).dot(ax), -kBeta * err.dot(ax), -inf, inf);
        if (weld) {
            G3D::Vector3 e = G3D::Vector3::zero();
            for (int k = 0; k < 3; ++k) e += w0.rotation.getColumn(k).cross(w1.rotation.getColumn(k));
            e *= 0.5f;
            begin_con(ia, ib, 3);
            for (const G3D::Vector3& ax : ax3)
                add_row(G3D::Vector3::zero(), ax, ax, -(wb - wa).dot(ax), -kBeta * e.dot(ax), -inf, inf);
            continue;
        }
        // Hinge: lock the two rotations perpendicular to the axis.
        const G3D::Vector3 axA = w0.rotation.getColumn(2), axB = w1.rotation.getColumn(2);
        G3D::Vector3 t1 = axA.cross(std::fabs(axA.x) < 0.7f ? G3D::Vector3(1, 0, 0) : G3D::Vector3(0, 1, 0)).unit();
        const G3D::Vector3 t2 = axA.cross(t1);
        // RotateJoint coords sit on facing surfaces: coord1's z may point
        // against coord0's. Align before measuring the misalignment.
        const G3D::Vector3 e = axA.cross(axA.dot(axB) < 0.f ? -axB : axB);
        begin_con(ia, ib, 2);
        add_row(G3D::Vector3::zero(), t1, t1, -(wb - wa).dot(t1), -kBeta * e.dot(t1), -inf, inf);
        add_row(G3D::Vector3::zero(), t2, t2, -(wb - wa).dot(t2), -kBeta * e.dot(t2), -inf, inf);
        // Drives: RotateV (3) spins at its UI channel value; Motor (8) moves
        // toward desiredAngle at maxVelocity. DynamicRotateJoint::channelValue
        // is at +0xc4 (set by stepUi 006463f0 from getChannelValue 00645af0).
        float target = 0.f; bool drive = false;
        if (j.type == 3) {
            // RotateVJoint::stepWorld 00645d00 advances channelValue radians per UI step (1/30 s);
            // channelValue = getChannelValue (00645af0), called through the linked engine code
            // rather than a field offset (header and runtime layouts may differ).
            target = RotateJointPeek::channel(static_cast<RBX::RotateJoint*>(joint)) * 30.0f;
            drive = std::isfinite(target) && target != 0.f;
            target = std::max(-200.f, std::min(200.f, target));
        } else if (j.type == 8 && j.motor_enabled && j.motor_max_velocity > 0.f) {
            target = std::max(-j.motor_max_velocity, std::min(j.motor_max_velocity, (j.motor_desired_angle - j.motor_current_angle) * 4.f));
            drive = true;
        }
        if (drive) {
            begin_con(ia, ib, 1);
            // ponytail: unbounded motor torque (impulse cap 1e6); 2008 RotateV
            // has a finite max torque - add it if cars climb walls.
            add_row(G3D::Vector3::zero(), axA, axA, target - (wb - wa).dot(axA), 0.f, -1e6f, 1e6f);
            rows.back().position_min = rows.back().position_max = 0.f;
        }
    }
    std::vector<PendingContact> contacted;
    contacted.reserve(pending.size());
    for (PendingContact& pc : pending) {
        if (pc.a == pc.b) continue;
        RcPgsRow rows3[3];
        if (!rc_pgs2016_contact_rows(&pc.contact, rows3, pc.tangent)) continue;
        RcPgsConstraint con{}; con.body_a = pc.a; con.body_b = pc.b;
        con.row_offset = static_cast<uint32_t>(rows.size()); con.dimensions = 3; con.collision = 1;
        for (const RcPgsRow& r : rows3) rows.push_back(r);
        constraints.push_back(con);
        contacted.push_back(pc);
    }
    std::vector<RcPgsBody> solver_bodies(bodies.size());
    for (size_t i = 1; i < bodies.size(); ++i) {
        RcPgsBody& sb = solver_bodies[i];
        sb.position_mass_ratio = 1.0f;
        if (!bodies[i].awake) continue;
        sb.inverse_mass = 1.0f / bodies[i].mass;
        for (int k = 0; k < 6; ++k) sb.inverse_inertia[k] = bodies[i].invI[k];
    }
    solver_bodies[0].position_mass_ratio = 1.0f;
    if (!constraints.empty()) {
        // 2016 default is 20 iterations; large worlds trade iterations for frame time.
        const uint32_t iterations = rows.size() > 6000 ? 6 : (rows.size() > 2000 ? 10 : 20);
        if (!rc_pgs2016_solve(solver_bodies.data(), static_cast<uint32_t>(solver_bodies.size()),
                              constraints.data(), static_cast<uint32_t>(constraints.size()),
                              rows.data(), static_cast<uint32_t>(rows.size()), iterations)) return -1;
    }
    // Warm-start cache: only contacts alive this tick (bounded size).
    {
        std::unordered_map<uint64_t, PgsWarm> next;
        next.reserve(contacted.size());
        size_t ci = 0;
        for (const RcPgsConstraint& con : constraints) {
            if (!con.collision) continue;
            const PendingContact& pc = contacted[ci++];
            PgsWarm w;
            for (int k = 0; k < 3; ++k) {
                w.tangent[k] = pc.tangent[k];
                w.velImp[k] = rows[con.row_offset + k].velocity_impulse;
                w.posImp[k] = rows[con.row_offset + k].position_impulse;
            }
            next[pc.warm_key] = w;
        }
        g_pgs_warm.swap(next);
    }
    // ---- integrate + write back (assembly roots only) ----
    g_pgs_states.clear();
    bool any_awake = false;
    for (size_t i = 1; i < bodies.size(); ++i) {
        const PgsBody& b = bodies[i];
        if (!b.awake || !b.has_root) continue;
        const RcPgsBody& sb = solver_bodies[i];
        G3D::Vector3 vnew = b.ivel + vec3(sb.velocity_delta), wnew = b.iangvel + vec3(sb.velocity_delta + 3);
        PgsRest& rest = g_pgs_rest[b.root];
        const bool resting = vnew.magnitude() < 0.2f && wnew.magnitude() < 0.2f;
        rest.ticks = resting ? rest.ticks + 1 : 0;
        const bool falling_asleep = rest.ticks >= kPgsSleepTicks;
        if (falling_asleep) { vnew = G3D::Vector3::zero(); wnew = G3D::Vector3::zero(); }
        else any_awake = true;
        const G3D::Vector3 com_new = b.com + vnew * dt + vec3(sb.position_delta);
        G3D::Vector3 dtheta = wnew * dt + vec3(sb.position_delta + 3);
        if (upright[i]) {
            // ponytail: PGS contact impulses are unbounded (2008 connectors are
            // not), so a head-height obstacle flips the character. Cap pitch/roll
            // rate; raise if a script needs a balancing character spun faster.
            const float maxTip = 2.5f, w = std::sqrt(wnew.x * wnew.x + wnew.z * wnew.z);
            if (w > maxTip) { wnew.x *= maxTip / w; wnew.z *= maxTip / w; }
            const float a = std::sqrt(dtheta.x * dtheta.x + dtheta.z * dtheta.z);
            if (a > maxTip * dt) { dtheta.x *= maxTip * dt / a; dtheta.z *= maxTip * dt / a; }
        }
        const float ang = dtheta.magnitude();
        float dq[4] = {0.f, 0.f, 0.f, 1.f};
        if (ang > 1e-9f) { const float sh = std::sin(ang * 0.5f) / ang; dq[0] = dtheta.x * sh; dq[1] = dtheta.y * sh; dq[2] = dtheta.z * sh; dq[3] = std::cos(ang * 0.5f); }
        float qold[4], q[4];
        mat_to_quat(b.root_rot, qold);
        quat_mul(dq, qold, q);
        const float qn = 1.f / std::sqrt(q[0]*q[0] + q[1]*q[1] + q[2]*q[2] + q[3]*q[3]);
        G3D::Matrix3 dR; quat_to_rotation(dq, dR);
        const G3D::Vector3 root_pos = com_new + dR * (b.root_pos - b.com);
        RcJoltState st{};
        store3(st.position, root_pos);
        for (int k = 0; k < 4; ++k) st.rotation[k] = q[k] * qn;
        store3(st.linear_velocity, vnew + wnew.cross(root_pos - com_new));
        store3(st.angular_velocity, wnew);
        store3(rest.pos, root_pos);
        g_pgs_states[b.root] = st;
    }
    g_pgs_all_asleep = !any_awake;
    std::unordered_set<uint32_t> apply_skip = skip_ids;
    for (size_t i = 1; i < bodies.size(); ++i) if (!bodies[i].awake) apply_skip.insert(bodies[i].root);
    const int written = g_pgs_states.empty() ? 0 : apply_core(&g_pgs_states, world, PGS_OPS, &apply_skip, nullptr);
    {   // Touched: fire for contact pairs that began this tick.
        std::set<uint64_t> current(touch_pairs.begin(), touch_pairs.end());
        std::vector<uint32_t> began;
        for (uint64_t key : current)
            if (!g_pgs_active.count(key)) {
                began.push_back(static_cast<uint32_t>(key >> 32));
                began.push_back(static_cast<uint32_t>(key));
            }
        // Pairs involving sleeping bodies are not regenerated; keep them active.
        for (uint64_t key : g_pgs_active) {
            if (current.count(key)) continue;
            const int64_t a = body_of(static_cast<uint32_t>(key >> 32)), b = body_of(static_cast<uint32_t>(key));
            const bool sleeping = a >= 0 && b >= 0 && !(a && bodies[a].awake) && !(b && bodies[b].awake);
            if (sleeping) current.insert(key);
        }
        g_pgs_active.swap(current);
        if (!began.empty()) fire_touches(world, began.data(), static_cast<uint32_t>(began.size() / 2));
    }
    return written;
}
}

// ---- live step hook (World::step in Jolt mode) ----
// One persistent shadow per world, rebuilt when the topology signature
// changes (parts/joints added or removed, anchors, shapes, sizes, materials
// or motor parameters edited). Poses/velocities are not in the signature:
// the shadow carries them between ticks and apply writes them back.
namespace {
void* g_tick_jolt_shadow = nullptr;
void* g_tick_bullet_shadow = nullptr;
uint32_t g_tick_solver = 0;
uintptr_t g_tick_world = 0;
uint64_t g_tick_signature = 0;
unsigned long long g_tick_calls = 0;

uint64_t topology_signature(RBX::World* world, std::vector<RcWorld2008Joint>* current_joints = nullptr) {
    uint64_t h = 1469598103934665603ULL;
    const auto mix = [&h](uint64_t v) { h ^= v; h *= 1099511628211ULL; };
    const auto mixf = [&mix](float f) { uint32_t u; std::memcpy(&u, &f, 4); mix(u); };
    // Runs every 30 ticks; reuse buffers instead of walking the world twice
    // (size query + fill) with fresh allocations each time.
    static std::vector<RcWorld2008Primitive> sig_prims;
    static std::vector<RcWorld2008Joint> sig_joints;
    static std::unordered_map<uint32_t, uint32_t> assembly_key;
    uint32_t count = 0;
    bool filled = false;
    if (!sig_prims.empty()) {
        count = static_cast<uint32_t>(sig_prims.size());
        if (snapshot_core(world, sig_prims.data(), count, &count, false, nullptr, false)) { sig_prims.resize(count); filled = count != 0; }
        else sig_prims.clear();
    }
    if (!filled && snapshot_core(world, nullptr, 0, &count) && count) {
        sig_prims.resize(count);
        if (!snapshot_core(world, sig_prims.data(), count, &count, false, nullptr, false)) return 0;
        sig_prims.resize(count);
    }
    const std::vector<RcWorld2008Primitive>& prims = sig_prims;
    // Assemblies are frequently reallocated by the 2008 clump pipeline even
    // when their members do not change. Hash a stable representative of each
    // membership group, not the transient Assembly pointer.
    assembly_key.clear();
    for (const RcWorld2008Primitive& p : prims) if (p.assembly_id) {
        auto inserted = assembly_key.emplace(p.assembly_id, p.primitive_id);
        if (!inserted.second) inserted.first->second = std::min(inserted.first->second, p.primitive_id);
    }
    for (const RcWorld2008Primitive& p : prims) {
        mix(p.primitive_id); mix(p.assembly_id ? assembly_key[p.assembly_id] : 0); mix(p.geometry_type);
        mix(p.anchored); mix(p.can_collide); mix(p.joint_count);
        for (float s : p.size) mixf(s);
        mixf(p.friction); mixf(p.elasticity);
    }
    uint32_t joints = 0;
    bool joints_filled = false;
    if (!sig_joints.empty()) {
        joints = static_cast<uint32_t>(sig_joints.size());
        if (joints_core(world, sig_joints.data(), joints, &joints, false)) { sig_joints.resize(joints); joints_filled = true; }
        else sig_joints.clear();
    }
    if (!joints_filled) {
        if (!joints_core(world, nullptr, 0, &joints)) return 0;
        sig_joints.resize(joints);
        if (joints && !joints_core(world, sig_joints.data(), joints, &joints, false)) return 0;
        sig_joints.resize(joints);
    }
    const std::vector<RcWorld2008Joint>& joint_list = sig_joints;
    for (const RcWorld2008Joint& j : joint_list) {
        mix(j.joint_id); mix(j.primitive_a); mix(j.primitive_b); mix(j.type);
        // Motor targets are mutable controller inputs, updated in place
        // rather than reconstructing every body whenever an avatar animates.
    }
    if (current_joints) *current_joints = joint_list;
    // Movers are refreshed separately and applied as forces; changing their
    // targets does not change bodies or constraints in either shadow world.
    return h;
}
}

extern "C" unsigned long long rc_world2008_jolt_tick_calls(void) { return g_tick_calls; }

std::vector<MoverRec> g_tick_movers;
std::vector<HumanoidRec> g_tick_humanoids;
std::unordered_set<uint32_t> g_tick_skip;
std::unordered_map<uint32_t, RcJoltState> g_tick_applied;              // last written-back state per prim (skip settled)
struct TickLastPose { float pos[3] = {}; float vel[3] = {}; };
std::unordered_map<uint32_t, TickLastPose> g_tick_last_pos;            // last tick snapshot pose+vel (resync/idle filter)
uint32_t g_tick_since_check = 999;
uint64_t g_tick_joint_shape = 0;
bool g_tick_active_motor = false;
bool g_tick_motor_present = false;
std::vector<RBX::Joint*> g_tick_motor_ptrs;   // Motor/RotateV joints at the last topology check
// Per-tick work lists, built at the topology check and used while joint_shape
// (prim pointers, joint counts, anchor flags) is unchanged. A dense build is a
// few huge welded assemblies: walking all prims/joints every tick cost more
// than the solver.
constexpr int RC_LARGE_ASSEMBLY = 16;
std::vector<RBX::Primitive*> g_tick_live;    // prims snapshotted every tick
std::vector<RBX::Primitive*> g_tick_roots;   // unanchored assembly roots (write-back)
std::vector<uint32_t> g_tick_large_roots;    // indices into g_tick_live: roots whose members are not all in it

// Members of a large rigid assembly only move with their root, so per tick only
// the root is read; character assemblies and mover prims are kept whole.
void build_tick_lists(RBX::World* world) {
    g_tick_live.clear(); g_tick_roots.clear(); g_tick_large_roots.clear();
    const G3D::Array<RBX::Primitive*>& primitives = world->getPrimitives();
    std::unordered_map<const void*, int> members;
    for (int i = 0; i < primitives.size(); ++i)
        if (primitives[i] && !primitives[i]->getAnchor() && primitives[i]->getAssembly()) ++members[primitives[i]->getAssembly()];
    std::unordered_set<uint32_t> keep;
    for (const MoverRec& m : g_tick_movers) keep.insert(m.prim);
    for (const HumanoidRec& h : g_tick_humanoids)
        if (RBX::Primitive* root = reinterpret_cast<RBX::Primitive*>(static_cast<uintptr_t>(h.root_prim)))
            for (int i = 0; i < primitives.size(); ++i)
                if (primitives[i] == root) { members.erase(root->getAssembly()); break; }
    for (int i = 0; i < primitives.size(); ++i) {
        RBX::Primitive* p = primitives[i];
        if (!p) continue;
        const bool mover = keep.count(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p))) != 0;
        if (p->getAnchor()) { if (mover) g_tick_live.push_back(p); continue; }
        const bool root = assembly_root(p) == p;
        if (root) g_tick_roots.push_back(p);
        const auto it = members.find(p->getAssembly());
        const bool large = it != members.end() && it->second > RC_LARGE_ASSEMBLY;
        if (large && !root && !mover) continue;
        if (large && root) g_tick_large_roots.push_back(static_cast<uint32_t>(g_tick_live.size()));
        g_tick_live.push_back(p);
    }
}
uintptr_t g_tick_fail_world = 0;      // last shadow build that failed (kernel fallback)
uint32_t g_tick_fail_mode = 0;
uint64_t g_tick_fail_signature = 0;

struct PendingImpulse {
    uint32_t primitive;
    RBX::SimBody* body;
    G3D::Vector3 linear, angular;
};

const std::vector<PendingImpulse>& collect_pending_impulses(RBX::World* world, uint64_t& joint_shape) {
    static std::vector<PendingImpulse> pending;   // per tick; reuse to avoid churn
    pending.clear();
    const G3D::Array<RBX::Primitive*>& primitives = world->getPrimitives();
    joint_shape = 1469598103934665603ULL;
    for (int i = 0; i < primitives.size(); ++i) {
        RBX::Primitive* p = primitives[i];
        joint_shape ^= static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
        joint_shape *= 1099511628211ULL;
        joint_shape ^= p ? static_cast<uint32_t>(p->getNumJoints2()) * 2u + (p->getAnchor() ? 1u : 0u) : 0;
        joint_shape *= 1099511628211ULL;
    }
    // Only root bodies take impulses: with unchanged topology the cached
    // assembly roots are enough (this scan was 13% of a dense-map tick).
    const bool cached = joint_shape == g_tick_joint_shape && !g_tick_roots.empty();
    const int candidates = cached ? static_cast<int>(g_tick_roots.size()) : primitives.size();
    for (int i = 0; i < candidates; ++i) {
        RBX::Primitive* p = cached ? g_tick_roots[i] : primitives[i];
        if (!p || p->getAnchor() || !p->getBody()) continue;
        RBX::Body* body = p->getBody();
        if (body->getParent() || body->getRoot() != body) continue;
        // Body2008's simBody is private; its Wasm layout is verified by the
        // same browser-header profile used to compile this adapter (+0x2c).
        // SimBody layout pinned to the engine's (new 0xb4 in Body() 006149c0; impulse +0x9c / rotImpulse +0xa8 per 00612fb0).
        static_assert(sizeof(RBX::SimBody) == 0xb4 && offsetof(RBX::SimBody, impulse) == 0x9c &&
                      offsetof(RBX::SimBody, rotImpulse) == 0xa8, "SimBody layout differs from the engine's");
        RBX::SimBody* sim = *reinterpret_cast<RBX::SimBody**>(reinterpret_cast<char*>(body) + 0x2c);
        // Pointer sanity: inside linear memory, aligned, and back-pointing to this body (SimBody::body +0x0).
        const uintptr_t sim_addr = reinterpret_cast<uintptr_t>(sim);
        if (!sim || (sim_addr & 3) || sim_addr + sizeof(RBX::SimBody) > __builtin_wasm_memory_size(0) * 65536u ||
            sim->body != body) continue;
        const G3D::Vector3 linear = sim->impulse, angular = sim->rotImpulse;
        if (!std::isfinite(linear.x + linear.y + linear.z + angular.x + angular.y + angular.z)) continue;
        if (linear.dot(linear) == 0.f && angular.dot(angular) == 0.f) continue;
        pending.push_back({static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)), sim, linear, angular});
    }
    return pending;
}

bool apply_pending_impulses(void* shadow, const TickOps& ops, const std::vector<PendingImpulse>& pending, float dt) {
    bool applied = false;
    for (const PendingImpulse& impulse : pending) {
        float f[3];
        if (impulse.linear.dot(impulse.linear) > 0.f) {
            put3(f, impulse.linear * (1.f / dt));
            if (ops.add_force(shadow, impulse.primitive, f)) {
                impulse.body->impulse = G3D::Vector3::zero();
                applied = true;
            }
        }
        if (impulse.angular.dot(impulse.angular) > 0.f) {
            put3(f, impulse.angular * (1.f / dt));
            if (ops.add_torque(shadow, impulse.primitive, f)) {
                impulse.body->rotImpulse = G3D::Vector3::zero();
                applied = true;
            }
        }
    }
    return applied;
}

// Primitive ids whose write-back the shadow must not overwrite: in
// multiplayer the server owns character physics and the receiver drives
// Humanoid assemblies; shadow gravity/locomotion absence would fight it
// (character loaded but frozen). Solo keeps shadow authority (locomotion
// then depends on resync of controller-written velocities).
// MP client: the 2008 Replicator overwrites every prim it receives physics
// for, and the server sends physics for everything except client characters,
// so a client owns only its local character's assembly. Every other unanchored
// prim is skipped too; resync makes the shadow follow the replicated poses
// (lane-net 12-13; ownership is not exposed per prim in this build).
std::unordered_set<uint32_t> humanoid_prim_ids(RBX::World* world) {
    std::unordered_set<uint32_t> out;
    if (rbx_play_solo()) return out;
    const G3D::Array<RBX::Primitive*>& primitives = world->getPrimitives();
    const RBX::Instance* context = nullptr;
    for (int i = 0; i < primitives.size() && !context; ++i)
        if (primitives[i]) context = dynamic_cast<RBX::PartInstance*>(primitives[i]->getOwner());
    if (context && RBX::Network::Players::clientIsPresent(context, true)) {
        const RBX::Instance* local = RBX::Network::Players::findLocalCharacter(context);
        for (int i = 0; i < primitives.size(); ++i) {
            RBX::Primitive* prim = primitives[i];
            if (!prim || prim->getAnchor()) continue;
            const RBX::Instance* part = dynamic_cast<RBX::PartInstance*>(prim->getOwner());
            if (local && part && part->isDescendentOf(local)) continue;   // owned: write back
            out.insert(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(prim)));
        }
        return out;
    }
    // Server (no client present): the client-owned characters arrive through
    // the receiver; skip Humanoid assemblies as before.
    std::unordered_map<RBX::Instance*, bool> has_humanoid;   // memoized (see collect_humanoids)
    for (int i = 0; i < primitives.size(); ++i) {
        RBX::Primitive* prim = primitives[i];
        if (!prim) continue;
        RBX::PartInstance* part = dynamic_cast<RBX::PartInstance*>(prim->getOwner());
        if (!part) continue;
        for (RBX::Instance* a = part->getParent(); a; a = a->getParent()) {
            auto it = has_humanoid.find(a);
            bool has = it != has_humanoid.end() ? it->second
                : (has_humanoid[a] = a->findFirstChildByName2("Humanoid", false) != nullptr,
                   has_humanoid[a]);
            if (has) {
                out.insert(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(prim)));
                break;
            }
        }
    }
    return out;
}

extern "C" int rc_world2008_jolt_tick(uintptr_t world_id, float dt) {
    if (!world_id || !std::isfinite(dt) || dt <= 0.f) return 0;
    const uint32_t mode = rc_physics_mode();
    if (mode != RC_PHYSICS_2016_PGS && mode != RC_PHYSICS_JOLT && mode != RC_PHYSICS_BULLET) return 0;
    ++g_tick_calls;
    RBX::World* world = reinterpret_cast<RBX::World*>(world_id);
    uint64_t joint_shape = 0;
    static const std::vector<PendingImpulse> no_pending;
    const std::vector<PendingImpulse>& pending = mode == RC_PHYSICS_2016_PGS
        ? no_pending : collect_pending_impulses(world, joint_shape);
    // Explosions first destroy joints, then queue impulses on the resulting
    // bodies. Rebuild immediately so the impulse reaches the new islands.
    if (!pending.empty() && joint_shape != g_tick_joint_shape) g_tick_since_check = 29;
    if (mode == RC_PHYSICS_2016_PGS) {
        if (g_tick_world != world_id || ++g_tick_since_check >= 30) {
            g_tick_since_check = 0;
            std::vector<MoverRec> collected = collect_movers(world);
            const uint64_t signature = topology_signature(world);
            if (!signature) return -1;
            if (g_tick_world != world_id || signature != g_tick_signature) {
                g_pgs_warm.clear();
                g_pgs_active.clear();
                g_pgs_rest.clear();
                g_tick_world = world_id; g_tick_signature = signature;
            }
            g_tick_movers = std::move(collected);
            g_tick_humanoids = collect_humanoids(world);
            g_tick_skip = humanoid_prim_ids(world);
        }
        {   // Idle fast path: nothing diverged, no dynamic movers, no locomotion.
            uint32_t pcount = 0;
            if (!snapshot_core(world, nullptr, 0, &pcount, true) || !pcount)
                return pgs_step(world, dt, g_tick_movers, g_tick_skip, locomotion_accels(g_tick_humanoids, {}, [](uint32_t) { return G3D::Vector3::zero(); }, [](uint32_t) { return G3D::Vector3::zero(); }, dt));
            std::vector<RcWorld2008Primitive> prims(pcount);
            if (!snapshot_core(world, prims.data(), pcount, &pcount, true)) return -1;
            std::unordered_set<uint32_t> mover_prims;
            for (const MoverRec& m : g_tick_movers) mover_prims.insert(m.prim);
            bool diverged = false, has_dyn_mover = false, any_moving = false;
            for (const RcWorld2008Primitive& p : prims) {
                if (mover_prims.count(p.primitive_id) && !p.anchored && p.mass > 0.f) has_dyn_mover = true;
                if (!p.anchored && p.mass > 0.f &&
                    (p.linear_velocity[0] * p.linear_velocity[0] + p.linear_velocity[1] * p.linear_velocity[1] +
                     p.linear_velocity[2] * p.linear_velocity[2] > 0.25f)) any_moving = true;
                auto it = g_tick_last_pos.find(p.primitive_id);
                if (it == g_tick_last_pos.end()) diverged = true;
                else {
                    const float ex = it->second.pos[0] + p.linear_velocity[0] * dt - p.position[0];
                    const float ey = it->second.pos[1] + p.linear_velocity[1] * dt - p.position[1];
                    const float ez = it->second.pos[2] + p.linear_velocity[2] * dt - p.position[2];
                    const float vx = it->second.vel[0] - p.linear_velocity[0];
                    const float vy = it->second.vel[1] - p.linear_velocity[1];
                    const float vz = it->second.vel[2] - p.linear_velocity[2];
                    if (ex*ex+ey*ey+ez*ez > 1.0f || vx*vx+vy*vy+vz*vz > 25.0f) diverged = true;
                }
                TickLastPose lp;
                lp.pos[0] = p.position[0]; lp.pos[1] = p.position[1]; lp.pos[2] = p.position[2];
                lp.vel[0] = p.linear_velocity[0]; lp.vel[1] = p.linear_velocity[1]; lp.vel[2] = p.linear_velocity[2];
                g_tick_last_pos[p.primitive_id] = lp;
            }
            const std::vector<LocoAccel> accels = locomotion_accels(g_tick_humanoids, prims,
                [&prims](uint32_t pid) { for (const auto& p : prims) if (p.primitive_id == pid) return vec3(p.linear_velocity); return G3D::Vector3::zero(); },
                [&prims](uint32_t pid) { for (const auto& p : prims) if (p.primitive_id == pid) return vec3(p.angular_velocity); return G3D::Vector3::zero(); }, dt);
            if (g_pgs_all_asleep && !diverged && !has_dyn_mover && !any_moving && accels_idle(accels)) return 0;
            return pgs_step(world, dt, g_tick_movers, g_tick_skip, accels);
        }
    }
    // The last shadow build failed (unsupported topology, e.g. glue joints),
    // so World::step runs the kernel. Rebuilding (O(world) snapshot + create
    // + destroy) on every tick cost ~0.7-1 s/frame on Thrillville; retry
    // only when the 30-tick signature check sees a different topology.
    if (g_tick_fail_world == world_id && g_tick_fail_mode == mode && ++g_tick_since_check < 30) return -1;
    const TickOps& ops = (mode == RC_PHYSICS_BULLET) ? BULLET_OPS : JOLT_OPS;
    void*& slot = (mode == RC_PHYSICS_BULLET) ? g_tick_bullet_shadow : g_tick_jolt_shadow;
    // Topology signature + mover/skip collection are O(world) snapshots:
    // recheck every 30 ticks instead of every substep (initial replication
    // streams parts in continuously; per-substep rescans starve the pump).
    // New parts appear in the shadow within 30 ticks; resync (every tick)
    // still tracks poses of parts already in the shadow.
    const bool topology_check = !slot || g_tick_world != world_id || g_tick_solver != mode || ++g_tick_since_check >= 30;
    if (topology_check) {
        g_tick_since_check = 0;
        g_tick_joint_shape = joint_shape;
        std::vector<MoverRec> collected = collect_movers(world);
        std::vector<RcWorld2008Joint> current_joints;
        const uint64_t signature = topology_signature(world, &current_joints);
        if (!signature) return -1;
        if (!slot && g_tick_fail_world == world_id && g_tick_fail_mode == mode && signature == g_tick_fail_signature) return -1;
        if (g_tick_world != world_id || !slot || g_tick_solver != mode || signature != g_tick_signature) {
            rc_world2008_jolt_destroy((RcWorld2008Jolt*)g_tick_jolt_shadow);
            rc_world2008_bullet_destroy((RcWorld2008Bullet*)g_tick_bullet_shadow);
            g_tick_jolt_shadow = nullptr; g_tick_bullet_shadow = nullptr;
            g_tick_world = 0; g_tick_signature = 0; g_tick_solver = 0;
            g_tick_movers.clear(); g_tick_skip.clear(); g_tick_applied.clear(); g_tick_last_pos.clear();
            g_tick_motor_present = false;
            // 2008 gravity: Constants::getKmsGravity (-9.81 m/s^2) converted by
            // Units::kmsAccelerationToRbx (x20) = -196.2 studs/s^2.
            const float gravity = RBX::Constants::getKmsGravity().y * 20.0f;
            slot = (mode == RC_PHYSICS_BULLET)
                ? (void*)rc_world2008_bullet_create_world(world_id, gravity)
                : (void*)rc_world2008_jolt_create_world(world_id, gravity);
            if (!slot) { g_tick_fail_world = world_id; g_tick_fail_mode = mode; g_tick_fail_signature = signature; return -1; }
            g_tick_fail_world = 0;
            g_tick_world = world_id; g_tick_signature = signature; g_tick_solver = mode;
        }
        g_tick_movers = std::move(collected);
        g_tick_humanoids = collect_humanoids(world);
        g_tick_skip = humanoid_prim_ids(world);
        g_tick_motor_ptrs.clear();
        for (const RcWorld2008Joint& j : current_joints)
            if (j.type == RBX::Joint::MOTOR_JOINT || j.type == RBX::Joint::ROTATE_V_JOINT)
                g_tick_motor_ptrs.push_back(reinterpret_cast<RBX::Joint*>(static_cast<uintptr_t>(j.joint_id)));
        g_tick_motor_present = !g_tick_motor_ptrs.empty();
        build_tick_lists(world);
    }
    const bool cached = joint_shape == g_tick_joint_shape;   // lists and pointers still valid
    static std::vector<RcWorld2008Joint> motor_joints;   // reused: no per-tick allocation
    uint32_t motor_count = 0;
    if (!g_tick_motor_present) motor_joints.clear();
    if (g_tick_motor_present && joint_shape == g_tick_joint_shape) {
        // Joint set unchanged since the topology check (same prims, same
        // per-prim joint counts): read the cached drives instead of walking
        // every prim's joints each tick (a single RotateV on Crossroads made
        // that walk 5% of a Bullet tick).
        // ponytail: a joint destroyed and another created on the same prims in
        // one tick keeps the hash; the 30-tick recheck is the backstop.
        motor_joints.resize(g_tick_motor_ptrs.size());
        for (size_t k = 0; k < g_tick_motor_ptrs.size(); ++k) fill_motor_joint(g_tick_motor_ptrs[k], motor_joints[k]);
        motor_count = static_cast<uint32_t>(motor_joints.size());
        if (mode == RC_PHYSICS_BULLET)
            rc_world2008_bullet_update_motors((RcWorld2008Bullet*)slot, motor_joints.data(), motor_count);
        else
            rc_world2008_jolt_update_motors((RcWorld2008Jolt*)slot, motor_joints.data(), motor_count);
    } else if (g_tick_motor_present) {
        // One walk when last tick's capacity still fits (the common case).
        if (motor_joints.empty() || !motor_joints_core(world, motor_joints.data(), static_cast<uint32_t>(motor_joints.size()), &motor_count)) {
            if (!motor_joints_core(world, nullptr, 0, &motor_count)) return -1;
            motor_joints.resize(motor_count);
            if (motor_count && !motor_joints_core(world, motor_joints.data(), motor_count, &motor_count)) return -1;
        }
        motor_joints.resize(motor_count);
        if (motor_count) {
            if (mode == RC_PHYSICS_BULLET)
                rc_world2008_bullet_update_motors((RcWorld2008Bullet*)slot, motor_joints.data(), static_cast<uint32_t>(motor_joints.size()));
            else
                rc_world2008_jolt_update_motors((RcWorld2008Jolt*)slot, motor_joints.data(), static_cast<uint32_t>(motor_joints.size()));
        }
    }
    g_tick_active_motor = false;
    for (const RcWorld2008Joint& j : motor_joints)
        if (j.motor_enabled && j.motor_max_velocity > 0.f && std::fabs(j.motor_desired_angle - j.motor_current_angle) > 0.001f) {
            g_tick_active_motor = true;
            break;
        }
    {   // External pose/velocity writes (teleports, explosions, receiver
        // playback) resync shadow bodies, then movers/locomotion forces.
        // Reused buffers: this runs every shadow tick, and a fresh 5000-prim
        // vector plus a sizing walk per tick dominated dense scenes.
        static std::vector<RcWorld2008Primitive> tick_prims;
        static std::vector<RcWorld2008Primitive> tick_diverged;
        static std::unordered_set<uint32_t> tick_mover_prims;
        uint32_t pcount = 0;
        bool filled = false;
        // Full pass on topology ticks (shadow drift of welded members, >1 stud).
        if (cached && !topology_check && !g_tick_live.empty()) {
            pcount = static_cast<uint32_t>(g_tick_live.size());
            tick_prims.resize(pcount);
            filled = snapshot_core(world, tick_prims.data(), pcount, &pcount, true, &g_tick_live) != 0;
            for (size_t k = 0; filled && k < g_tick_large_roots.size(); ++k) {
                const RcWorld2008Primitive& p = tick_prims[g_tick_large_roots[k]];
                const auto it = g_tick_last_pos.find(p.primitive_id);
                if (it == g_tick_last_pos.end()) { filled = false; break; }
                const float ex = it->second.pos[0] + p.linear_velocity[0] * dt - p.position[0];
                const float ey = it->second.pos[1] + p.linear_velocity[1] * dt - p.position[1];
                const float ez = it->second.pos[2] + p.linear_velocity[2] * dt - p.position[2];
                const float vx = it->second.vel[0] - p.linear_velocity[0];
                const float vy = it->second.vel[1] - p.linear_velocity[1];
                const float vz = it->second.vel[2] - p.linear_velocity[2];
                // Teleport/explosion of the assembly: resync every member this tick.
                if (ex * ex + ey * ey + ez * ez > 1.0f || vx * vx + vy * vy + vz * vz > 25.0f) filled = false;
            }
        }
        if (!filled) {
            const uint32_t cap = static_cast<uint32_t>(world->getPrimitives().size());
            tick_prims.resize(cap);
            filled = cap && snapshot_core(world, tick_prims.data(), cap, &pcount, true);
        }
        if (filled) {
            const std::vector<RcWorld2008Primitive>& prims = tick_prims;
            {
                // Divergence filter vs dead-reckoning: pose error OR velocity
                // change (explosions write velocities directly). Settled
                // prims skip shadow state reads entirely.
                std::unordered_set<uint32_t>& mover_prims = tick_mover_prims;
                mover_prims.clear();
                for (const MoverRec& m : g_tick_movers) mover_prims.insert(m.prim);
                std::vector<RcWorld2008Primitive>& diverged = tick_diverged;
                diverged.clear();
                bool has_dyn_mover = false, any_moving = false;
                for (const RcWorld2008Primitive& p : prims) {
                    // Anchored prims never resync (both adapters skip them) and
                    // never count as moving/movers: skip their bookkeeping.
                    if (p.anchored) continue;
                    if (p.mass > 0.f && !mover_prims.empty() && mover_prims.count(p.primitive_id)) has_dyn_mover = true;
                    if (p.mass > 0.f &&
                        (p.linear_velocity[0] * p.linear_velocity[0] + p.linear_velocity[1] * p.linear_velocity[1] +
                         p.linear_velocity[2] * p.linear_velocity[2] > 0.25f)) any_moving = true;
                    auto it = g_tick_last_pos.find(p.primitive_id);
                    bool div = it == g_tick_last_pos.end();
                    if (!div) {
                        const float ex = it->second.pos[0] + p.linear_velocity[0] * dt - p.position[0];
                        const float ey = it->second.pos[1] + p.linear_velocity[1] * dt - p.position[1];
                        const float ez = it->second.pos[2] + p.linear_velocity[2] * dt - p.position[2];
                        const float vx = it->second.vel[0] - p.linear_velocity[0];
                        const float vy = it->second.vel[1] - p.linear_velocity[1];
                        const float vz = it->second.vel[2] - p.linear_velocity[2];
                        div = ex * ex + ey * ey + ez * ez > 1.0f || vx * vx + vy * vy + vz * vz > 25.0f;
                    }
                    if (!div) {
                        // Snapshot-vs-snapshot misses kinematic velocity sets
                        // (donor Humanoid sets torso velocity every Stepped;
                        // snapshot tracks it perfectly while the shadow stays
                        // static and apply keeps overwriting). Compare against
                        // the last applied shadow state instead.
                        auto ait = g_tick_applied.find(p.primitive_id);
                        if (ait != g_tick_applied.end()) {
                            const float vx = ait->second.linear_velocity[0] - p.linear_velocity[0];
                            const float vy = ait->second.linear_velocity[1] - p.linear_velocity[1];
                            const float vz = ait->second.linear_velocity[2] - p.linear_velocity[2];
                            const float ex = ait->second.position[0] - p.position[0];
                            const float ey = ait->second.position[1] - p.position[1];
                            const float ez = ait->second.position[2] - p.position[2];
                            div = vx * vx + vy * vy + vz * vz > 25.0f || ex * ex + ey * ey + ez * ez > 1.0f;
                            // Rotation-only external write (script CFrame): the
                            // kernel no longer holds what apply wrote (> 11 deg).
                            G3D::Matrix3 wrote;
                            quat_to_rotation(ait->second.rotation, wrote);
                            float trace = 0.f;
                            for (int r = 0; r < 3; ++r) for (int c = 0; c < 3; ++c) trace += wrote[r][c] * p.rotation[r * 3 + c];
                            div = div || trace < 2.96f;
                        }
                    }
                    if (div) diverged.push_back(p);
                    TickLastPose lp;
                    lp.pos[0] = p.position[0]; lp.pos[1] = p.position[1]; lp.pos[2] = p.position[2];
                    lp.vel[0] = p.linear_velocity[0]; lp.vel[1] = p.linear_velocity[1]; lp.vel[2] = p.linear_velocity[2];
                    if (it == g_tick_last_pos.end()) g_tick_last_pos.emplace(p.primitive_id, lp);
                    else it->second = lp;
                }
                // An assembly root written from outside (teleport, script
                // CFrame) carries its jointed parts with it: re-pose all of
                // them, or the ones that moved < 1 stud (legs under a turn)
                // wrench the joints and throw the character over.
                if (!diverged.empty()) {
                    std::unordered_set<uint32_t> moved, listed;
                    for (const RcWorld2008Primitive& p : diverged) {
                        listed.insert(p.primitive_id);
                        if (p.assembly_id && g_tick_applied.count(p.primitive_id)) moved.insert(p.assembly_id);
                    }
                    if (!moved.empty())
                        for (const RcWorld2008Primitive& p : prims)
                            if (!p.anchored && moved.count(p.assembly_id) && !listed.count(p.primitive_id)) diverged.push_back(p);
                }
                const std::vector<LocoAccel> accels = locomotion_accels(g_tick_humanoids, prims,
                    [&slot, &ops](uint32_t pid) { RcJoltState st; return ops.get_state(slot, pid, &st) ? vec3(st.linear_velocity) : G3D::Vector3::zero(); },
                    [&slot, &ops](uint32_t pid) { RcJoltState st; return ops.get_state(slot, pid, &st) ? vec3(st.angular_velocity) : G3D::Vector3::zero(); }, dt);
                if (!diverged.empty()) (void)ops.resync(slot, diverged.data(), static_cast<uint32_t>(diverged.size()));
                const bool applied_impulse = apply_pending_impulses(slot, ops, pending, dt);
                // Only skip when the solver itself reports no active body:
                // a body at rest in mid-air has zero velocity but gravity must
                // still run, or the character freezes and never animates.
                const bool any_active = ops.any_active && ops.any_active(slot);
                if (diverged.empty() && !has_dyn_mover && !g_tick_active_motor && !any_moving && !applied_impulse && !any_active && accels_idle(accels)) return 0;   // idle fast path
                apply_movers(slot, ops, prims, g_tick_movers, dt);
                apply_locomotion(slot, ops, accels);
            }
        }
    }
    if (!ops.step(slot, dt, 1)) return -1;
    const int written = apply_core(slot, world, ops, &g_tick_skip, &g_tick_applied,
                                   cached ? &g_tick_roots : nullptr, cached ? &g_tick_motor_ptrs : nullptr);
    if (ops.drain_touches) {
        uint32_t touch_buf[128];
        const uint32_t nt = ops.drain_touches(slot, touch_buf, 64);
        if (nt) fire_touches(world, touch_buf, nt);
    }
    return written;
}
