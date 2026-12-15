// BROWSER DEVIATION: isolated modern solver experiment; not active in games.
#include "jolt_backend.h"
#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/JobSystemSingleThreaded.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/Collision/ContactListener.h>
#include <Jolt/Physics/Collision/GroupFilterTable.h>
#include <Jolt/Physics/Collision/Shape/SubShapeIDPair.h>
#include <Jolt/Physics/Constraints/FixedConstraint.h>
#include <Jolt/Physics/Constraints/HingeConstraint.h>
#include <cmath>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {
using namespace JPH;
constexpr ObjectLayer fixed_layer = 0, moving_layer = 1, fixed_ghost = 2, moving_ghost = 3;
constexpr BroadPhaseLayer fixed_broad(0), moving_broad(1);

class BroadLayers final : public BroadPhaseLayerInterface {
public:
    uint GetNumBroadPhaseLayers() const override { return 2; }
    BroadPhaseLayer GetBroadPhaseLayer(ObjectLayer layer) const override {
        return layer == fixed_layer || layer == fixed_ghost ? fixed_broad : moving_broad;
    }
#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
    const char* GetBroadPhaseLayerName(BroadPhaseLayer layer) const override {
        return layer == fixed_broad ? "fixed" : "moving";
    }
#endif
};
class PairFilter final : public ObjectLayerPairFilter {
public:
    bool ShouldCollide(ObjectLayer a, ObjectLayer b) const override {
        return a == moving_layer || b == moving_layer || a == moving_ghost || b == moving_ghost;
    }
};
class BroadFilter final : public ObjectVsBroadPhaseLayerFilter {
public:
    bool ShouldCollide(ObjectLayer a, BroadPhaseLayer b) const override {
        return a == moving_layer || a == moving_ghost || b == moving_broad;
    }
};
bool finite3(const float* v) {
    return v && std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]);
}
Vec3 vec(const float* v) { return Vec3(v[0], v[1], v[2]); }
void copy3(float* out, Vec3Arg v) { out[0] = v.GetX(); out[1] = v.GetY(); out[2] = v.GetZ(); }
class ContactEvents final : public ContactListener {
public:
    std::vector<RcJoltContactEvent> pending;
    void OnContactAdded(const Body& a, const Body& b, const ContactManifold&, ContactSettings&) override {
        pending.push_back({a.GetID().GetIndexAndSequenceNumber(), b.GetID().GetIndexAndSequenceNumber(),
                           1, uint32_t(a.IsSensor() || b.IsSensor())});
    }
    void OnContactRemoved(const SubShapeIDPair& pair) override {
        pending.push_back({pair.GetBody1ID().GetIndexAndSequenceNumber(), pair.GetBody2ID().GetIndexAndSequenceNumber(), 0, 0});
    }
};
}

struct RcJoltWorld {
    BroadLayers layers;
    BroadFilter broad_filter;
    PairFilter pair_filter;
    JPH::TempAllocatorImpl allocator{32 * 1024 * 1024};   // Dense contact scenes need scratch space.
#ifdef RC_PHYSICS_THREADS
    // pthread-enabled build: solve across worker threads.
    JPH::JobSystemThreadPool jobs{JPH::cMaxPhysicsJobs, JPH::cMaxPhysicsBarriers, 2};
#else
    JPH::JobSystemSingleThreaded jobs{JPH::cMaxPhysicsJobs};
#endif
    JPH::Ref<JPH::GroupFilterTable> assembly_filter{new JPH::GroupFilterTable(1)};
    ContactEvents contact_events;
    JPH::PhysicsSystem system;
    std::unordered_set<uint32_t> bodies;
    struct Joint { uint32_t first, second; JPH::Ref<JPH::Constraint> constraint; };
    std::unordered_map<uint32_t, Joint> joints;
    uint32_t next_joint = 0;
    // Batched creation (rc_jolt_begin_batch .. rc_jolt_optimize): bodies are
    // created outside the broadphase and inserted in one AddBodies call.
    bool batching = false;
    std::vector<JPH::BodyID> pending_static, pending_dynamic;
    explicit RcJoltWorld(float gravity) {
        system.Init(65536, 0, 65536, 16384, layers, broad_filter, pair_filter);   // Retain dense-scene contacts.
        system.SetGravity(JPH::Vec3(0, gravity, 0));
        JPH::PhysicsSettings settings = system.GetPhysicsSettings();
        // Restitution cutoff scaled to studs (gravity 196.2 = 20x Earth): the
        // 1 m/s default sits below one step of resting-contact closing speed
        // (1.6 studs/s at 120 Hz), so stacks bounced and crept apart.
        settings.mMinVelocityForRestitution = 20.f;
        // Speculative contacts stay at Jolt's default: with 0, resting stacks
        // penetrated every step and sank/drifted (test_pgs_scenes stack).
        system.SetPhysicsSettings(settings);
        system.SetContactListener(&contact_events);
    }
    ~RcJoltWorld() {
        for (auto& joint : joints) system.RemoveConstraint(joint.second.constraint);
        joints.clear();
        auto& api = system.GetBodyInterfaceNoLock();
        // Batch removal: one broadphase update instead of one per body.
        std::vector<JPH::BodyID> ids;
        ids.reserve(bodies.size());
        for (uint32_t id : bodies) {
            if (api.IsAdded(JPH::BodyID(id))) ids.push_back(JPH::BodyID(id));
            else api.DestroyBody(JPH::BodyID(id));   // batch never committed (failed build)
        }
        if (!ids.empty()) {
            api.RemoveBodies(ids.data(), static_cast<int>(ids.size()));
            api.DestroyBodies(ids.data(), static_cast<int>(ids.size()));
        }
    }
};

RcJoltWorld* rc_jolt_create(float gravity_y) {
    if (!std::isfinite(gravity_y)) return nullptr;
    static bool initialized = false;
    if (!initialized) {
        JPH::RegisterDefaultAllocator();
        JPH::Factory::sInstance = new JPH::Factory();
        JPH::RegisterTypes();
        initialized = true;
    }
    return new RcJoltWorld(gravity_y);
}
void rc_jolt_destroy(RcJoltWorld* world) { delete world; }

static RcJoltBody add_shape(RcJoltWorld* world, const JPH::Shape* shape, const float pos[3], float mass, int is_static) {
    JPH::BodyCreationSettings settings(shape, JPH::RVec3(pos[0], pos[1], pos[2]), JPH::Quat::sIdentity(),
        is_static ? JPH::EMotionType::Static : JPH::EMotionType::Dynamic, is_static ? fixed_layer : moving_layer);
    if (!is_static) {
        settings.mOverrideMassProperties = JPH::EOverrideMassProperties::CalculateInertia;
        settings.mMassPropertiesOverride.mMass = mass;
    }
    JPH::BodyID id;
    if (world->batching) {
        JPH::Body* body = world->system.GetBodyInterfaceNoLock().CreateBody(settings);
        if (!body) return RC_JOLT_INVALID_BODY;
        id = body->GetID();
        (is_static ? world->pending_static : world->pending_dynamic).push_back(id);
    } else {
        id = world->system.GetBodyInterfaceNoLock().CreateAndAddBody(settings,
            is_static ? JPH::EActivation::DontActivate : JPH::EActivation::Activate);
    }
    if (id.IsInvalid()) return RC_JOLT_INVALID_BODY;
    world->bodies.insert(id.GetIndexAndSequenceNumber());
    return id.GetIndexAndSequenceNumber();
}
RcJoltBody rc_jolt_add_box(RcJoltWorld* world, const float half[3], const float pos[3], float mass, int is_static) {
    if (!world || !finite3(half) || !finite3(pos) || half[0] <= 0 || half[1] <= 0 || half[2] <= 0 ||
        (!is_static && (!std::isfinite(mass) || mass <= 0))) return RC_JOLT_INVALID_BODY;
    JPH::BoxShapeSettings shape(vec(half), 0.0f);
    auto result = shape.Create();
    if (result.HasError()) return RC_JOLT_INVALID_BODY;
    return add_shape(world, result.Get(), pos, mass, is_static);
}
RcJoltBody rc_jolt_add_sphere(RcJoltWorld* world, float radius, const float pos[3], float mass, int is_static) {
    if (!world || !finite3(pos) || !std::isfinite(radius) || radius <= 0 ||
        (!is_static && (!std::isfinite(mass) || mass <= 0))) return RC_JOLT_INVALID_BODY;
    JPH::SphereShapeSettings shape(radius);
    auto result = shape.Create();
    if (result.HasError()) return RC_JOLT_INVALID_BODY;
    return add_shape(world, result.Get(), pos, mass, is_static);
}
bool rc_jolt_remove_body(RcJoltWorld* world, RcJoltBody body) {
    if (!world || !world->bodies.erase(body)) return false;
    for (auto it = world->joints.begin(); it != world->joints.end();) {
        if (it->second.first == body || it->second.second == body) {
            world->system.RemoveConstraint(it->second.constraint);
            it = world->joints.erase(it);
        } else ++it;
    }
    auto& api = world->system.GetBodyInterfaceNoLock();
    api.RemoveBody(JPH::BodyID(body)); api.DestroyBody(JPH::BodyID(body));
    return true;
}
bool rc_jolt_set_velocity(RcJoltWorld* world, RcJoltBody body, const float linear[3], const float angular[3]) {
    if (!world || !world->bodies.count(body) || !finite3(linear) || !finite3(angular)) return false;
    world->system.GetBodyInterfaceNoLock().SetLinearAndAngularVelocity(JPH::BodyID(body), vec(linear), vec(angular));
    return true;
}
bool rc_jolt_set_pose(RcJoltWorld* world, RcJoltBody body, const float position[3], const float rotation[4]) {
    if (!world || !world->bodies.count(body) || !finite3(position) || !rotation ||
        !std::isfinite(rotation[0]) || !std::isfinite(rotation[1]) ||
        !std::isfinite(rotation[2]) || !std::isfinite(rotation[3])) return false;
    JPH::Quat q(rotation[0], rotation[1], rotation[2], rotation[3]);
    if (q.LengthSq() < 1e-12f) return false;
    world->system.GetBodyInterfaceNoLock().SetPositionAndRotation(JPH::BodyID(body),
        JPH::RVec3(position[0], position[1], position[2]), q.Normalized(), JPH::EActivation::Activate);
    return true;
}
bool rc_jolt_set_can_collide(RcJoltWorld* world, RcJoltBody body, bool can_collide) {
    if (!world || !world->bodies.count(body)) return false;
    auto& api = world->system.GetBodyInterfaceNoLock();
    JPH::BodyID id(body);
    const bool fixed = api.GetMotionType(id) == JPH::EMotionType::Static;
    api.SetIsSensor(id, !can_collide);
    api.SetObjectLayer(id, can_collide ? (fixed ? fixed_layer : moving_layer) : (fixed ? fixed_ghost : moving_ghost));
    api.InvalidateContactCache(id);
    return true;
}
bool rc_jolt_set_assembly(RcJoltWorld* world, RcJoltBody body, uint32_t assembly) {
    if (!world || !world->bodies.count(body)) return false;
    auto& api = world->system.GetBodyInterfaceNoLock();
    const auto group = assembly ? assembly : JPH::CollisionGroup::cInvalidGroup;
    api.SetCollisionGroup(JPH::BodyID(body), JPH::CollisionGroup(world->assembly_filter, group, 0));
    api.InvalidateContactCache(JPH::BodyID(body));
    return true;
}
bool rc_jolt_set_material(RcJoltWorld* world, RcJoltBody body, float friction, float restitution) {
    if (!world || !world->bodies.count(body) || !std::isfinite(friction) || friction < 0 ||
        !std::isfinite(restitution) || restitution < 0 || restitution > 1) return false;
    auto& api = world->system.GetBodyInterfaceNoLock();
    api.SetFriction(JPH::BodyID(body), friction);
    api.SetRestitution(JPH::BodyID(body), restitution);
    return true;
}
RcJoltJoint rc_jolt_add_fixed_joint(RcJoltWorld* world, RcJoltBody first, RcJoltBody second) {
    if (!world || first == second || !world->bodies.count(first) || !world->bodies.count(second) ||
        world->next_joint == RC_JOLT_INVALID_JOINT) return RC_JOLT_INVALID_JOINT;
    JPH::FixedConstraintSettings settings;
    settings.mAutoDetectPoint = true;
    JPH::Ref<JPH::Constraint> constraint = world->system.GetBodyInterfaceNoLock().CreateConstraint(
        &settings, JPH::BodyID(first), JPH::BodyID(second));
    if (!constraint) return RC_JOLT_INVALID_JOINT;
    world->system.AddConstraint(constraint);
    const uint32_t id = world->next_joint++;
    world->joints.emplace(id, RcJoltWorld::Joint{first, second, constraint});
    return id;
}
RcJoltJoint rc_jolt_add_hinge(RcJoltWorld* world, RcJoltBody first, RcJoltBody second,
                              const float pivot[3], const float axis[3]) {
    if (!world || first == second || !world->bodies.count(first) || !world->bodies.count(second) ||
        !finite3(pivot) || !finite3(axis) || world->next_joint == RC_JOLT_INVALID_JOINT) return RC_JOLT_INVALID_JOINT;
    JPH::Vec3 direction = vec(axis);
    if (!std::isfinite(direction.LengthSq()) || direction.LengthSq() < 1e-12f) return RC_JOLT_INVALID_JOINT;
    direction = direction.Normalized();
    JPH::HingeConstraintSettings settings;
    settings.mPoint1 = settings.mPoint2 = JPH::RVec3(pivot[0], pivot[1], pivot[2]);
    settings.mHingeAxis1 = settings.mHingeAxis2 = direction;
    settings.mNormalAxis1 = settings.mNormalAxis2 = direction.GetNormalizedPerpendicular();
    JPH::Ref<JPH::Constraint> constraint = world->system.GetBodyInterfaceNoLock().CreateConstraint(
        &settings, JPH::BodyID(first), JPH::BodyID(second));
    if (!constraint) return RC_JOLT_INVALID_JOINT;
    world->system.AddConstraint(constraint);
    const uint32_t id = world->next_joint++;
    world->joints.emplace(id, RcJoltWorld::Joint{first, second, constraint});
    return id;
}
bool rc_jolt_hinge_motor(RcJoltWorld* world, RcJoltJoint joint, bool enabled, float speed, float max_torque) {
    if (!world || !std::isfinite(speed) || !std::isfinite(max_torque) || max_torque < 0) return false;
    auto it = world->joints.find(joint);
    if (it == world->joints.end() || it->second.constraint->GetSubType() != JPH::EConstraintSubType::Hinge) return false;
    auto* hinge = static_cast<JPH::HingeConstraint*>(it->second.constraint.GetPtr());
    hinge->GetMotorSettings().SetTorqueLimit(max_torque);
    hinge->SetTargetAngularVelocity(speed);
    hinge->SetMotorState(enabled ? JPH::EMotorState::Velocity : JPH::EMotorState::Off);
    auto& api = world->system.GetBodyInterfaceNoLock();
    // Uncommitted batch bodies are activated when rc_jolt_optimize adds them.
    if (api.IsAdded(JPH::BodyID(it->second.first))) api.ActivateBody(JPH::BodyID(it->second.first));
    if (api.IsAdded(JPH::BodyID(it->second.second))) api.ActivateBody(JPH::BodyID(it->second.second));
    return true;
}
bool rc_jolt_remove_joint(RcJoltWorld* world, RcJoltJoint joint) {
    if (!world) return false;
    auto it = world->joints.find(joint);
    if (it == world->joints.end()) return false;
    world->system.RemoveConstraint(it->second.constraint);
    world->joints.erase(it);
    return true;
}
bool rc_jolt_get_state(RcJoltWorld* world, RcJoltBody body, RcJoltState* out) {
    if (!world || !out || !world->bodies.count(body)) return false;
    JPH::RVec3 pos; JPH::Quat rot; JPH::Vec3 linear, angular;
    auto& api = world->system.GetBodyInterfaceNoLock();
    api.GetPositionAndRotation(JPH::BodyID(body), pos, rot);
    api.GetLinearAndAngularVelocity(JPH::BodyID(body), linear, angular);
    out->position[0] = float(pos.GetX()); out->position[1] = float(pos.GetY()); out->position[2] = float(pos.GetZ());
    out->rotation[0] = rot.GetX(); out->rotation[1] = rot.GetY(); out->rotation[2] = rot.GetZ(); out->rotation[3] = rot.GetW();
    copy3(out->linear_velocity, linear); copy3(out->angular_velocity, angular);
    return true;
}
bool rc_jolt_add_force(RcJoltWorld* world, RcJoltBody body, const float force[3]) {
    if (!world || !world->bodies.count(body) || !finite3(force)) return false;
    world->system.GetBodyInterfaceNoLock().AddForce(JPH::BodyID(body), vec(force));
    return true;
}
bool rc_jolt_add_force_at(RcJoltWorld* world, RcJoltBody body, const float force[3], const float point[3]) {
    if (!world || !world->bodies.count(body) || !finite3(force) || !finite3(point)) return false;
    world->system.GetBodyInterfaceNoLock().AddForce(JPH::BodyID(body), vec(force), JPH::RVec3(point[0], point[1], point[2]));
    return true;
}
bool rc_jolt_add_torque(RcJoltWorld* world, RcJoltBody body, const float torque[3]) {
    if (!world || !world->bodies.count(body) || !finite3(torque)) return false;
    world->system.GetBodyInterfaceNoLock().AddTorque(JPH::BodyID(body), vec(torque));
    return true;
}
bool rc_jolt_any_active(RcJoltWorld* world) {
    // O(1): Jolt keeps the active list (the old per-body scan was O(world) per tick).
    return world && world->system.GetNumActiveBodies(JPH::EBodyType::RigidBody) > 0;
}
void rc_jolt_begin_batch(RcJoltWorld* world) {
    if (world) world->batching = true;
}
void rc_jolt_optimize(RcJoltWorld* world) {
    if (!world) return;
    auto& api = world->system.GetBodyInterfaceNoLock();
    const auto add = [&api](std::vector<JPH::BodyID>& ids, JPH::EActivation activation) {
        if (ids.empty()) return;
        const auto state = api.AddBodiesPrepare(ids.data(), static_cast<int>(ids.size()));
        api.AddBodiesFinalize(ids.data(), static_cast<int>(ids.size()), state, activation);
        ids.clear();
    };
    add(world->pending_static, JPH::EActivation::DontActivate);
    add(world->pending_dynamic, JPH::EActivation::Activate);
    world->batching = false;
    // Bodies added one by one leave an unbalanced broadphase tree; every
    // later query pays for it (Jolt docs: call after bulk insertion).
    world->system.OptimizeBroadPhase();
}
bool rc_jolt_step(RcJoltWorld* world, float dt, int collision_steps) {
    if (!world || !std::isfinite(dt) || dt <= 0 || collision_steps < 1 || collision_steps > 16) return false;
    return world->system.Update(dt, collision_steps, &world->allocator, &world->jobs) == JPH::EPhysicsUpdateError::None;
}
uint32_t rc_jolt_drain_contacts(RcJoltWorld* world, RcJoltContactEvent* events, uint32_t capacity) {
    if (!world || (!events && capacity)) return 0;
    auto& pending = world->contact_events.pending;
    const uint32_t count = std::min<uint32_t>(capacity, static_cast<uint32_t>(pending.size()));
    std::copy_n(pending.begin(), count, events);
    pending.erase(pending.begin(), pending.begin() + count);
    return count;
}
