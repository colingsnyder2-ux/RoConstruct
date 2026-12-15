#pragma once
#include <stdint.h>

// Experimental standalone adapter. Nothing here is wired into the game yet.
// Positions and velocities use the same units chosen by the caller.
typedef struct RcJoltWorld RcJoltWorld;
typedef uint32_t RcJoltBody;
typedef uint32_t RcJoltJoint;
enum { RC_JOLT_INVALID_BODY = 0xffffffffu };
enum { RC_JOLT_INVALID_JOINT = 0xffffffffu };

struct RcJoltState {
    float position[3], rotation[4], linear_velocity[3], angular_velocity[3];
};
struct RcJoltContactEvent {
    RcJoltBody first, second;
    uint32_t began;
    uint32_t sensor;
};

#ifdef __cplusplus
extern "C" {
#endif

RcJoltWorld* rc_jolt_create(float gravity_y);
void rc_jolt_destroy(RcJoltWorld* world);
RcJoltBody rc_jolt_add_box(RcJoltWorld* world, const float half_extent[3],
                           const float position[3], float mass, int is_static);
RcJoltBody rc_jolt_add_sphere(RcJoltWorld* world, float radius, const float position[3], float mass, int is_static);
bool rc_jolt_remove_body(RcJoltWorld* world, RcJoltBody body);
bool rc_jolt_set_velocity(RcJoltWorld* world, RcJoltBody body,
                          const float linear[3], const float angular[3]);
bool rc_jolt_set_pose(RcJoltWorld* world, RcJoltBody body, const float position[3], const float rotation[4]);
bool rc_jolt_set_can_collide(RcJoltWorld* world, RcJoltBody body, bool can_collide);
bool rc_jolt_set_assembly(RcJoltWorld* world, RcJoltBody body, uint32_t assembly);
bool rc_jolt_set_material(RcJoltWorld* world, RcJoltBody body, float friction, float restitution);
RcJoltJoint rc_jolt_add_fixed_joint(RcJoltWorld* world, RcJoltBody first, RcJoltBody second);
RcJoltJoint rc_jolt_add_hinge(RcJoltWorld* world, RcJoltBody first, RcJoltBody second,
                              const float pivot[3], const float axis[3]);
bool rc_jolt_hinge_motor(RcJoltWorld* world, RcJoltJoint joint, bool enabled, float speed, float max_torque);
bool rc_jolt_remove_joint(RcJoltWorld* world, RcJoltJoint joint);
bool rc_jolt_get_state(RcJoltWorld* world, RcJoltBody body, RcJoltState* out);
// Forces/torques accumulate into the next rc_jolt_step only (Jolt clears
// them per update), matching the 2008 kernel's per-step computeForce.
bool rc_jolt_add_force(RcJoltWorld* world, RcJoltBody body, const float force[3]);
bool rc_jolt_add_force_at(RcJoltWorld* world, RcJoltBody body, const float force[3], const float point[3]);
bool rc_jolt_add_torque(RcJoltWorld* world, RcJoltBody body, const float torque[3]);
bool rc_jolt_step(RcJoltWorld* world, float dt, int collision_steps);
bool rc_jolt_any_active(RcJoltWorld* world);
// Bulk creation: bodies added after begin_batch enter the broadphase at rc_jolt_optimize.
void rc_jolt_begin_batch(RcJoltWorld* world);
void rc_jolt_optimize(RcJoltWorld* world);   // commits a batch, rebalances the broadphase
uint32_t rc_jolt_drain_contacts(RcJoltWorld* world, RcJoltContactEvent* events, uint32_t capacity);
#ifdef __cplusplus
}
#endif
