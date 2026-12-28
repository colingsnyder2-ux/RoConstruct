// MovementKeys.h
// Declares MovementKeys.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
namespace RBX {
// Original byte field order established by 005ce960 SDL key queries.
// Byte fields + bool predicate jointly reproduce reader, predicate and render caller.
// Descriptive type/member names; original symbols unproven.
struct MovementKeys {
    unsigned char up, down, left, right, w, s, a, d, space;
    MovementKeys() : up(false), down(false), left(false), right(false),
        w(false), s(false), a(false), d(false), space(false) {}
    bool arrowKeyDown() const { return up || down || left || right; }   // INFERRED: inlined in 005cb530
    bool any() const;
    // INFERRED names; bodies byte-proved, inline (the caller reloads ecx after each call), called by PlayerController::onEvent 005cb530.
    float leftRightASDW() const { if (a) return 1.0f; if (d) return -1.0f; return 0.0f; }   // 005ca3c0
    float leftRightArrow() const { if (left) return 1.0f; if (right) return -1.0f; return 0.0f; }   // 005ca3e0
    float forwardBackwardASDW() const { if (w) return 1.0f; if (s) return -1.0f; return 0.0f; }   // 005ca400
    bool sub_005a0160() const;   // INFERRED: 005a0160, placeholder name (identity tier), body byte-proved (Inferred_005a0160.cpp)
};
}
