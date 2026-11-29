// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#pragma once
#include "melodee/model/pattern.h"
#include "melodee/shell/bindings.h"
#include "melodee/shell/ui_state.h"
#include <algorithm>
#include <vector>

// The Motion page's point cursor: the encoder walks the points of the lane in hand (the heavy line: the knob turned
// last, or the one Minus / Plus picked), and Erase on its own takes out the point under it (one undo). The cursor is
// a lane and a tick (UiState::motion_lane, motion_tick): a lane holds one point a tick (Pattern::write_motion), so the
// pair names one point, and it names none once that point is gone or another lane is in hand.
namespace melodee {

constexpr uint32_t motion_turn_ms = 1500; // a knob turned this recently is the lane in hand

// Which of K1-K3 is the lane in hand.
inline unsigned motion_hand(const UiState& ui, uint32_t now) {
    if (ui.turning >= 0 && now - ui.turned_at < motion_turn_ms) return unsigned(ui.turning) % 3;
    return ui.last_pot >= 0 ? unsigned(ui.last_pot) % 3 : 0;
}

// The index in pattern.motion of `lane`'s point at `tick` (a lock or not), -1 none.
inline int motion_point(const Pattern& p, int lane, int32_t tick) {
    if (lane < 0 || tick < 0) return -1;
    const unsigned param = lane_param(lane), pad = lane_pad(lane) % sampler_pads;
    for (size_t n = p.motion_lower(uint32_t(tick)); n < p.motion.size() && p.motion[n].tick == uint32_t(tick); ++n)
        if (p.motion[n].on(param, pad)) return int(n);
    return -1;
}

// The point under the cursor when `lane` is in hand, -1 none.
inline int motion_cursor_point(const Pattern& p, const UiState& ui, int lane) {
    return lane >= 0 && ui.motion_lane == lane ? motion_point(p, lane, ui.motion_tick) : -1;
}

// The tick `way` points on from `at` along `lane` inside the pattern, held at either end. With `at` -1 (no cursor)
// going on starts at the first point, going back at the last. -1 when the lane has no point.
inline int32_t motion_walk(const Pattern& p, int lane, int32_t at, int way) {
    if (lane < 0 || !way) return at;
    const unsigned param = lane_param(lane), pad = lane_pad(lane) % sampler_pads, length = std::max<uint32_t>(p.length, 1);
    std::vector<uint32_t> ticks;
    for (const auto& m : p.motion) if (m.on(param, pad) && m.tick < length) ticks.push_back(m.tick);
    if (ticks.empty()) return -1;
    long n;
    if (at < 0) n = way > 0 ? way - 1 : long(ticks.size()) + way;
    else { // from the first point at or past `at` (the cursor's own when it is still there)
        n = long(std::lower_bound(ticks.begin(), ticks.end(), uint32_t(at)) - ticks.begin());
        bool on_it = size_t(n) < ticks.size() && ticks[size_t(n)] == uint32_t(at);
        n += way > 0 && !on_it ? way - 1 : way;
    }
    return int32_t(ticks[size_t(std::clamp<long>(n, 0, long(ticks.size()) - 1))]);
}

class Context;
// The encoder on Motion: the cursor `way` points along the lane in hand.
void motion_point_wheel(Context& c, int way);
// Minus / Plus on Motion: the lane in hand one knob left or right (a knob with no lane passed over).
void motion_lane_nudge(Context& c, int way);
// Erase on its own on Motion: the point under the cursor out (one undo), the cursor on to the next.
bool motion_point_erase(Context& c);

} // namespace melodee
