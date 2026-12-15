// BROWSER DEVIATION: standalone bridge to the 2016 PGS kernel. This adapter
// does not replace the game-world contact generation or replication.
#include "stdafx.h"
#include "pgs2016_backend.h"
#include "solver/SolverKernel.h"
#include "solver/Constraint.h"
#include <cstddef>
#include <vector>

namespace {
using namespace RBX;
bool finite_values(const float* v, size_t n) {
    for (size_t i = 0; i < n; ++i) if (!std::isfinite(v[i])) return false;
    return true;
}
float effective_mass(const RcPgsBody& body, const float* j) {
    const float* m = body.inverse_inertia;
    return body.inverse_mass * (j[0]*j[0] + j[1]*j[1] + j[2]*j[2]) +
        m[0]*j[3]*j[3] + m[1]*j[4]*j[4] + m[2]*j[5]*j[5] +
        2.f*(m[3]*j[3]*j[4] + m[4]*j[3]*j[5] + m[5]*j[4]*j[5]);
}
simd::v4f vector3(const float* v) { return simd::form(v[0], v[1], v[2], 0.f); }
void copy_delta(float* out, const VirtualDisplacementPOD& value) {
    out[0] = value.lin.x; out[1] = value.lin.y; out[2] = value.lin.z;
    out[3] = value.ang.x; out[4] = value.ang.y; out[5] = value.ang.z;
}
struct V3 { float x, y, z; };
V3 load3(const float* v) { return {v[0], v[1], v[2]}; }
V3 add(V3 a, V3 b) { return {a.x+b.x, a.y+b.y, a.z+b.z}; }
V3 sub(V3 a, V3 b) { return {a.x-b.x, a.y-b.y, a.z-b.z}; }
V3 mul(V3 v, float s) { return {v.x*s, v.y*s, v.z*s}; }
float dot(V3 a, V3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
V3 cross(V3 a, V3 b) { return {a.y*b.z-a.z*b.y, a.z*b.x-a.x*b.z, a.x*b.y-a.y*b.x}; }
void store3(float* out, V3 v) { out[0]=v.x; out[1]=v.y; out[2]=v.z; }
void contact_jacobian(RcPgsRow& row, V3 axis, V3 offset_a, V3 offset_b) {
    store3(row.body_a, mul(axis, -1.f)); store3(row.body_b, axis);
    store3(row.body_a + 3, mul(cross(offset_a, axis), -1.f));
    store3(row.body_b + 3, cross(offset_b, axis));
}
}

bool rc_pgs2016_contact_rows(const RcPgsContact* c, RcPgsRow out[3], float out_tangent[3]) {
    if (!c || !out || !out_tangent || !finite_values(c->normal, 3) || !finite_values(c->point_a, 3) ||
        !std::isfinite(c->depth) || !finite_values(c->center_a, 3) || !finite_values(c->center_b, 3) ||
        !finite_values(c->linear_a, 3) || !finite_values(c->angular_a, 3) ||
        !finite_values(c->linear_b, 3) || !finite_values(c->angular_b, 3) ||
        !finite_values(c->integrated_linear_a, 3) || !finite_values(c->integrated_angular_a, 3) ||
        !finite_values(c->integrated_linear_b, 3) || !finite_values(c->integrated_angular_b, 3) ||
        !finite_values(c->cached_tangent, 3) || !finite_values(c->velocity_impulses, 3) ||
        !finite_values(c->position_impulses, 3) || !std::isfinite(c->friction) || c->friction < 0.f ||
        !std::isfinite(c->restitution) || c->restitution < 0.f || c->restitution > 1.f) return false;
    const V3 n = load3(c->normal);
    if (std::fabs(dot(n, n) - 1.f) > 0.001f) return false;
    const V3 point = load3(c->point_a);
    const V3 ra = sub(point, load3(c->center_a));
    const V3 rb = sub(add(point, mul(n, c->depth)), load3(c->center_b));
    const V3 integrated = sub(add(load3(c->integrated_linear_a), cross(load3(c->integrated_angular_a), ra)),
                              add(load3(c->integrated_linear_b), cross(load3(c->integrated_angular_b), rb)));
    const V3 previous = sub(add(load3(c->linear_a), cross(load3(c->angular_a), ra)),
                            add(load3(c->linear_b), cross(load3(c->angular_b), rb)));
    const float normal_velocity = dot(previous, n);
    const V3 integrated_tangent = sub(integrated, mul(n, dot(integrated, n)));
    const V3 previous_tangent = sub(previous, mul(n, normal_velocity));
    const float tangent_sq = dot(previous_tangent, previous_tangent);
    V3 tangent;
    if (tangent_sq < 1.f) {
        V3 helper = std::fabs(n.x) < 0.7f ? V3{1,0,0} : V3{0,1,0};
        tangent = cross(helper, n);
        tangent = mul(tangent, 1.f / std::sqrt(dot(tangent, tangent)));
    } else tangent = mul(previous_tangent, 1.f / std::sqrt(tangent_sq));
    const V3 tangent2 = cross(tangent, n);
    const V3 cached1 = load3(c->cached_tangent), cached2 = cross(cached1, n);
    RcPgsRow rows[3]{};
    contact_jacobian(rows[0], n, ra, rb);
    contact_jacobian(rows[1], tangent, ra, rb);
    contact_jacobian(rows[2], tangent2, ra, rb);
    const float inf = std::numeric_limits<float>::infinity();
    for (int i = 0; i < 3; ++i) rows[i].velocity_sor = rows[i].position_sor = 1.f;
    rows[0].velocity_reaction = dot(integrated, n) + (normal_velocity >= 1.f ? c->restitution * normal_velocity : 0.f);
    rows[0].velocity_min = rows[0].position_min = 0.f;
    rows[0].velocity_max = rows[0].position_max = inf;
    rows[0].position_reaction = -0.7f * (c->depth + 0.05f);
    rows[0].velocity_impulse = c->velocity_impulses[0]; rows[0].position_impulse = c->position_impulses[0];
    const V3 cached_vel = add(mul(cached1, c->velocity_impulses[1]), mul(cached2, c->velocity_impulses[2]));
    const V3 cached_pos = add(mul(cached1, c->position_impulses[1]), mul(cached2, c->position_impulses[2]));
    if (tangent_sq < 1.f) {
        rows[1].velocity_reaction = dot(integrated_tangent, tangent); rows[2].velocity_reaction = dot(integrated_tangent, tangent2);
        rows[1].velocity_min = rows[2].velocity_min = rows[1].position_min = rows[2].position_min = -c->friction;
        rows[1].velocity_max = rows[2].velocity_max = rows[1].position_max = rows[2].position_max = c->friction;
        rows[1].velocity_impulse = dot(cached_vel, tangent); rows[2].velocity_impulse = dot(cached_vel, tangent2);
        rows[1].position_impulse = dot(cached_pos, tangent); rows[2].position_impulse = dot(cached_pos, tangent2);
    } else {
        rows[1].velocity_reaction = dot(integrated_tangent, tangent);
        rows[1].velocity_min = 0.f; rows[1].velocity_max = c->friction;
        rows[1].velocity_impulse = dot(cached_vel, tangent);
    }
    for (int i = 0; i < 3; ++i) out[i] = rows[i];
    store3(out_tangent, tangent);
    return true;
}

bool rc_pgs2016_solve(RcPgsBody* bodies, uint32_t body_count,
                      RcPgsConstraint* constraints, uint32_t constraint_count,
                      RcPgsRow* rows, uint32_t row_count, uint32_t iterations) {
    if ((!bodies && body_count) || (!constraints && constraint_count) || (!rows && row_count) ||
        !body_count || !iterations || iterations > 1000) return false;
    for (uint32_t i = 0; i < body_count; ++i) {
        const RcPgsBody& b = bodies[i];
        if (!std::isfinite(b.inverse_mass) || b.inverse_mass < 0 ||
            !finite_values(b.inverse_inertia, 6) || !std::isfinite(b.position_mass_ratio) ||
            b.position_mass_ratio <= 0) return false;
    }
    uint32_t expected_offset = 0, collision_count = 0;
    bool seen_collision = false;
    for (uint32_t i = 0; i < constraint_count; ++i) {
        const RcPgsConstraint& c = constraints[i];
        if (c.body_a >= body_count || c.body_b >= body_count || c.body_a == c.body_b ||
            c.dimensions < 1 || c.dimensions > 3 || c.row_offset != expected_offset ||
            c.dimensions > row_count - expected_offset || c.collision > 1 ||
            (c.collision && c.dimensions != 3) || (!c.collision && seen_collision)) return false;
        if (c.collision) { seen_collision = true; ++collision_count; }
        for (uint32_t j = 0; j < c.dimensions; ++j) {
            const RcPgsRow& r = rows[expected_offset + j];
            if (!finite_values(r.body_a, 6) || !finite_values(r.body_b, 6) ||
                !std::isfinite(r.velocity_reaction) || !std::isfinite(r.position_reaction) ||
                std::isnan(r.velocity_min) || std::isnan(r.velocity_max) ||
                std::isnan(r.position_min) || std::isnan(r.position_max) ||
                r.velocity_min > r.velocity_max || r.position_min > r.position_max ||
                !std::isfinite(r.velocity_impulse) || !std::isfinite(r.position_impulse) ||
                !std::isfinite(r.velocity_sor) || r.velocity_sor <= 0 ||
                !std::isfinite(r.position_sor) || r.position_sor <= 0) return false;
            const float a = effective_mass(bodies[c.body_a], r.body_a);
            const float b = effective_mass(bodies[c.body_b], r.body_b);
            const float vel_mass = a + b;
            const float pos_mass = a*bodies[c.body_a].position_mass_ratio + b*bodies[c.body_b].position_mass_ratio;
            if (!std::isfinite(a) || !std::isfinite(b) || a < 0 || b < 0 ||
                !std::isfinite(vel_mass) || !std::isfinite(pos_mass) || vel_mass < 1e-12f || pos_mass < 1e-12f) return false;
        }
        expected_offset += c.dimensions;
    }
    if (expected_offset != row_count) return false;
    if (!constraint_count) {
        for (uint32_t i = 0; i < body_count; ++i) {
            std::fill_n(bodies[i].velocity_delta, 6, 0.f);
            std::fill_n(bodies[i].position_delta, 6, 0.f);
        }
        return true;
    }
    SolverConfig config;
    config.pgsIterations = iterations;
    std::vector<SolverBodyMassAndInertia> mass(body_count);
    for (uint32_t i = 0; i < body_count; ++i) {
        const RcPgsBody& b = bodies[i];
        mass[i].massInvVelStage = b.inverse_mass;
        mass[i].posToVelMassRatio = b.position_mass_ratio;
        mass[i].inertiaDiagonal.x = b.inverse_inertia[0]; mass[i].inertiaDiagonal.y = b.inverse_inertia[1]; mass[i].inertiaDiagonal.z = b.inverse_inertia[2];
        mass[i].inertiaOffDiagonal.x = b.inverse_inertia[3]; mass[i].inertiaOffDiagonal.y = b.inverse_inertia[4]; mass[i].inertiaOffDiagonal.z = b.inverse_inertia[5];
    }
    std::vector<BodyPairIndices> pairs;
    // 2016 SolverConfig default blockPGSEnabled = true (Constraint.h: _useBlock[i] = blockPGSEnabled). Without it the
    // rows of one joint update Jacobi-style and dynamic-dynamic joints diverge (pgs lane 12-13: car wheels).
    std::vector<boost::uint8_t> dimensions, use_block(row_count, config.blockPGSEnabled ? 1 : 0);
    pairs.reserve(constraint_count); dimensions.reserve(constraint_count);
    for (uint32_t i = 0; i < constraint_count; ++i) {
        // 2016 SolverKernel constraintMatrixDiagBlockInverse2 builds `SymmetricMatrix2SIMD r( d0, d01, d1 )` against the
        // (d00, d11, d01) constructor: the dim-2 block preconditioner is indefinite and diverges (pgs lane 12-13,
        // hinge rows alone blow up to 1e8 in 20 iterations). Solve a dim-2 constraint as two dim-1 constraints.
        const uint32_t split = constraints[i].dimensions == 2 ? 2 : 1;
        for (uint32_t k = 0; k < split; ++k) {
            pairs.emplace_back(constraints[i].body_a, constraints[i].body_b);
            dimensions.push_back(split == 2 ? 1 : constraints[i].dimensions);
        }
    }
    const uint32_t solver_constraint_count = static_cast<uint32_t>(dimensions.size());
    std::vector<ConstraintJacobianPair> jac(row_count), pre_vel(row_count), pre_pos(row_count);
    std::vector<EffectiveMassPair> eff_vel(row_count), eff_pos(row_count);
    std::vector<ConstraintVariables> vel(row_count), pos(row_count);
    std::vector<float> sor_vel(row_count), sor_pos(row_count);
    for (uint32_t i = 0; i < row_count; ++i) {
        RcPgsRow& r = rows[i];
        jac[i].setLinA(vector3(r.body_a)); jac[i].setAngA(vector3(r.body_a + 3));
        jac[i].setLinB(vector3(r.body_b)); jac[i].setAngB(vector3(r.body_b + 3));
        vel[i].reaction = r.velocity_reaction; vel[i].minImpulseValue = r.velocity_min;
        vel[i].maxImpulseValue = r.velocity_max; vel[i].impulse = r.velocity_impulse;
        pos[i].reaction = r.position_reaction; pos[i].minImpulseValue = r.position_min;
        pos[i].maxImpulseValue = r.position_max; pos[i].impulse = r.position_impulse;
        sor_vel[i] = r.velocity_sor; sor_pos[i] = r.position_sor;
    }
    VirtualDisplacementArray delta_vel(body_count, 16), delta_pos(body_count, 16);
    delta_vel.reset(); delta_pos.reset();
    PGSComputeEffectiveMasses(eff_vel.data(), eff_pos.data(), solver_constraint_count, dimensions.data(), jac.data(), pairs.data(), mass.data(), config);
    PGSPreconditionConstraintEquations(pre_vel.data(), pre_pos.data(), vel.data(), pos.data(), solver_constraint_count,
        dimensions.data(), use_block.data(), sor_vel.data(), sor_pos.data(), jac.data(), eff_vel.data(), eff_pos.data());
    PGSInitVirtualDisplacements(delta_vel, delta_pos, eff_vel.data(), eff_pos.data(), solver_constraint_count,
        dimensions.data(), vel.data(), pos.data(), pairs.data(), config);
    PGSSolveKernel(vel.data(), pos.data(), delta_vel, delta_pos, solver_constraint_count, collision_count,
        dimensions.data(), pairs.data(), pre_vel.data(), pre_pos.data(), eff_vel.data(), eff_pos.data(), config);
    for (uint32_t i = 0; i < row_count; ++i)
        if (!std::isfinite(vel[i].impulse) || !std::isfinite(pos[i].impulse)) return false;
    for (uint32_t i = 0; i < body_count; ++i) {
        float v[6], p[6]; copy_delta(v, delta_vel[i]); copy_delta(p, delta_pos[i]);
        if (!finite_values(v, 6) || !finite_values(p, 6)) return false;
    }
    for (uint32_t i = 0; i < row_count; ++i) {
        rows[i].velocity_impulse = vel[i].impulse;
        rows[i].position_impulse = pos[i].impulse;
    }
    for (uint32_t i = 0; i < body_count; ++i) {
        copy_delta(bodies[i].velocity_delta, delta_vel[i]);
        copy_delta(bodies[i].position_delta, delta_pos[i]);
    }
    return true;
}
