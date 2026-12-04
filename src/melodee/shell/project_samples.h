// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#pragma once
#include "melodee/model/project.h"
#include <cctype>
#include <cstdio>
#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

// Issue 90: a project keeps its own copy of every sample it plays, as the stock app does. Each save copies the sample
// files its pads play into "<name> Samples" beside the project file (as "<name> Loops" and "<name> Prints"), and the
// file names those copies, so a project still opens after its packs are moved, renamed or deleted. An instrument
// (.sfz, .xpm, .sf2 and the rest) stays where it is: it names other files of its own. Not the stock app's
// "<name>_[ProjectData]": an .xpj of the same name beside it keeps that folder to itself.
namespace melodee {

// The folder beside a project that holds its samples.
inline std::string project_samples_folder(const std::string& project_path) {
    const std::filesystem::path p(project_path);
    return (p.parent_path() / (p.stem().string() + " Samples")).string();
}
// The file a samples folder Melodee made holds: only such a folder has files taken out or is deleted with its project,
// never a folder of that name made by hand.
constexpr const char* samples_folder_mark = ".melodee-samples";
inline bool samples_folder_made(const std::string& folder) {
    std::error_code e;
    return std::filesystem::exists(std::filesystem::path(folder) / samples_folder_mark, e);
}

// One sample slot's file and the copy the project names.
struct CollectedSample {
    unsigned slot = 0;
    std::string from, to; // the same when the file is already the project's own
};

// Where each used slot's file goes in `project_path`'s folder: its own name, numbered ("Kick 2.wav") when another
// file of that name is collected first. A slot `skip` says no to (a file still being written), an instrument, a path
// that is not absolute or a copy's path too long for the file keeps its path.
template <typename Skip>
std::vector<CollectedSample> plan_collect(const Project& project, const std::string& project_path, Skip skip) {
    namespace fs = std::filesystem;
    std::vector<CollectedSample> plan;
    if (project_path.empty()) return plan;
    const fs::path folder(project_samples_folder(project_path));
    std::unordered_map<std::string, std::string> taken; // a copy's name (lower case) and the file it is a copy of
    auto lower = [](std::string s) { for (auto& c : s) c = char(std::tolower(static_cast<unsigned char>(c))); return s; };
    // The project's own copies keep their names first, so a file from elsewhere never takes one.
    for (size_t n = 0; n < project.samples.size(); ++n) {
        const auto& ref = project.samples[n];
        if (!ref.used() || ref.instrument() || ref.path[0] != '/' || skip(unsigned(n))) continue;
        const fs::path path(ref.path);
        if (path.parent_path() == folder) taken.emplace(lower(path.filename().string()), ref.path);
    }
    for (size_t n = 0; n < project.samples.size(); ++n) {
        const auto& ref = project.samples[n];
        if (!ref.used() || ref.instrument() || ref.path[0] != '/' || skip(unsigned(n))) continue;
        const fs::path path(ref.path);
        if (path.parent_path() == folder) { plan.push_back({unsigned(n), ref.path, ref.path}); continue; }
        const std::string stem = path.stem().string(), ext = path.extension().string();
        std::string name = path.filename().string();
        for (unsigned k = 2; k < 1000; ++k) {
            auto at = taken.find(lower(name));
            if (at == taken.end() || at->second == ref.path) break; // free, or this file's copy already
            name = stem + " " + std::to_string(k) + ext;
        }
        const std::string to = (folder / name).string();
        if (to.size() >= sizeof(SampleRef::path)) continue;
        taken.emplace(lower(name), ref.path);
        plan.push_back({unsigned(n), ref.path, to});
    }
    return plan;
}

// The project's slots set to the copies in `plan`; with `back`, set back to the files they were copied from.
inline void name_copies(Project& project, const std::vector<CollectedSample>& plan, bool back = false) {
    for (const auto& c : plan) {
        const std::string& path = back ? c.from : c.to;
        std::snprintf(project.samples.edit(c.slot).path, sizeof(SampleRef::path), "%s", path.c_str());
    }
}

// A project opened from `project_path`: a sample whose file is not where the project names it, but whose name is in
// the project's own folder (the project moved or renamed with it, or opened from a copy), played from there. True
// when one was.
inline bool samples_in_project_now(Project& project, const std::string& project_path) {
    namespace fs = std::filesystem;
    if (project_path.empty()) return false;
    const fs::path folder(project_samples_folder(project_path));
    std::error_code e;
    if (!fs::is_directory(folder, e)) return false;
    bool moved = false;
    for (size_t n = 0; n < project.samples.size(); ++n) {
        const auto& ref = project.samples[n];
        if (!ref.used() || ref.instrument() || ref.path[0] != '/') continue;
        const fs::path path(ref.path);
        if (path.parent_path() == folder || fs::exists(path, e)) continue;
        const fs::path here = folder / path.filename();
        if (here.string().size() >= sizeof(SampleRef::path) || !fs::exists(here, e)) continue;
        std::snprintf(project.samples.edit(n).path, sizeof(SampleRef::path), "%s", here.string().c_str());
        moved = true;
    }
    return moved;
}

// The open project renamed or moved from `from` to `to`: its samples in its own folder named where that folder went.
inline void samples_follow_project(Project& project, const std::string& from, const std::string& to) {
    namespace fs = std::filesystem;
    if (from.empty() || to.empty() || from == to) return;
    const fs::path before(project_samples_folder(from)), after(project_samples_folder(to));
    for (size_t n = 0; n < project.samples.size(); ++n) {
        const auto& ref = project.samples[n];
        if (!ref.used() || fs::path(ref.path).parent_path() != before) continue;
        const std::string now = (after / fs::path(ref.path).filename()).string();
        if (now.size() < sizeof(SampleRef::path)) std::snprintf(project.samples.edit(n).path, sizeof(SampleRef::path), "%s", now.c_str());
    }
}

} // namespace melodee
