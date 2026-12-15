#pragma once
#include <stdint.h>
#include "jolt_backend.h"
#include "world2008_snapshot.h"   // RcWorld2008Primitive (resync parameter)

struct RcWorld2008Jolt;
// Creates a detached Jolt simulation of a 2008 workspace's initial state.
// Requires RC_PHYSICS_JOLT (see solver_mode.h); returns null in any other
// physics mode. This does not update the original workspace. Returns null for
// unsupported shapes, glue joints, assemblies or invalid mass rather than
// silently diverging. Weld/snap map to fixed constraints; rotate/motor map
// to hinge constraints (motor joints get a velocity motor toward
// desiredAngle, capped at maxVelocity).
extern "C" RcWorld2008Jolt* rc_world2008_jolt_create(uintptr_t workspace, float gravity);
// Same, addressed by RBX::World* (the World::step hook has no Workspace).
extern "C" RcWorld2008Jolt* rc_world2008_jolt_create_world(uintptr_t world, float gravity);
extern "C" void rc_world2008_jolt_destroy(RcWorld2008Jolt* shadow);
extern "C" bool rc_world2008_jolt_any_active(RcWorld2008Jolt* shadow);
extern "C" bool rc_world2008_jolt_step(RcWorld2008Jolt* shadow, float dt, int collision_steps);
extern "C" void rc_world2008_jolt_update_motors(RcWorld2008Jolt* shadow, const RcWorld2008Joint* joints, uint32_t count);
extern "C" bool rc_world2008_jolt_state(RcWorld2008Jolt* shadow, uint32_t primitive, RcJoltState* state);
// Per-tick force/torque on a shadow body (BodyMover translation in the tick).
extern "C" bool rc_world2008_jolt_add_force(RcWorld2008Jolt* shadow, uint32_t primitive, const float force[3]);
extern "C" bool rc_world2008_jolt_add_force_at(RcWorld2008Jolt* shadow, uint32_t primitive,
                                               const float force[3], const float point[3]);
extern "C" bool rc_world2008_jolt_add_torque(RcWorld2008Jolt* shadow, uint32_t primitive, const float torque[3]);
// Drains began-contact pairs as primitive ids (out_pairs holds 2*capacity ids).
extern "C" uint32_t rc_world2008_jolt_drain_touches(RcWorld2008Jolt* shadow, uint32_t* out_pairs, uint32_t capacity);
// Write-back: copy shadow poses into the real 2008 world the way the live
// receiver does — root/unassembled frames via Primitive::setCoordinateFrame,
// assembled motor arms via solved MotorJoint angles (RevoluteLink
// convention), then a PV refresh. Requires RC_PHYSICS_JOLT. Returns the
// number of root/unassembled primitives written, or -1 on bad arguments /
// wrong mode.
extern "C" int rc_world2008_jolt_apply(RcWorld2008Jolt* shadow, uintptr_t workspace);
extern "C" int rc_world2008_jolt_apply_world(RcWorld2008Jolt* shadow, uintptr_t world);
// Live step: maintain one shadow per world (rebuilt on topology change),
// step it by dt and apply write-back. Called from World::step in Jolt mode.
// Returns primitives written (>= 0), or -1 when the shadow cannot be built
// (unsupported topology) — the caller keeps the 2008 poses then.
extern "C" int rc_world2008_jolt_tick(uintptr_t world, float dt);
// Re-pose dynamic shadow bodies from a fresh snapshot when the 2008 pose
// diverged (script teleports/spawns). Returns bodies re-posed.
extern "C" int rc_world2008_jolt_resync(RcWorld2008Jolt* shadow,
                                        const RcWorld2008Primitive* prims, uint32_t count);
// Number of World::step ticks routed to Jolt so far (diagnostics/tests).
extern "C" unsigned long long rc_world2008_jolt_tick_calls(void);
