#pragma once
#include <stdint.h>

// Standalone adapter for the 2016 numerical kernel; the game has not yet been
// connected. Each world must own its own input/output buffers and caches.
struct RcPgsBody {
    float inverse_mass;
    // Symmetric inverse inertia in world space: diagonal xx, yy, zz; then xy, xz, yz.
    float inverse_inertia[6];
    float position_mass_ratio;
    float velocity_delta[6];
    float position_delta[6];
};

struct RcPgsRow {
    // Each Jacobian is [linear xyz, angular xyz].
    float body_a[6], body_b[6];
    float velocity_reaction, position_reaction;
    float velocity_min, velocity_max, position_min, position_max;
    float velocity_impulse, position_impulse;
    float velocity_sor, position_sor;
};

struct RcPgsConstraint {
    uint32_t body_a, body_b, row_offset;
    uint8_t dimensions; // 1..3
    uint8_t collision;  // collisions have 3 rows and must come after all joints
};

#ifdef __cplusplus
extern "C" {
#endif

struct RcPgsContact {
    // Unit normal points from body A toward body B. Depth is negative when penetrating.
    float normal[3], point_a[3], depth;
    float center_a[3], center_b[3];
    float linear_a[3], angular_a[3], linear_b[3], angular_b[3];
    float integrated_linear_a[3], integrated_angular_a[3];
    float integrated_linear_b[3], integrated_angular_b[3];
    float friction, restitution;
    // Tangential warm starts use the prior contact's basis. Update this value
    // along with the three solved impulses when caching between simulation steps.
    float cached_tangent[3];
    float velocity_impulses[3], position_impulses[3];
};

// Builds the legacy fixed-penetration-margin variant of 2016 contact equations.
// Three output rows are ordered normal, tangent, tangent. No bodies are modified.
bool rc_pgs2016_contact_rows(const RcPgsContact* contact, RcPgsRow out_rows[3], float out_tangent[3]);

// Updates body deltas and cached impulses. Returns false on invalid inputs;
// inputs and outputs remain untouched in that case.
bool rc_pgs2016_solve(RcPgsBody* bodies, uint32_t body_count,
                      RcPgsConstraint* constraints, uint32_t constraint_count,
                      RcPgsRow* rows, uint32_t row_count, uint32_t iterations);
#ifdef __cplusplus
}
#endif
