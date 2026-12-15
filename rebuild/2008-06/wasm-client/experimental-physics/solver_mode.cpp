// BROWSER DEVIATION: selection state for the experimental physics/networking
// modes. The world2008 Jolt adapter and its write-back path refuse to run
// unless RC_PHYSICS_JOLT is selected, so the setting is enforced in the
// engine, not just stored by the page.
#include "solver_mode.h"

namespace {
uint32_t physics_mode = RC_PHYSICS_2008;
uint32_t network_mode = RC_NETWORK_LEGACY;
}

extern "C" uint32_t rc_physics_mode(void) { return physics_mode; }
extern "C" int rc_set_physics_mode(uint32_t mode) {
    if (mode > RC_PHYSICS_BULLET) return 0;
    physics_mode = mode;
    return 1;
}
extern "C" uint32_t rc_network_mode(void) { return network_mode; }
extern "C" int rc_set_network_mode(uint32_t mode) {
    if (mode > RC_NETWORK_MODERN_WS) return 0;
    network_mode = mode;
    return 1;
}
