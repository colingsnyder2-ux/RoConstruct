#pragma once
#include <stdint.h>

// Experimental, read-only snapshot of the 2008 physics world. IDs are only
// valid until the world changes; an adapter must reconcile them every step.
struct RcWorld2008Primitive {
    // geometry_type: 1 ball, 2 block, 4 cylinder part (size = diameter,
    // height along X, diameter; encoded by the snapshot from Part.Shape).
    uint32_t primitive_id, assembly_id, geometry_type, anchored, can_collide, joint_count;
    float size[3], position[3], rotation[9], linear_velocity[3], angular_velocity[3];
    float friction, elasticity, mass;
};
// type is RBX::Joint::JointType (1 ROTATE, 2 ROTATE_P, 3 ROTATE_V, 6 WELD,
// 7 SNAP, 8 MOTOR). hinge_pivot/hinge_axis are world-space, taken from
// jointCoord0 in prim0's world frame (RotateJoint::putInKernel 00646550:
// pivot = translation, axis = rotation column 2). motor_* are only set for
// MOTOR_JOINT (8), from MotorJoint::desiredAngle/maxVelocity/currentAngle.
struct RcWorld2008Joint {
    uint32_t joint_id, primitive_a, primitive_b, type;
    float hinge_pivot[3], hinge_axis[3];
    float motor_desired_angle, motor_max_velocity, motor_current_angle;
    uint32_t motor_enabled;
};

// workspace_instance must be a live Instance pointer returned by the private
// engine's tree API. Returns 1 on success, including a zero-capacity size query.
extern "C" int rc_world2008_snapshot(uintptr_t workspace_instance,
    RcWorld2008Primitive* out, uint32_t capacity, uint32_t* count);
extern "C" int rc_world2008_joints(uintptr_t workspace_instance,
    RcWorld2008Joint* out, uint32_t capacity, uint32_t* count);
// World-pointer variants for the World::step hook (no Workspace needed).
extern "C" int rc_world2008_snapshot_world(uintptr_t world,
    RcWorld2008Primitive* out, uint32_t capacity, uint32_t* count);
extern "C" int rc_world2008_joints_world(uintptr_t world,
    RcWorld2008Joint* out, uint32_t capacity, uint32_t* count);
