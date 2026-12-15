#pragma once
#include <stdint.h>

// Engine-level experimental solver/networking selection, settable from the
// page (Settings > Physics & networking) or the embedded test harness.
// Defaults are the stock 2008 behaviors; unknown values are rejected.

enum {
    RC_PHYSICS_2008 = 0,     // stock 2008 kernel solver
    RC_PHYSICS_2016_PGS = 1, // 2016 PGS constraint solver (experimental)
    RC_PHYSICS_JOLT = 2,     // Jolt shadow simulation (experimental)
    RC_PHYSICS_BULLET = 3    // Bullet (open Havok-class) shadow simulation (experimental)
};
enum {
    RC_NETWORK_LEGACY = 0,   // 2008 RakNet protocol relayed over WebSocket
    RC_NETWORK_2016 = 1,     // 2016 replication priority sender (experimental)
    RC_NETWORK_MODERN_WS = 2 // modern WebSocket-native transport (experimental)
};

#ifdef __cplusplus
extern "C" {
#endif
uint32_t rc_physics_mode(void);
int rc_set_physics_mode(uint32_t mode);
uint32_t rc_network_mode(void);
int rc_set_network_mode(uint32_t mode);
#ifdef __cplusplus
}
#endif
