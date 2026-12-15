// This directly exercises the original 2016 numerical solver, compiled in
// isolation. It does not exercise RoConstruct's world or networking.
#include "stdafx.h"
#include "solver/SolverKernel.h"
#include "solver/Constraint.h"
#include "pgs2016_backend.h"
#include <cstdio>

int main() {
    using namespace RBX;
    SolverConfig config;
    config.pgsIterations = 20;
    const boost::uint8_t dimensions[1] = {1}, use_block[1] = {0};
    const float sor[1] = {1};
    const BodyPairIndices pairs[1] = {BodyPairIndices(0, 1)};
    alignas(16) SolverBodyMassAndInertia mass[2]{};
    mass[0].massInvVelStage = 1;
    mass[0].posToVelMassRatio = 1;
    mass[1].posToVelMassRatio = 1;
    alignas(16) ConstraintJacobianPair jacobians[1];
    jacobians[0].reset();
    jacobians[0].setLinA(simd::form(0.0f, 1.0f, 0.0f, 0.0f));
    jacobians[0].setLinB(simd::form(0.0f, -1.0f, 0.0f, 0.0f));
    alignas(16) EffectiveMassPair effective_vel[1], effective_pos[1];
    alignas(16) ConstraintJacobianPair precond_vel[1], precond_pos[1];
    alignas(16) ConstraintVariables velocity[1]{}, position[1]{};
    velocity[0].minImpulseValue = 0; velocity[0].maxImpulseValue = 2;
    velocity[0].reaction = 3;
    position[0].minImpulseValue = 0; position[0].maxImpulseValue = 2;
    VirtualDisplacementArray displacement_vel(2, 16), displacement_pos(2, 16);
    displacement_vel.reset(); displacement_pos.reset();
    PGSComputeEffectiveMasses(effective_vel, effective_pos, 1, dimensions, jacobians, pairs, mass, config);
    PGSPreconditionConstraintEquations(precond_vel, precond_pos, velocity, position, 1, dimensions,
        use_block, sor, sor, jacobians, effective_vel, effective_pos);
    PGSInitVirtualDisplacements(displacement_vel, displacement_pos, effective_vel, effective_pos,
        1, dimensions, velocity, position, pairs, config);
    PGSSolveKernel(velocity, position, displacement_vel, displacement_pos, 1, 0, dimensions,
        pairs, precond_vel, precond_pos, effective_vel, effective_pos, config);
    const float displacement = displacement_vel[0].lin.y;
    if (std::fabs(velocity[0].impulse - 2.0f) > 0.001f || std::fabs(displacement - 2.0f) > 0.001f)
        return 1;
    std::printf("2016 PGS constrained impulse %.3f; velocity change %.3f\n", velocity[0].impulse, displacement);

    // One contact: normal along Y, two friction axes. The normal impulse is
    // 4; friction of 0.5 should clamp each tangent to magnitude 2.
    const boost::uint8_t collision_dimensions[1] = {3}, collision_blocks[3] = {0, 0, 0};
    const float collision_sor[3] = {1, 1, 1};
    alignas(16) ConstraintJacobianPair contact_jac[3], contact_pre_vel[3], contact_pre_pos[3];
    alignas(16) EffectiveMassPair contact_eff_vel[3], contact_eff_pos[3];
    alignas(16) ConstraintVariables contact_vel[3]{}, contact_pos[3]{};
    for (int i = 0; i < 3; ++i) {
        contact_jac[i].reset();
        contact_pos[i].minImpulseValue = 0;
        contact_pos[i].maxImpulseValue = 10;
    }
    contact_jac[0].setLinA(simd::form(0.f, 1.f, 0.f, 0.f));
    contact_jac[1].setLinA(simd::form(1.f, 0.f, 0.f, 0.f));
    contact_jac[2].setLinA(simd::form(0.f, 0.f, 1.f, 0.f));
    contact_vel[0].minImpulseValue = 0; contact_vel[0].maxImpulseValue = 10; contact_vel[0].reaction = 4;
    contact_vel[1].minImpulseValue = -0.5f; contact_vel[1].maxImpulseValue = 0.5f; contact_vel[1].reaction = 5;
    contact_vel[2].minImpulseValue = -0.5f; contact_vel[2].maxImpulseValue = 0.5f; contact_vel[2].reaction = -5;
    displacement_vel.reset(); displacement_pos.reset();
    PGSComputeEffectiveMasses(contact_eff_vel, contact_eff_pos, 1, collision_dimensions, contact_jac, pairs, mass, config);
    PGSPreconditionConstraintEquations(contact_pre_vel, contact_pre_pos, contact_vel, contact_pos, 1,
        collision_dimensions, collision_blocks, collision_sor, collision_sor, contact_jac, contact_eff_vel, contact_eff_pos);
    PGSInitVirtualDisplacements(displacement_vel, displacement_pos, contact_eff_vel, contact_eff_pos,
        1, collision_dimensions, contact_vel, contact_pos, pairs, config);
    PGSSolveKernel(contact_vel, contact_pos, displacement_vel, displacement_pos, 1, 1, collision_dimensions,
        pairs, contact_pre_vel, contact_pre_pos, contact_eff_vel, contact_eff_pos, config);
    if (std::fabs(contact_vel[0].impulse - 4.f) > 0.001f ||
        std::fabs(contact_vel[1].impulse - 2.f) > 0.001f ||
        std::fabs(contact_vel[2].impulse + 2.f) > 0.001f) return 2;
    std::printf("2016 PGS contact normal %.3f, friction %.3f / %.3f\n",
        contact_vel[0].impulse, contact_vel[1].impulse, contact_vel[2].impulse);

    RcPgsBody bridge_bodies[2]{};
    bridge_bodies[0].inverse_mass = 1.f;
    bridge_bodies[0].position_mass_ratio = bridge_bodies[1].position_mass_ratio = 1.f;
    RcPgsConstraint bridge_constraint{0, 1, 0, 1, 0};
    RcPgsRow bridge_row{};
    bridge_row.body_a[1] = 1.f; bridge_row.body_b[1] = -1.f;
    bridge_row.velocity_min = 0.f; bridge_row.velocity_max = 2.f; bridge_row.velocity_reaction = 3.f;
    bridge_row.position_min = 0.f; bridge_row.position_max = 2.f;
    bridge_row.velocity_sor = bridge_row.position_sor = 1.f;
    if (!rc_pgs2016_solve(bridge_bodies, 2, &bridge_constraint, 1, &bridge_row, 1, 20) ||
        std::fabs(bridge_row.velocity_impulse - 2.f) > 0.001f ||
        std::fabs(bridge_bodies[0].velocity_delta[1] - 2.f) > 0.001f) return 3;
    bridge_constraint.body_b = 99;
    if (rc_pgs2016_solve(bridge_bodies, 2, &bridge_constraint, 1, &bridge_row, 1, 20) ||
        std::fabs(bridge_row.velocity_impulse - 2.f) > 0.001f) return 4;
    std::puts("2016 adapter preserves body deltas and rejects invalid body references");

    RcPgsConstraint bridge_contact{0, 1, 0, 3, 1};
    RcPgsRow bridge_rows[3]{};
    for (int i = 0; i < 3; ++i) {
        bridge_rows[i].body_a[i == 0 ? 1 : i == 1 ? 0 : 2] = 1.f;
        bridge_rows[i].position_min = 0.f; bridge_rows[i].position_max = 10.f;
        bridge_rows[i].velocity_sor = bridge_rows[i].position_sor = 1.f;
    }
    bridge_rows[0].velocity_min = 0.f; bridge_rows[0].velocity_max = 10.f; bridge_rows[0].velocity_reaction = 4.f;
    bridge_rows[1].velocity_min = bridge_rows[2].velocity_min = -0.5f;
    bridge_rows[1].velocity_max = bridge_rows[2].velocity_max = 0.5f;
    bridge_rows[1].velocity_reaction = 5.f; bridge_rows[2].velocity_reaction = -5.f;
    if (!rc_pgs2016_solve(bridge_bodies, 2, &bridge_contact, 1, bridge_rows, 3, 20) ||
        std::fabs(bridge_rows[0].velocity_impulse - 4.f) > 0.001f ||
        std::fabs(bridge_rows[1].velocity_impulse - 2.f) > 0.001f ||
        std::fabs(bridge_rows[2].velocity_impulse + 2.f) > 0.001f) return 5;
    std::puts("2016 adapter solves a three-axis contact with friction");

    RcPgsContact contact{};
    contact.normal[1] = -1.f; contact.depth = -0.1f;
    contact.linear_a[0] = contact.integrated_linear_a[0] = 0.5f;
    contact.linear_a[1] = contact.integrated_linear_a[1] = -4.f;
    contact.friction = 0.5f;
    float tangent[3];
    if (!rc_pgs2016_contact_rows(&contact, bridge_rows, tangent) ||
        !rc_pgs2016_solve(bridge_bodies, 2, &bridge_contact, 1, bridge_rows, 3, 20) ||
        std::fabs(bridge_bodies[0].velocity_delta[1] - 4.f) > 0.001f ||
        std::fabs(bridge_bodies[0].velocity_delta[0] + 0.5f) > 0.001f ||
        std::fabs(bridge_bodies[0].position_delta[1] - 0.035f) > 0.001f) return 6;
    contact.normal[1] = -2.f;
    if (rc_pgs2016_contact_rows(&contact, bridge_rows, tangent)) return 7;
    std::puts("2016 contact equations stop falling/sliding and correct penetration");

    contact.normal[1] = -1.f;
    contact.linear_a[0] = contact.integrated_linear_a[0] = 4.f;
    contact.restitution = 0.5f;
    if (!rc_pgs2016_contact_rows(&contact, bridge_rows, tangent) ||
        !rc_pgs2016_solve(bridge_bodies, 2, &bridge_contact, 1, bridge_rows, 3, 20) ||
        std::fabs(bridge_bodies[0].velocity_delta[1] - 6.f) > 0.001f ||
        std::fabs(bridge_bodies[0].velocity_delta[0] + 3.f) > 0.001f) return 8;
    std::puts("2016 contact equations apply restitution and dynamic friction");
    return 0;
}
