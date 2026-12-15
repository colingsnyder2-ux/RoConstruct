// BROWSER DEVIATION: isolated port of the 2016 TopNErrorsPhysicsSender
// priority calculation. Packet serialization and ownership remain separate.
#include "replication2016_priority.h"
#include <algorithm>
#include <cmath>
#include <limits>

extern "C" bool rc_replication2016_priority(const RcReplication2016Input* in,
                                           RcReplication2016Priority* out) {
    if (!in || !out || !std::isfinite(in->assembly_radius) || in->assembly_radius < 0 ||
        !std::isfinite(in->rotation_axis_delta) || in->rotation_axis_delta < 0 ||
        !std::isfinite(in->detail_size_filter) || in->detail_size_filter < 0) return false;
    for (int i = 0; i < 3; ++i)
        if (!std::isfinite(in->position[i]) || !std::isfinite(in->last_position[i]) ||
            (in->has_focus && !std::isfinite(in->focus[i]))) return false;
    if (in->is_focus_character) {
        *out = {std::numeric_limits<float>::max(), true};
        return true;
    }
    const double radius = in->assembly_radius;
    const double size = std::max(2.0, std::min(50.0, radius * 2));
    double distance_squared = 9;
    if (in->has_focus) {
        distance_squared = -radius * radius;
        for (int i = 0; i < 3; ++i) {
            double d = double(in->position[i]) - in->focus[i];
            distance_squared += d * d;
        }
        distance_squared = std::max(9.0, std::min(1000000.0, distance_squared));
    }
    double translation_delta = 0;
    for (int i = 0; i < 3; ++i) translation_delta += std::fabs(double(in->position[i]) - in->last_position[i]);
    const double rotation_error = in->rotation_axis_delta * radius * 0.2;
    const double error = size * size * (translation_delta + rotation_error) / distance_squared;
    if (!std::isfinite(error) || error > std::numeric_limits<float>::max()) return false;
    out->error = static_cast<float>(error);
    out->detailed = distance_squared < 400.0 || size > in->detail_size_filter;
    return true;
}
