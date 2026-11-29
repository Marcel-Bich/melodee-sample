// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#include "melodee/shell/motion_cursor.h"
#include "melodee/shell/context.h"
#include <algorithm>

namespace melodee {

namespace {
int lane_in_hand(Context& c) { return motion_hand_lane(c.ui, c.pattern()); }
} // namespace

void motion_point_wheel(Context& c, int way) {
    auto& ui = c.ui;
    const int lane = lane_in_hand(c);
    if (lane < 0) return;
    const int32_t at = motion_walk(c.pattern(), lane, ui.motion_lane == lane ? ui.motion_tick : -1, way);
    if (at < 0) {
        ui.motion_lane = ui.motion_tick = -1;
        c.notice("No motion on " + lane_name(c.track(), lane, &c.project));
        return;
    }
    ui.motion_lane = lane;
    ui.motion_tick = at;
}

void motion_lane_nudge(Context& c, int way) {
    auto& ui = c.ui;
    const auto lanes = motion_lane_list(c.pattern());
    if (lanes.empty()) { c.notice("No motion"); return; }
    const int at = std::clamp(int(motion_hand_at(ui, lanes)) + way, 0, int(lanes.size()) - 1);
    motion_take(ui, lanes, unsigned(at));
    const auto knob = int8_t(at % 3);
    ui.last_pot = knob; ui.last_pot_shift = false; // as if its knob had turned: its card lit a moment
    ui.turning = knob; ui.turned_at = c.now;
}

void motion_pad(Context& c, unsigned pad, uint8_t velocity, bool down) {
    c.play_pad(pad, velocity, down);
    const auto& t = c.track();
    if (down && t.engine == EngineKind::Sampler && !t.levels) motion_pad_take(c.ui, c.pattern(), t.last_pad % sampler_pads);
}

bool motion_point_erase(Context& c) {
    auto& ui = c.ui;
    const int lane = lane_in_hand(c);
    if (lane < 0) return false;
    const auto name = lane_name(c.track(), lane, &c.project);
    if (motion_cursor_point(c.pattern(), ui, lane) < 0) {
        c.notice(c.pattern().lane_points(lane_param(lane), lane_pad(lane) % sampler_pads) ? "Turn the encoder to a point" : "No motion on " + name);
        return true;
    }
    const int32_t tick = ui.motion_tick;
    const std::string what = "Erase " + name + " point";
    c.edit_pattern(ui.track, c.track().pattern, what.c_str(), [&] { // one undo, or part of a take
        auto& p = c.pattern();
        if (int n = motion_point(p, lane, tick); n >= 0) {
            p.motion.erase(p.motion.begin() + n);
            c.sync_pattern(ui.track, c.track().pattern);
        }
    });
    ui.motion_tick = motion_walk(c.pattern(), lane, tick, 1); // on to the next point; past the last, the one before
    if (ui.motion_tick < 0) ui.motion_lane = -1;
    c.notice(what);
    return true;
}

} // namespace melodee
