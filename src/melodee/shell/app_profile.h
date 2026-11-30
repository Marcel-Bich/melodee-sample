// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#pragma once
#include "melodee/shell/ui_state.h"
#include <cstdint>
#include <string>
#include <vector>

// An app built from Melodee's code in its own repository (sample-purist's Purist) sets this once in its main(),
// before the app is made. Melodee leaves it as it is: Settings decides Basic or Full, every page opens, every page is
// Melodee's own. Read only after that, from any thread.
namespace melodee {

struct PageSpec;

struct AppProfile {
    bool basic_only = false;                        // Basic whatever Settings says (shell/features.h)
    bool (*page_hidden)(PageId) = nullptr;          // pages Context::open leaves shut
    const PageSpec* (*page_spec)(PageId) = nullptr; // the app's own spec for a page (pages/pages.cpp); null: Melodee's
    // The MPC's own projects (.xpj) open as themselves, not as a copy: SAVE writes what changed back into the file
    // (shell/project_store.cpp, core shell/mpc_project_save.h), and no background save writes into one.
    bool stock_projects = false;
    // The MPC's blank project (an .xpj's bytes) that NEW, and a start with nothing to reopen (and no factory_temp),
    // open under stock_projects: a project made here is the MPC's own from the start.
    std::vector<uint8_t> (*blank_project)() = nullptr;
    // The stock app's own temp project (a folder with Temp-Project.xpj and Temp-Project_[ProjectData]): a start under
    // stock_projects with no temp project copies it into the temp project's place and opens it, untitled, as the stock
    // app does. Read only. Null, or not there: the blank project.
    const char* factory_temp = nullptr;
    // The stock app's project layout (the gzip of core shell/xpj_upgrade.h's schema): an .xpj older than it opens as
    // the stock app opens one, brought up to its version, so SAVE and the temp project write what the stock app writes.
    std::vector<uint8_t> (*upgrade_schema)() = nullptr;
    // Melodee's release zips on the card (or sent from the web page) offered and installed (shell/update.h). Off for
    // an app without releases of its own yet: a Melodee zip would install Melodee in its place.
    bool card_updates = true;
    // The wheel on Trim's Start, End and loop point as the stock app turns it (shell/zoom_view.h stock_trim_step): a
    // hundredth of the view a detent, no faster for a quick spin. Off: Melodee's 1024th of the view, spins going further.
    bool stock_trim_wheel = false;
    // The app's own folder at the card's top: its crash reports (Crashes), usage logs (Usage), decoded samples (Cache)
    // and STARRED and RECENT lists (Starred.txt, Recent.txt), so two apps on one card keep theirs apart. Melodee's
    // projects, samples and plug-ins stay in Melodee/ whatever this says.
    const char* card_folder = "Melodee";
};


inline AppProfile& app_profile() {
    static AppProfile profile;
    return profile;
}

// An .xpj open as itself under stock_projects: SAVE writes into it, nothing else does.
inline bool stock_project_path(const std::string& path) {
    return app_profile().stock_projects && path.size() > 4 && path.compare(path.size() - 4, 4, ".xpj") == 0;
}

// Saved by hand only, never in the background or on the way out: Settings' Autosave Off (issue 18), or an .xpj open
// as itself, which only SAVE writes into.
inline bool saves_by_hand(bool autosave, const std::string& path) { return !autosave || stock_project_path(path) || app_profile().stock_projects; }

inline bool page_hidden(PageId page) {
    const auto hidden = app_profile().page_hidden;
    return hidden && hidden(page);
}

} // namespace melodee
