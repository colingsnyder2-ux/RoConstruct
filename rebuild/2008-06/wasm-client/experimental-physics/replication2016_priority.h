#pragma once

// Pure adapter for the 2016 TopNErrors sender's assembly-priority calculation.
// It doesn't serialize packets, transfer ownership or replace 2008 networking.
struct RcReplication2016Input {
    float position[3], last_position[3], focus[3];
    float assembly_radius, rotation_axis_delta, detail_size_filter;
    bool has_focus, is_focus_character;
};
struct RcReplication2016Priority { float error; bool detailed; };
extern "C" bool rc_replication2016_priority(const RcReplication2016Input* input,
                                           RcReplication2016Priority* output);
