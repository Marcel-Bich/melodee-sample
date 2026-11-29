// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#pragma once
#include "melodee/shell/ui_state.h"

// An app built from Melodee's code in its own repository (sample-purist's Purist) sets this once in its main(),
// before the app is made. Melodee leaves it as it is: Settings decides Basic or Full, every page opens, every page is
// Melodee's own. Read only after that, from any thread.
namespace melodee {

struct PageSpec;

struct AppProfile {
    bool basic_only = false;                        // Basic whatever Settings says (shell/features.h)
    bool (*page_hidden)(PageId) = nullptr;          // pages Context::open leaves shut
    const PageSpec* (*page_spec)(PageId) = nullptr; // the app's own spec for a page (pages/pages.cpp); null: Melodee's
};

inline AppProfile& app_profile() {
    static AppProfile profile;
    return profile;
}

inline bool page_hidden(PageId page) {
    const auto hidden = app_profile().page_hidden;
    return hidden && hidden(page);
}

} // namespace melodee
