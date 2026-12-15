// BROWSER DEVIATION: opt-in shadow simulation from real 2008 primitives.
// Stepping it never writes to the game world (rc_world2008_jolt_apply in
// world2008_snapshot.cpp is the separate, mode-gated write-back path) and it
// rejects unsupported scene topology.
#include "world2008_jolt.h"
#include "world2008_snapshot.h"
#include "solver_mode.h"
#include <cmath>
#include <memory>
#include <unordered_map>
#include <vector>
#include <cstdio>

struct RcWorld2008Jolt {
    RcJoltWorld* world;
    std::unordered_map<uint32_t, RcJoltBody> bodies;
    std::unordered_map<RcJoltBody, uint32_t> primitive_by_body;
    struct Motor { RcJoltJoint joint; float speed; bool enabled; };
    std::unordered_map<uint32_t, Motor> motors;
    explicit RcWorld2008Jolt(float gravity) : world(rc_jolt_create(gravity)) {}
    ~RcWorld2008Jolt() { rc_jolt_destroy(world); }
};

namespace {
// Convert the 2008 row-major rotation matrix to Jolt's x/y/z/w quaternion.
bool rotation_quaternion(const float* m, float* q) {
    for (int i = 0; i < 9; ++i) if (!std::isfinite(m[i])) return false;
    const float trace = m[0] + m[4] + m[8];
    if (trace > 0.f) {
        float s = std::sqrt(trace + 1.f) * 2.f;
        q[3] = 0.25f*s; q[0] = (m[7]-m[5])/s; q[1] = (m[2]-m[6])/s; q[2] = (m[3]-m[1])/s;
    } else if (m[0] > m[4] && m[0] > m[8]) {
        float s = std::sqrt(1.f + m[0] - m[4] - m[8]) * 2.f;
        q[3] = (m[7]-m[5])/s; q[0] = 0.25f*s; q[1] = (m[1]+m[3])/s; q[2] = (m[2]+m[6])/s;
    } else if (m[4] > m[8]) {
        float s = std::sqrt(1.f + m[4] - m[0] - m[8]) * 2.f;
        q[3] = (m[2]-m[6])/s; q[0] = (m[1]+m[3])/s; q[1] = 0.25f*s; q[2] = (m[5]+m[7])/s;
    } else {
        float s = std::sqrt(1.f + m[8] - m[0] - m[4]) * 2.f;
        q[3] = (m[3]-m[1])/s; q[0] = (m[2]+m[6])/s; q[1] = (m[5]+m[7])/s; q[2] = 0.25f*s;
    }
    for (int i = 0; i < 4; ++i) if (!std::isfinite(q[i])) return false;
    return true;
}
}

namespace {
RcWorld2008Jolt* create_impl(uintptr_t handle, float gravity, bool by_world) {
    if (rc_physics_mode() != RC_PHYSICS_JOLT) { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; }
    const auto snapshot_fn = by_world ? rc_world2008_snapshot_world : rc_world2008_snapshot;
    const auto joints_fn = by_world ? rc_world2008_joints_world : rc_world2008_joints;
    uint32_t count = 0;
    if (!snapshot_fn(handle, nullptr, 0, &count)) { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; }
    std::vector<RcWorld2008Primitive> primitives(count);
    if (count && !snapshot_fn(handle, primitives.data(), count, &count)) { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; }
    uint32_t joint_count = 0;
    if (!joints_fn(handle, nullptr, 0, &joint_count)) { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; }
    std::vector<RcWorld2008Joint> joints(joint_count);
    if (joint_count && !joints_fn(handle, joints.data(), joint_count, &joint_count)) { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; }
    std::unique_ptr<RcWorld2008Jolt> shadow(new RcWorld2008Jolt(gravity));
    if (!shadow->world) { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; }
    rc_jolt_begin_batch(shadow->world);   // one broadphase insert at rc_jolt_optimize
    std::unordered_map<uint32_t, bool> anchored;
    std::unordered_map<uint32_t, uint32_t> components;
    // Fixed joints partition an assembly into rigid islands. Only an island
    // connected to an anchored primitive is static; a hinge may still drive a
    // neighbouring island without making every welded wall dynamic.
    std::unordered_map<uint32_t, uint32_t> fixed_parent;
    for (const RcWorld2008Primitive& p : primitives)
        fixed_parent.emplace(p.primitive_id, p.primitive_id);
    const auto fixed_root = [&fixed_parent](uint32_t id) {
        uint32_t root = id;
        while (fixed_parent.at(root) != root) root = fixed_parent.at(root);
        while (fixed_parent.at(id) != id) {
            const uint32_t next = fixed_parent.at(id);
            fixed_parent[id] = root;
            id = next;
        }
        return root;
    };
    for (const RcWorld2008Joint& j : joints) {
        if ((j.type != 4 && j.type != 6 && j.type != 7) || !fixed_parent.count(j.primitive_a) || !fixed_parent.count(j.primitive_b)) continue;
        const uint32_t a = fixed_root(j.primitive_a), b = fixed_root(j.primitive_b);
        if (a != b) fixed_parent[a] = b;
    }
    std::unordered_map<uint32_t, bool> fixed_anchored;
    for (const RcWorld2008Primitive& p : primitives)
        if (p.anchored) fixed_anchored[fixed_root(p.primitive_id)] = true;
    const auto shadow_static = [&fixed_anchored, &fixed_root](const RcWorld2008Primitive& p) {
        return fixed_anchored.count(fixed_root(p.primitive_id)) != 0;
    };
    for (const RcWorld2008Primitive& p : primitives) {
        if (!p.primitive_id || (p.geometry_type != 1 && p.geometry_type != 2 && p.geometry_type != 4) ||
            (!shadow_static(p) && (!std::isfinite(p.mass) || p.mass <= 0))) { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; }
        RcJoltBody body;
        if (p.geometry_type == 1) {
            if (std::fabs(p.size[0]-p.size[1]) > 0.001f || std::fabs(p.size[0]-p.size[2]) > 0.001f) { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; }
            body = rc_jolt_add_sphere(shadow->world, 0.5f*p.size[0], p.position, p.mass, shadow_static(p));
        } else if (p.geometry_type == 4) {
            float half[3] = {p.size[1]*0.5f, p.size[0]*0.5f, p.size[2]*0.5f};   // cylinder approximated as box in Jolt mode
            body = rc_jolt_add_box(shadow->world, half, p.position, p.mass, shadow_static(p));
        } else {
            float half[3] = {p.size[0]*0.5f, p.size[1]*0.5f, p.size[2]*0.5f};
            body = rc_jolt_add_box(shadow->world, half, p.position, p.mass, shadow_static(p));
        }
        float rotation[4];
        if (body == RC_JOLT_INVALID_BODY || !rotation_quaternion(p.rotation, rotation) ||
            !rc_jolt_set_pose(shadow->world, body, p.position, rotation) ||
            !rc_jolt_set_can_collide(shadow->world, body, p.can_collide != 0) ||
            !rc_jolt_set_assembly(shadow->world, body, p.assembly_id) ||
            !rc_jolt_set_material(shadow->world, body, p.friction, p.elasticity) ||
            (!shadow_static(p) && !rc_jolt_set_velocity(shadow->world, body, p.linear_velocity, p.angular_velocity))) { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; }
        shadow->bodies.emplace(p.primitive_id, body);
        shadow->primitive_by_body.emplace(body, p.primitive_id);
        anchored.emplace(p.primitive_id, shadow_static(p));
        components.emplace(p.primitive_id, p.primitive_id);
    }
    const auto root = [&components](uint32_t id) {
        // Path halving: chained unions were O(n^2) on 10k-part maps.
        for (;;) {
            uint32_t& parent = components.at(id);
            if (parent == id) return id;
            const uint32_t grand = components.at(parent);
            parent = grand;
            id = grand;
        }
    };
    for (const RcWorld2008Joint& joint : joints) {
        auto a = shadow->bodies.find(joint.primitive_a), b = shadow->bodies.find(joint.primitive_b);
        if (a == shadow->bodies.end() || b == shadow->bodies.end()) { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; }
        const bool both_anchored = anchored.at(joint.primitive_a) && anchored.at(joint.primitive_b);
        if (joint.type == 4 || joint.type == 6 || joint.type == 7) { // GLUE / WELD / SNAP -> fixed (glue: rigid until doBreakJoints removes it, which rebuilds the shadow)
            components[root(joint.primitive_a)] = root(joint.primitive_b);
            if (!both_anchored &&
                rc_jolt_add_fixed_joint(shadow->world, a->second, b->second) == RC_JOLT_INVALID_JOINT) { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; }
        } else if (joint.type >= 1 && joint.type <= 3 || joint.type == 8) { // ROTATE*/MOTOR -> hinge
            components[root(joint.primitive_a)] = root(joint.primitive_b);
            if (both_anchored) continue;
            const RcJoltJoint hinge = rc_jolt_add_hinge(shadow->world, a->second, b->second,
                                                        joint.hinge_pivot, joint.hinge_axis);
            if (hinge == RC_JOLT_INVALID_JOINT) { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; }
            if (joint.type == 3 || joint.type == 8) shadow->motors.emplace(joint.joint_id, RcWorld2008Jolt::Motor{hinge, 0.f, false});
            if ((joint.type == 3 || joint.type == 8) && joint.motor_enabled && joint.motor_max_velocity > 0.f) {
                // 2008 MotorJoint::stepUi moves currentAngle toward
                // desiredAngle by at most |maxVelocity| per step. As a Jolt
                // velocity motor: proportional servo capped at maxVelocity.
                const float error = joint.motor_desired_angle - joint.motor_current_angle;
                float speed = error * 4.f;
                if (speed > joint.motor_max_velocity) speed = joint.motor_max_velocity;
                if (speed < -joint.motor_max_velocity) speed = -joint.motor_max_velocity;
                if (speed != 0.f && !rc_jolt_hinge_motor(shadow->world, hinge, true, speed, 10000.f)) { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; }
                if (speed != 0.f) shadow->motors[joint.joint_id] = {hinge, speed, true};
            }
        } else { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; } // anything else: unsupported, never diverge silently
    }
    // Never let a partially mapped rigid assembly fall apart silently.
    std::unordered_map<uint32_t, uint32_t> assembly_roots;
    for (const RcWorld2008Primitive& p : primitives) {
        if (!p.assembly_id) continue;
        auto result = assembly_roots.emplace(p.assembly_id, root(p.primitive_id));
        if (!result.second && result.first->second != root(p.primitive_id)) { static bool logged=false; if(!logged){logged=true; std::fprintf(stderr,"[shadow] create rejected at line %d\n",__LINE__);} return nullptr; }
    }
    rc_jolt_optimize(shadow->world);
    return shadow.release();
}
}

extern "C" void rc_world2008_jolt_update_motors(RcWorld2008Jolt* shadow, const RcWorld2008Joint* joints, uint32_t count) {
    if (!shadow || !joints) return;
    for (uint32_t i = 0; i < count; ++i) {
        const RcWorld2008Joint& j = joints[i];
        auto it = shadow->motors.find(j.joint_id);
        if (it == shadow->motors.end()) continue;
        const bool enabled = j.motor_enabled && j.motor_max_velocity > 0.f;
        const float speed = enabled ? std::max(-j.motor_max_velocity, std::min(j.motor_max_velocity, (j.motor_desired_angle - j.motor_current_angle) * 4.f)) : 0.f;
        if (!std::isfinite(speed) || (it->second.enabled == enabled && std::fabs(it->second.speed - speed) < 0.001f)) continue;
        if (rc_jolt_hinge_motor(shadow->world, it->second.joint, enabled, speed, 10000.f)) {
            it->second.enabled = enabled; it->second.speed = speed;
        }
    }
}

extern "C" RcWorld2008Jolt* rc_world2008_jolt_create(uintptr_t workspace, float gravity) {
    return create_impl(workspace, gravity, false);
}
extern "C" RcWorld2008Jolt* rc_world2008_jolt_create_world(uintptr_t world, float gravity) {
    return create_impl(world, gravity, true);
}
extern "C" void rc_world2008_jolt_destroy(RcWorld2008Jolt* shadow) { delete shadow; }
// True while any body can still integrate (e.g. falling). Bodies resting on the
// ground go to sleep, so a fully asleep world is safe to skip.
extern "C" bool rc_world2008_jolt_any_active(RcWorld2008Jolt* shadow) {
    return shadow && rc_jolt_any_active(shadow->world);
}
extern "C" bool rc_world2008_jolt_step(RcWorld2008Jolt* shadow, float dt, int steps) {
    return shadow && rc_jolt_step(shadow->world, dt, steps);
}
extern "C" bool rc_world2008_jolt_state(RcWorld2008Jolt* shadow, uint32_t primitive, RcJoltState* state) {
    if (!shadow) return false;
    auto it = shadow->bodies.find(primitive);
    return it != shadow->bodies.end() && rc_jolt_get_state(shadow->world, it->second, state);
}
extern "C" bool rc_world2008_jolt_add_force(RcWorld2008Jolt* shadow, uint32_t primitive, const float force[3]) {
    if (!shadow) return false;
    auto it = shadow->bodies.find(primitive);
    return it != shadow->bodies.end() && rc_jolt_add_force(shadow->world, it->second, force);
}
extern "C" bool rc_world2008_jolt_add_force_at(RcWorld2008Jolt* shadow, uint32_t primitive,
                                               const float force[3], const float point[3]) {
    if (!shadow) return false;
    auto it = shadow->bodies.find(primitive);
    return it != shadow->bodies.end() && rc_jolt_add_force_at(shadow->world, it->second, force, point);
}
extern "C" uint32_t rc_world2008_jolt_drain_touches(RcWorld2008Jolt* shadow, uint32_t* out_pairs, uint32_t capacity) {
    if (!shadow || !out_pairs || !capacity) return 0;
    RcJoltContactEvent events[64];
    uint32_t written = 0;
    for (;;) {
        const uint32_t n = rc_jolt_drain_contacts(shadow->world, events, 64);
        if (!n) break;
        for (uint32_t i = 0; i < n && written < capacity; ++i) {
            if (!events[i].began) continue;
            auto a = shadow->primitive_by_body.find(events[i].first), b = shadow->primitive_by_body.find(events[i].second);
            if (a == shadow->primitive_by_body.end() || b == shadow->primitive_by_body.end()) continue;
            out_pairs[written * 2] = a->second;
            out_pairs[written * 2 + 1] = b->second;
            ++written;
        }
        if (n < 64) break;
    }
    return written;
}
extern "C" bool rc_world2008_jolt_add_torque(RcWorld2008Jolt* shadow, uint32_t primitive, const float torque[3]) {
    if (!shadow) return false;
    auto it = shadow->bodies.find(primitive);
    return it != shadow->bodies.end() && rc_jolt_add_torque(shadow->world, it->second, torque);
}

// Re-sync dynamic bodies whose 2008 pose diverged from the shadow (script
// teleports, spawns, receiver writes). Returns 1 if any body was re-posed.
extern "C" int rc_world2008_jolt_resync(RcWorld2008Jolt* shadow,
                                        const RcWorld2008Primitive* prims, uint32_t count) {
    if (!shadow || !prims) return 0;
    int resynced = 0;
    for (uint32_t i = 0; i < count; ++i) {
        const RcWorld2008Primitive& p = prims[i];
        if (p.anchored) continue;
        auto it = shadow->bodies.find(p.primitive_id);
        if (it == shadow->bodies.end()) continue;
        RcJoltState state;
        if (!rc_jolt_get_state(shadow->world, it->second, &state)) continue;
        const float dx = state.position[0] - p.position[0], dy = state.position[1] - p.position[1],
                    dz = state.position[2] - p.position[2];
        const float dvx = state.linear_velocity[0] - p.linear_velocity[0], dvy = state.linear_velocity[1] - p.linear_velocity[1],
                    dvz = state.linear_velocity[2] - p.linear_velocity[2];
        float rotation[4];
        if (!rotation_quaternion(p.rotation, rotation)) continue;
        // Rotation counts too (11 deg): a script CFrame that only turns a
        // part left the shadow body behind while its limbs were re-posed,
        // wrenching the joints and knocking the character over.
        float turn = 0.f;
        for (int k = 0; k < 4; ++k) turn += rotation[k] * state.rotation[k];
        if (dx * dx + dy * dy + dz * dz <= 1.0f && dvx * dvx + dvy * dvy + dvz * dvz <= 25.0f && std::fabs(turn) > 0.995f) continue;
        if (rc_jolt_set_pose(shadow->world, it->second, p.position, rotation) &&
            rc_jolt_set_velocity(shadow->world, it->second, p.linear_velocity, p.angular_velocity))
            ++resynced;
    }
    return resynced;
}
