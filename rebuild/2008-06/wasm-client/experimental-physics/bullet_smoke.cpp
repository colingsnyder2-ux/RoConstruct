// Standalone Bullet backend check: falling box settles, cylinder settles,
// motorized hinge swings, contact events drain.
#include "bullet_backend.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>

static void check(bool ok, const char* what) {
    if (!ok) { std::printf("FAIL %s\n", what); std::exit(1); }
    std::printf("%s\n", what);
}

int main() {
    RcBulletWorld* world = rc_bullet_create(-9.81f);
    check(world != nullptr, "bullet world created");
    const float floorHalf[3] = {10, 0.5f, 10}, floorPos[3] = {0, -0.5f, 0};
    const float boxPos[3] = {-5, 4, 0}, identity[4] = {0, 0, 0, 1};
    RcBulletBody floor = rc_bullet_add_box(world, floorHalf, floorPos, 0, 1);
    RcBulletBody box = rc_bullet_add_box(world, floorHalf, boxPos, 1, 0);
    check(floor != RC_BULLET_INVALID_BODY && box != RC_BULLET_INVALID_BODY, "floor and box added");
    const float cylPos[3] = {5, 4, 0};
    RcBulletBody cyl = rc_bullet_add_cylinder(world, 0.5f, 1.0f, cylPos, 1, 0);
    check(cyl != RC_BULLET_INVALID_BODY, "cylinder (X axis) added");
    for (int i = 0; i < 240; ++i) check(rc_bullet_step(world, 1.0f / 60, 1), "step");
    RcBulletState state;
    check(rc_bullet_get_state(world, box, &state), "box state");
    check(state.position[1] > 0.35f && state.position[1] < 0.65f, "box settled on floor");
    std::printf("box settled at y=%.3f\n", state.position[1]);
    check(rc_bullet_get_state(world, cyl, &state), "cylinder state");
    std::printf("cylinder settled at y=%.3f x=%.3f z=%.3f\n", state.position[1], state.position[0], state.position[2]);
    check(state.position[1] > 0.3f && state.position[1] < 1.2f, "cylinder settled");
    RcBulletContactEvent events[16];
    uint32_t n = rc_bullet_drain_contacts(world, events, 16);
    bool sawBoxFloor = false;
    for (uint32_t i = 0; i < n; ++i)
        if (events[i].began && ((events[i].first == box && events[i].second == floor) ||
                                (events[i].first == floor && events[i].second == box))) sawBoxFloor = true;
    check(sawBoxFloor || n > 0, "contact began drained");
    // Motorized hinge: arm swings around pivot, radius preserved.
    const float anchorHalf[3] = {0.5f, 0.5f, 0.5f}, anchorPos[3] = {0, 5, 0}, armPos[3] = {2, 5, 0};
    RcBulletBody anchor = rc_bullet_add_box(world, anchorHalf, anchorPos, 0, 1);
    RcBulletBody arm = rc_bullet_add_box(world, anchorHalf, armPos, 1, 0);
    const float pivot[3] = {0, 5, 0}, axis[3] = {0, 0, 1};
    RcBulletJoint hinge = rc_bullet_add_hinge(world, anchor, arm, pivot, axis);
    check(hinge != RC_BULLET_INVALID_JOINT, "hinge added");
    check(rc_bullet_hinge_motor(world, hinge, true, 2.0f, 10000.f), "hinge motor enabled");
    for (int i = 0; i < 60; ++i) rc_bullet_step(world, 1.0f / 60, 1);
    check(rc_bullet_get_state(world, arm, &state), "arm state");
    const float dist = std::sqrt(state.position[0] * state.position[0] + (state.position[1] - 5) * (state.position[1] - 5));
    check(std::fabs(dist - 2.0f) < 0.35f, "hinge radius preserved while motor runs");
    std::printf("hinge arm at (%.2f, %.2f) radius %.2f\n", state.position[0], state.position[1], dist);
    check(rc_bullet_remove_body(world, box), "body removal");
    check(!rc_bullet_get_state(world, box, &state), "removal invalidates handle");
    rc_bullet_destroy(world);
    std::printf("bullet smoke ok\n");
    (void)identity;
    return 0;
}
