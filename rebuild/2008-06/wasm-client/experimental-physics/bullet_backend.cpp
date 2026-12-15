// BROWSER DEVIATION: isolated Bullet backend (Havok-class rigid-body solver,
// physics mode 3); not the proprietary Havok SDK. Mirrors jolt_backend's
// surface so the world2008 adapters share shape.
#include "bullet_backend.h"
#include <btBulletDynamicsCommon.h>
#include <BulletCollision/CollisionShapes/btCylinderShape.h>
#include <cmath>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <vector>

namespace {
bool finite3(const float* v) {
    return v && std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]);
}
btVector3 vec(const float* v) { return btVector3(v[0], v[1], v[2]); }

// RoConstruct reads Bullet's world transforms directly. Avoid copying every
// body into an unused rendering motion state after every solver step.
class RcBulletDiscreteWorld final : public btDiscreteDynamicsWorld {
public:
    RcBulletDiscreteWorld(btDispatcher* dispatcher, btBroadphaseInterface* broadphase,
                          btConstraintSolver* solver, btCollisionConfiguration* configuration)
        : btDiscreteDynamicsWorld(dispatcher, broadphase, solver, configuration) {}
    void synchronizeMotionStates() override {}       // No rendering motion states are read.
    void saveKinematicState(btScalar) override {}   // No kinematic bodies are created.
    void createPredictiveContacts(btScalar) override {}   // Regular contacts + CCD remain enabled.
    // Statics (mass 0) are ISLAND_SLEEPING from addRigidBody on, so only the
    // non-static list can hold an active body (was an O(all bodies) scan).
    bool anyNonStaticActive() const {
        for (int i = 0; i < m_nonStaticRigidBodies.size(); ++i)
            if (m_nonStaticRigidBodies[i]->isActive()) return true;
        return false;
    }
};
void copy3(float* out, const btVector3& v) { out[0] = v.x(); out[1] = v.y(); out[2] = v.z(); }
btQuaternion quat(const float* q) { return btQuaternion(q[0], q[1], q[2], q[3]); }
void copy_quat(float* out, const btQuaternion& q) { out[0] = q.x(); out[1] = q.y(); out[2] = q.z(); out[3] = q.w(); }
// Rotates +Y to +X (Bullet cylinder axis -> 2008 part cylinder axis).
const btQuaternion CYLINDER_ALIGN = btQuaternion(btVector3(0, 0, 1), -3.14159265f * 0.5f);
}

struct RcBulletWorld {
    struct BodyRec {
        btRigidBody* body = nullptr;
        btQuaternion align = btQuaternion(0, 0, 0, 1);
        bool has_align = false;
        uint32_t assembly = 0;
        bool collide = true;
    };
    struct JointRec {
        btTypedConstraint* constraint = nullptr;
        btHingeConstraint* hinge = nullptr;
    };
    btDefaultCollisionConfiguration config;
    btCollisionDispatcher dispatcher{&config};
    btDbvtBroadphase broadphase;
    btSequentialImpulseConstraintSolver solver;
    RcBulletDiscreteWorld world{&dispatcher, &broadphase, &solver, &config};
    struct AssemblyFilter final : btOverlapFilterCallback {
        RcBulletWorld* owner = nullptr;
        bool needBroadphaseCollision(btBroadphaseProxy* a, btBroadphaseProxy* b) const override {
            auto* ba = static_cast<btRigidBody*>(a->m_clientObject);
            auto* bb = static_cast<btRigidBody*>(b->m_clientObject);
            if (ba && bb && owner) {
                const uint32_t ia = reinterpret_cast<uintptr_t>(ba->getUserPointer());
                const uint32_t ib = reinterpret_cast<uintptr_t>(bb->getUserPointer());
                if (ia < owner->assembly_by_body.size() && ib < owner->assembly_by_body.size()) {
                    const uint32_t aa = owner->assembly_by_body[ia], ab = owner->assembly_by_body[ib];
                    if (aa && aa == ab) return false;   // same 2008 assembly: never self-collide
                }
            }
            return (a->m_collisionFilterGroup & b->m_collisionFilterMask) &&
                   (b->m_collisionFilterGroup & a->m_collisionFilterMask);
        }
    } filter;
    std::unordered_map<uint32_t, BodyRec> bodies;
    std::vector<uint32_t> assembly_by_body;   // Dense Bullet body ids; faster broadphase filtering.
    std::unordered_map<uint32_t, JointRec> joints;
    std::vector<btCollisionShape*> shapes;
    std::vector<RcBulletContactEvent> pending;
    std::unordered_set<uint64_t> active_pairs, now_pairs;   // now_pairs: reused per step
    uint32_t next_body = 0, next_joint = 0;
    explicit RcBulletWorld(float gravity) {
        world.setGravity(btVector3(0, gravity, 0));
        // Shadow statics never move after creation (resync skips anchored
        // parts), so only active bodies need per-step AABB updates; the
        // default refreshed every static AABB each step (~15% of a step).
        world.setForceUpdateAllAabbs(false);
        // Restitution cutoff in studs: gravity is 196.2 studs/s^2 (20x Earth),
        // so one 1/120 s step of resting contact already closes at 1.6 studs/s.
        // Bullet's 0.2 default bounced every resting contact (stacks jittered
        // apart). 20 studs/s ~ Jolt's 1 m/s default at the same scale.
        world.getSolverInfo().m_restitutionVelocityThreshold = 20.f;
        // 30 iterations (default 10): at 20x Earth gravity the per-step solver
        // error is 20x what Bullet is tuned for, and an 8-brick stack crept
        // sideways and collapsed. 20 iterations + 2 friction directions still
        // crept over 8 s; 30 settles and sleeps (+~14% Crossroads Bullet CPU).
        world.getSolverInfo().m_numIterations = 30;
        // Match Jolt's material combine (friction sqrt(f1*f2), restitution
        // max): Bullet's default f1*f2 makes 0.3-friction parts slide at
        // 0.09, so stacks crept apart and collapsed (test_pgs_scenes stack).
        gCalculateCombinedFrictionCallback = [](const btCollisionObject* a, const btCollisionObject* b) -> btScalar {
            return btSqrt(btMax(btScalar(0), a->getFriction() * b->getFriction()));
        };
        gCalculateCombinedRestitutionCallback = [](const btCollisionObject* a, const btCollisionObject* b) -> btScalar {
            return btMax(a->getRestitution(), b->getRestitution());
        };
        filter.owner = this;
        broadphase.getOverlappingPairCache()->setOverlapFilterCallback(&filter);
    }
    ~RcBulletWorld() {
        for (auto& kv : joints) world.removeConstraint(kv.second.constraint);
        joints.clear();
        for (auto& kv : bodies) {
            world.removeRigidBody(kv.second.body);
            delete kv.second.body->getMotionState();
            delete kv.second.body;
        }
        bodies.clear();
        for (btCollisionShape* s : shapes) delete s;
    }
    BodyRec* find(RcBulletBody body) {
        auto it = bodies.find(body);
        return it == bodies.end() ? nullptr : &it->second;
    }
    RcBulletBody add_body(btCollisionShape* shape, const float pos[3], float mass, int is_static,
                          bool has_align, float ccd_radius) {
        btTransform tr;
        tr.setIdentity();
        tr.setOrigin(vec(pos));
        if (has_align) tr.setRotation(CYLINDER_ALIGN);
        btVector3 inertia(0, 0, 0);
        if (!is_static) shape->calculateLocalInertia(mass, inertia);
        auto* motion = new btDefaultMotionState(tr);
        btRigidBody::btRigidBodyConstructionInfo info(is_static ? 0.f : mass, motion, shape, inertia);
        auto* body = new btRigidBody(info);
        // Match Jolt's BodyCreationSettings defaults (0.05 linear/angular
        // damping); Bullet's zero damping otherwise lets character limbs
        // oscillate the torso over at speed.
        body->setDamping(0.05f, 0.05f);
        if (next_body == RC_BULLET_INVALID_BODY) { delete motion; delete body; return RC_BULLET_INVALID_BODY; }
        const uint32_t id = next_body++;
        body->setUserPointer(reinterpret_cast<void*>(static_cast<uintptr_t>(id)));
        if (!is_static && ccd_radius > 0.f) {   // CCD against tunneling at explosion velocities
            body->setCcdSweptSphereRadius(ccd_radius);
            body->setCcdMotionThreshold(ccd_radius);
        }
        world.addRigidBody(body);
        shapes.push_back(shape);
        assembly_by_body.push_back(0);
        bodies.emplace(id, BodyRec{body, has_align ? CYLINDER_ALIGN : btQuaternion(0, 0, 0, 1), has_align, 0, true});
        return id;
    }
};

RcBulletWorld* rc_bullet_create(float gravity_y) {
    if (!std::isfinite(gravity_y)) return nullptr;
    return new RcBulletWorld(gravity_y);
}
void rc_bullet_destroy(RcBulletWorld* world) { delete world; }

RcBulletBody rc_bullet_add_box(RcBulletWorld* world, const float half[3], const float pos[3], float mass, int is_static) {
    if (!world || !finite3(half) || !finite3(pos) || half[0] <= 0 || half[1] <= 0 || half[2] <= 0 ||
        (!is_static && (!std::isfinite(mass) || mass <= 0))) return RC_BULLET_INVALID_BODY;
    return world->add_body(new btBoxShape(vec(half)), pos, mass, is_static, false,
                           std::min(half[0], std::min(half[1], half[2])));
}
RcBulletBody rc_bullet_add_sphere(RcBulletWorld* world, float radius, const float pos[3], float mass, int is_static) {
    if (!world || !finite3(pos) || !std::isfinite(radius) || radius <= 0 ||
        (!is_static && (!std::isfinite(mass) || mass <= 0))) return RC_BULLET_INVALID_BODY;
    return world->add_body(new btSphereShape(radius), pos, mass, is_static, false, radius * 0.5f);
}
RcBulletBody rc_bullet_add_cylinder(RcBulletWorld* world, float radius, float half_height,
                                    const float pos[3], float mass, int is_static) {
    if (!world || !finite3(pos) || !std::isfinite(radius) || radius <= 0 ||
        !std::isfinite(half_height) || half_height <= 0 ||
        (!is_static && (!std::isfinite(mass) || mass <= 0))) return RC_BULLET_INVALID_BODY;
    return world->add_body(new btCylinderShape(btVector3(radius, half_height, radius)), pos, mass, is_static, true,
                           std::min(radius, half_height));
}
bool rc_bullet_remove_body(RcBulletWorld* world, RcBulletBody body) {
    if (!world) return false;
    auto it = world->bodies.find(body);
    if (it == world->bodies.end()) return false;
    for (auto jit = world->joints.begin(); jit != world->joints.end();) {
        if (&jit->second.constraint->getRigidBodyA() == it->second.body ||
            &jit->second.constraint->getRigidBodyB() == it->second.body) {
            world->world.removeConstraint(jit->second.constraint);
            delete jit->second.constraint;
            jit = world->joints.erase(jit);
        } else ++jit;
    }
    world->world.removeRigidBody(it->second.body);
    delete it->second.body->getMotionState();
    delete it->second.body;
    if (body < world->assembly_by_body.size()) world->assembly_by_body[body] = 0;
    world->bodies.erase(it);
    return true;
}
bool rc_bullet_set_velocity(RcBulletWorld* world, RcBulletBody body, const float linear[3], const float angular[3]) {
    if (!world || !finite3(linear) || !finite3(angular)) return false;
    auto* rec = world->find(body);
    if (!rec) return false;
    rec->body->setLinearVelocity(vec(linear));
    rec->body->setAngularVelocity(vec(angular));
    rec->body->activate();
    return true;
}
bool rc_bullet_set_pose(RcBulletWorld* world, RcBulletBody body, const float position[3], const float rotation[4]) {
    if (!world || !finite3(position) || !rotation || !std::isfinite(rotation[0]) || !std::isfinite(rotation[1]) ||
        !std::isfinite(rotation[2]) || !std::isfinite(rotation[3])) return false;
    auto* rec = world->find(body);
    if (!rec) return false;
    btQuaternion q = quat(rotation);
    if (q.length2() < 1e-12f) return false;
    if (rec->has_align) q = q * rec->align;
    btTransform tr;
    tr.setIdentity();
    tr.setOrigin(vec(position));
    tr.setRotation(q.normalized());
    rec->body->setWorldTransform(tr);
    rec->body->activate();
    // Statics are not refreshed per step (setForceUpdateAllAabbs(false)).
    if (rec->body->isStaticOrKinematicObject()) world->world.updateSingleAabb(rec->body);
    return true;
}
bool rc_bullet_set_can_collide(RcBulletWorld* world, RcBulletBody body, bool can_collide) {
    auto* rec = world ? world->find(body) : nullptr;
    if (!rec || rec->collide == can_collide) return rec != nullptr;
    world->world.removeRigidBody(rec->body);
    if (can_collide) world->world.addRigidBody(rec->body);
    else world->world.addRigidBody(rec->body, 0, 0);
    rec->collide = can_collide;
    return true;
}
bool rc_bullet_set_assembly(RcBulletWorld* world, RcBulletBody body, uint32_t assembly) {
    auto* rec = world ? world->find(body) : nullptr;
    if (!rec) return false;
    rec->assembly = assembly;
    const uint32_t id = reinterpret_cast<uintptr_t>(rec->body->getUserPointer());
    if (id < world->assembly_by_body.size()) world->assembly_by_body[id] = assembly;
    return true;
}
bool rc_bullet_set_material(RcBulletWorld* world, RcBulletBody body, float friction, float restitution) {
    if (!world || !std::isfinite(friction) || friction < 0 || !std::isfinite(restitution) ||
        restitution < 0 || restitution > 1) return false;
    auto* rec = world->find(body);
    if (!rec) return false;
    rec->body->setFriction(friction);
    rec->body->setRestitution(restitution);
    return true;
}
RcBulletJoint rc_bullet_add_fixed_joint(RcBulletWorld* world, RcBulletBody first, RcBulletBody second) {
    if (!world || first == second || world->next_joint == RC_BULLET_INVALID_JOINT) return RC_BULLET_INVALID_JOINT;
    auto* ra = world->find(first); auto* rb = world->find(second);
    if (!ra || !rb) return RC_BULLET_INVALID_JOINT;
    btTransform frameInA, frameInB;
    frameInA.setIdentity();
    frameInB = rb->body->getWorldTransform().inverse() * ra->body->getWorldTransform();
    auto* constraint = new btFixedConstraint(*ra->body, *rb->body, frameInA, frameInB);
    world->world.addConstraint(constraint);
    const uint32_t id = world->next_joint++;
    world->joints.emplace(id, RcBulletWorld::JointRec{constraint, nullptr});
    return id;
}
RcBulletJoint rc_bullet_add_hinge(RcBulletWorld* world, RcBulletBody first, RcBulletBody second,
                                  const float pivot[3], const float axis[3]) {
    if (!world || first == second || !finite3(pivot) || !finite3(axis) ||
        world->next_joint == RC_BULLET_INVALID_JOINT) return RC_BULLET_INVALID_JOINT;
    auto* ra = world->find(first); auto* rb = world->find(second);
    if (!ra || !rb) return RC_BULLET_INVALID_JOINT;
    btVector3 dir = vec(axis);
    if (!std::isfinite(dir.length2()) || dir.length2() < 1e-12f) return RC_BULLET_INVALID_JOINT;
    dir = dir.normalized();
    const btTransform ta = ra->body->getWorldTransform(), tb = rb->body->getWorldTransform();
    const btVector3 pivot_local_a = ta.invXform(vec(pivot)), pivot_local_b = tb.invXform(vec(pivot));
    const btVector3 axis_local_a = ta.getBasis().inverse() * dir, axis_local_b = tb.getBasis().inverse() * dir;
    auto* hinge = new btHingeConstraint(*ra->body, *rb->body, pivot_local_a, pivot_local_b,
                                        axis_local_a, axis_local_b, false);
    world->world.addConstraint(hinge);
    const uint32_t id = world->next_joint++;
    world->joints.emplace(id, RcBulletWorld::JointRec{hinge, hinge});
    return id;
}
bool rc_bullet_hinge_motor(RcBulletWorld* world, RcBulletJoint joint, bool enabled, float speed, float max_torque) {
    if (!world || !std::isfinite(speed) || !std::isfinite(max_torque) || max_torque < 0) return false;
    auto it = world->joints.find(joint);
    if (it == world->joints.end() || !it->second.hinge) return false;
    it->second.hinge->enableMotor(enabled);
    // btHingeConstraint drives A relative to B; the adapters' convention
    // (Jolt, PGS rows, the 2008 RotateV/Motor) is body 1 relative to body 0.
    it->second.hinge->setMotorTargetVelocity(-speed);
    it->second.hinge->setMaxMotorImpulse(max_torque);
    it->second.constraint->getRigidBodyA().activate();
    it->second.constraint->getRigidBodyB().activate();
    return true;
}
bool rc_bullet_remove_joint(RcBulletWorld* world, RcBulletJoint joint) {
    if (!world) return false;
    auto it = world->joints.find(joint);
    if (it == world->joints.end()) return false;
    world->world.removeConstraint(it->second.constraint);
    delete it->second.constraint;
    world->joints.erase(it);
    return true;
}
bool rc_bullet_get_state(RcBulletWorld* world, RcBulletBody body, RcBulletState* out) {
    if (!world || !out) return false;
    auto* rec = world->find(body);
    if (!rec) return false;
    const btTransform& tr = rec->body->getWorldTransform();
    copy3(out->position, tr.getOrigin());
    btQuaternion q = tr.getRotation();
    if (rec->has_align) q = q * rec->align.inverse();
    copy_quat(out->rotation, q.normalized());
    copy3(out->linear_velocity, rec->body->getLinearVelocity());
    copy3(out->angular_velocity, rec->body->getAngularVelocity());
    return true;
}
bool rc_bullet_add_force(RcBulletWorld* world, RcBulletBody body, const float force[3]) {
    if (!world || !finite3(force)) return false;
    auto* rec = world->find(body);
    if (!rec) return false;
    rec->body->applyCentralForce(vec(force));
    rec->body->activate();
    return true;
}
bool rc_bullet_add_force_at(RcBulletWorld* world, RcBulletBody body, const float force[3], const float point[3]) {
    if (!world || !finite3(force) || !finite3(point)) return false;
    auto* rec = world->find(body);
    if (!rec) return false;
    rec->body->applyForce(vec(force), vec(point) - rec->body->getCenterOfMassPosition());
    rec->body->activate();
    return true;
}
bool rc_bullet_add_torque(RcBulletWorld* world, RcBulletBody body, const float torque[3]) {
    if (!world || !finite3(torque)) return false;
    auto* rec = world->find(body);
    if (!rec) return false;
    rec->body->applyTorque(vec(torque));
    rec->body->activate();
    return true;
}
bool rc_bullet_step(RcBulletWorld* world, float dt, int collision_steps) {
    if (!world || !std::isfinite(dt) || dt <= 0 || collision_steps < 1 || collision_steps > 16) return false;
    world->world.stepSimulation(dt, collision_steps, dt);
    // Contact begin/end from manifold activity diff.
    std::unordered_set<uint64_t>& now = world->now_pairs;
    now.clear();
    btDispatcher* dispatcher = world->world.getDispatcher();
    for (int i = 0; i < dispatcher->getNumManifolds(); ++i) {
        btPersistentManifold* man = dispatcher->getManifoldByIndexInternal(i);
        if (!man || man->getNumContacts() <= 0) continue;
        const uint32_t a = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(man->getBody0()->getUserPointer()));
        const uint32_t b = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(man->getBody1()->getUserPointer()));
        const uint64_t key = (static_cast<uint64_t>(std::min(a, b)) << 32) | std::max(a, b);
        now.insert(key);
        if (!world->active_pairs.count(key))
            world->pending.push_back({std::min(a, b), std::max(a, b), 1, 0});
    }
    for (uint64_t key : world->active_pairs)
        if (!now.count(key))
            world->pending.push_back({static_cast<uint32_t>(key >> 32), static_cast<uint32_t>(key), 0, 0});
    world->active_pairs.swap(now);
    return true;
}
bool rc_bullet_any_active(RcBulletWorld* world) {
    if (!world) return false;
    return world->world.anyNonStaticActive();
}
uint32_t rc_bullet_drain_contacts(RcBulletWorld* world, RcBulletContactEvent* events, uint32_t capacity) {
    if (!world || (!events && capacity)) return 0;
    const uint32_t count = std::min<uint32_t>(capacity, static_cast<uint32_t>(world->pending.size()));
    std::copy_n(world->pending.begin(), count, events);
    world->pending.erase(world->pending.begin(), world->pending.begin() + count);
    return count;
}
