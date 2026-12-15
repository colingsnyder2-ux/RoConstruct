#pragma once
#include <stdint.h>

// Bullet Physics (zlib) backend — the open-source Havok-class rigid-body
// solver behind physics mode 3. API mirrors jolt_backend.h so the world2008
// adapters share shape. Cylinder axis alignment (Bullet Y-axis cylinder to
// the 2008 X-axis part cylinder) is composed transparently in pose get/set.
typedef struct RcBulletWorld RcBulletWorld;
typedef uint32_t RcBulletBody;
typedef uint32_t RcBulletJoint;
enum { RC_BULLET_INVALID_BODY = 0xffffffffu };
enum { RC_BULLET_INVALID_JOINT = 0xffffffffu };

struct RcBulletState {
    float position[3], rotation[4], linear_velocity[3], angular_velocity[3];
};
struct RcBulletContactEvent {
    RcBulletBody first, second;
    uint32_t began;
    uint32_t sensor;
};

#ifdef __cplusplus
extern "C" {
#endif

RcBulletWorld* rc_bullet_create(float gravity_y);
void rc_bullet_destroy(RcBulletWorld* world);
RcBulletBody rc_bullet_add_box(RcBulletWorld* world, const float half_extent[3],
                               const float position[3], float mass, int is_static);
RcBulletBody rc_bullet_add_sphere(RcBulletWorld* world, float radius, const float position[3], float mass, int is_static);
// Cylinder with its axis along +X (2008 part cylinder convention).
RcBulletBody rc_bullet_add_cylinder(RcBulletWorld* world, float radius, float half_height,
                                    const float position[3], float mass, int is_static);
bool rc_bullet_remove_body(RcBulletWorld* world, RcBulletBody body);
bool rc_bullet_set_velocity(RcBulletWorld* world, RcBulletBody body,
                            const float linear[3], const float angular[3]);
bool rc_bullet_set_pose(RcBulletWorld* world, RcBulletBody body, const float position[3], const float rotation[4]);
bool rc_bullet_set_can_collide(RcBulletWorld* world, RcBulletBody body, bool can_collide);
bool rc_bullet_set_assembly(RcBulletWorld* world, RcBulletBody body, uint32_t assembly);
bool rc_bullet_set_material(RcBulletWorld* world, RcBulletBody body, float friction, float restitution);
RcBulletJoint rc_bullet_add_fixed_joint(RcBulletWorld* world, RcBulletBody first, RcBulletBody second);
RcBulletJoint rc_bullet_add_hinge(RcBulletWorld* world, RcBulletBody first, RcBulletBody second,
                                  const float pivot[3], const float axis[3]);
bool rc_bullet_hinge_motor(RcBulletWorld* world, RcBulletJoint joint, bool enabled, float speed, float max_torque);
bool rc_bullet_remove_joint(RcBulletWorld* world, RcBulletJoint joint);
bool rc_bullet_get_state(RcBulletWorld* world, RcBulletBody body, RcBulletState* out);
bool rc_bullet_add_force(RcBulletWorld* world, RcBulletBody body, const float force[3]);
bool rc_bullet_add_force_at(RcBulletWorld* world, RcBulletBody body, const float force[3], const float point[3]);
bool rc_bullet_add_torque(RcBulletWorld* world, RcBulletBody body, const float torque[3]);
bool rc_bullet_step(RcBulletWorld* world, float dt, int collision_steps);
bool rc_bullet_any_active(RcBulletWorld* world);
uint32_t rc_bullet_drain_contacts(RcBulletWorld* world, RcBulletContactEvent* events, uint32_t capacity);
#ifdef __cplusplus
}
#endif
