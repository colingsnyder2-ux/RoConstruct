#include "replication2016_priority.h"
#include <cmath>
#include <cstdio>
#include <limits>

int main() {
    RcReplication2016Input in{};
    in.position[0] = 10; in.last_position[0] = 9;
    in.assembly_radius = 1; in.detail_size_filter = 10; in.has_focus = true;
    RcReplication2016Priority near{}, far{}, character{};
    if (!rc_replication2016_priority(&in, &near) || !near.detailed) return 1;
    in.focus[0] = 1000;
    if (!rc_replication2016_priority(&in, &far) || far.detailed || !(near.error > far.error)) return 2;
    in.is_focus_character = true;
    if (!rc_replication2016_priority(&in, &character) || !character.detailed ||
        character.error != std::numeric_limits<float>::max()) return 3;
    in.is_focus_character = false; in.assembly_radius = -1;
    if (rc_replication2016_priority(&in, &character)) return 4;
    std::puts("2016 replication priority favors nearby movement and character ownership");
    return 0;
}
