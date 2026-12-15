#pragma once
#include <stdint.h>
#include "bullet_backend.h"
#include "world2008_snapshot.h"

struct RcWorld2008Bullet;
// Detached Bullet simulation of a 2008 workspace (physics mode 3). Geometry
// type 4 is a cylinder part (diameter in size[0], height along X in size[1]).
// Same topology rules as the Jolt adapter: weld/snap -> fixed, rotate/motor
// -> hinge (+motor), glue/unsupported -> null.
extern "C" RcWorld2008Bullet* rc_world2008_bullet_create(uintptr_t workspace, float gravity);
extern "C" RcWorld2008Bullet* rc_world2008_bullet_create_world(uintptr_t world, float gravity);
extern "C" void rc_world2008_bullet_destroy(RcWorld2008Bullet* shadow);
extern "C" bool rc_world2008_bullet_any_active(RcWorld2008Bullet* shadow);
extern "C" bool rc_world2008_bullet_step(RcWorld2008Bullet* shadow, float dt, int collision_steps);
extern "C" void rc_world2008_bullet_update_motors(RcWorld2008Bullet* shadow, const RcWorld2008Joint* joints, uint32_t count);
extern "C" bool rc_world2008_bullet_state(RcWorld2008Bullet* shadow, uint32_t primitive, RcBulletState* state);
extern "C" int rc_world2008_bullet_resync(RcWorld2008Bullet* shadow,
                                          const RcWorld2008Primitive* prims, uint32_t count);
extern "C" bool rc_world2008_bullet_add_force(RcWorld2008Bullet* shadow, uint32_t primitive, const float force[3]);
extern "C" bool rc_world2008_bullet_add_force_at(RcWorld2008Bullet* shadow, uint32_t primitive,
                                                 const float force[3], const float point[3]);
extern "C" bool rc_world2008_bullet_add_torque(RcWorld2008Bullet* shadow, uint32_t primitive, const float torque[3]);
// Drains began-contact pairs as primitive ids (out_pairs holds 2*capacity ids).
extern "C" uint32_t rc_world2008_bullet_drain_touches(RcWorld2008Bullet* shadow, uint32_t* out_pairs, uint32_t capacity);
