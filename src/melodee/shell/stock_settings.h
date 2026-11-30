// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#pragma once
#include "melodee/shell/settings.h"
#include <string>

// The stock app's settings file, shared by an app that keeps to the stock app (shell/app_profile.h stock_projects):
// /data/Settings/MPC Sample/MPC Sample.settings, JUCE's PropertiesFile XML, one <VALUE name="..." val="..."/> a line.
// The entries both apps have are read into Settings and written back by changing their values in place. Nothing is
// ever added to the file, no entry is removed, and every other byte (the line ends, the order, the other entries)
// stays as the stock app wrote it. Pure, for the store and the tests.
//
// Mapped: MIDI Config's MIDI Port, MIDI In Channel, MIDI Out Channel, Pad MIDI In, Pad MIDI Out (Never, Always), MIDI
// Sync In and Out (Off, MIDI Clock), MIDI Thru, CV/Sync Out; Parameter, Knob FX and Fader Takeover (Pickup, Scaled,
// Instant). A value the stock app has no choice for (Pad MIDI Out Empty, MTC) is not written: its entry stays.
namespace melodee::stock_settings {

constexpr const char* file_path = "/data/Settings/MPC Sample/MPC Sample.settings";

// An entry's value, unescaped; false when the file has no such entry.
bool value(const std::string& xml, const std::string& name, std::string& out);
// An entry's value set in place, escaped as the file writes it; false when the file has no such entry (nothing added)
// or it holds that value already.
bool set_value(std::string& xml, const std::string& name, const std::string& text);

// The mapped entries the file has, read into `settings`; the rest of `settings` stays as it is.
void read(const std::string& xml, Settings& settings);
// The mapped entries written from `settings` where they differ; true when the text changed.
bool write(std::string& xml, const Settings& settings);

} // namespace melodee::stock_settings
