#include "jolt_backend.h"
#include <cmath>
#include <cstdio>

int main() {
    RcJoltWorld* world = rc_jolt_create(-9.81f);
    const float ground_half[3] = {10, 0.5f, 10}, ground_pos[3] = {0, -0.5f, 0};
    const float half[3] = {0.5f, 0.5f, 0.5f}, pos[3] = {0, 4, 0};
    const float zero[3] = {0, 0, 0}, angular[3] = {0, 1, 0};
    auto ground = rc_jolt_add_box(world, ground_half, ground_pos, 0, 1);
    auto box = rc_jolt_add_box(world, half, pos, 1, 0);
    if (!world || ground == RC_JOLT_INVALID_BODY || box == RC_JOLT_INVALID_BODY ||
        !rc_jolt_set_velocity(world, box, zero, angular)) return 1;
    for (int i = 0; i < 180; ++i) if (!rc_jolt_step(world, 1.0f / 60.0f, 1)) return 2;
    RcJoltState state{};
    if (!rc_jolt_get_state(world, box, &state) || !std::isfinite(state.position[1]) ||
        state.position[1] < 0.4f || state.position[1] > 0.7f) return 3;
    if (!rc_jolt_remove_body(world, box) || rc_jolt_get_state(world, box, &state)) return 4;
    std::printf("Jolt box settled at y=%.3f; removal invalidates handle\n", state.position[1]);
    const float pos1[3] = {0, 5, 0}, pos2[3] = {0, 7, 0};
    const auto first = rc_jolt_add_box(world, half, pos1, 1, 0);
    const auto second = rc_jolt_add_box(world, half, pos2, 1, 0);
    const auto joint = rc_jolt_add_fixed_joint(world, first, second);
    if (joint == RC_JOLT_INVALID_JOINT) return 5;
    for (int i = 0; i < 180; ++i) if (!rc_jolt_step(world, 1.0f / 60.0f, 1)) return 6;
    RcJoltState state1{}, state2{};
    if (!rc_jolt_get_state(world, first, &state1) || !rc_jolt_get_state(world, second, &state2) ||
        std::fabs((state2.position[1] - state1.position[1]) - 2.0f) > 0.1f) return 7;
    if (!rc_jolt_remove_body(world, first) || rc_jolt_remove_joint(world, joint)) return 8;
    std::printf("Fixed joint retained the two-stud separation and was removed with its body\n");
    rc_jolt_destroy(world);

    world = rc_jolt_create(0);
    const float anchor_pos[3] = {0, 0, 0}, sphere_pos[3] = {3, 0, 0};
    const float pivot[3] = {0, 0, 0}, axis[3] = {0, 0, 1};
    const auto anchor = rc_jolt_add_box(world, half, anchor_pos, 0, 1);
    const auto sphere = rc_jolt_add_sphere(world, 0.25f, sphere_pos, 1, 0);
    const auto hinge = rc_jolt_add_hinge(world, anchor, sphere, pivot, axis);
    if (hinge == RC_JOLT_INVALID_JOINT || !rc_jolt_hinge_motor(world, hinge, true, 2.f, 100.f)) return 9;
    for (int i = 0; i < 120; ++i) if (!rc_jolt_step(world, 1.f / 60.f, 1)) return 10;
    if (!rc_jolt_get_state(world, sphere, &state) || std::fabs(state.position[1]) < 0.5f ||
        std::fabs(std::hypot(state.position[0], state.position[1]) - 3.f) > 0.15f) return 11;
    if (!rc_jolt_hinge_motor(world, hinge, false, 0.f, 0.f) || !rc_jolt_remove_joint(world, hinge)) return 12;
    std::printf("Motorized hinge moved the sphere while maintaining its radius\n");
    rc_jolt_destroy(world);

    world = rc_jolt_create(-9.81f);
    const auto floor = rc_jolt_add_box(world, ground_half, ground_pos, 0, 1);
    const auto ghost = rc_jolt_add_sphere(world, 0.25f, pos, 1, 0);
    if (floor == RC_JOLT_INVALID_BODY || ghost == RC_JOLT_INVALID_BODY || !rc_jolt_set_can_collide(world, ghost, false)) return 13;
    for (int i = 0; i < 120; ++i) if (!rc_jolt_step(world, 1.f / 60.f, 1)) return 14;
    if (!rc_jolt_get_state(world, ghost, &state) || state.position[1] > -1.f) return 15;
    RcJoltContactEvent events[32];
    uint32_t count = rc_jolt_drain_contacts(world, events, 32);
    bool sensor_contact = false;
    for (uint32_t i = 0; i < count; ++i)
        if (events[i].began && events[i].sensor && ((events[i].first == floor && events[i].second == ghost) ||
            (events[i].first == ghost && events[i].second == floor))) sensor_contact = true;
    if (!sensor_contact) return 19;
    const float identity[4] = {0, 0, 0, 1};
    if (!rc_jolt_set_can_collide(world, ghost, true) || !rc_jolt_set_pose(world, ghost, pos, identity) ||
        !rc_jolt_set_velocity(world, ghost, zero, zero)) return 16;
    for (int i = 0; i < 120; ++i) if (!rc_jolt_step(world, 1.f / 60.f, 1)) return 17;
    if (!rc_jolt_get_state(world, ghost, &state) || state.position[1] < 0.15f || state.position[1] > 0.35f) return 18;
    count = rc_jolt_drain_contacts(world, events, 32);
    bool solid_contact = false;
    for (uint32_t i = 0; i < count; ++i) if (events[i].began && !events[i].sensor) solid_contact = true;
    if (!solid_contact) return 20;
    std::printf("Collision toggling reported sensor and solid contacts correctly\n");
    rc_jolt_destroy(world);
    return 0;
}
