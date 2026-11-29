# Purist: plan

Purist is a second app built from this repository. It keeps Melodee's shell,
page handlers, engine and ellic-core. It changes three things: stock
1.4.0.8's button map, stock's page layouts, and `.xpj` as its only project
file. It does what the stock app does and nothing more. This file carries the
plan across sessions: **one phase per session**. Each session reads this
file first, does one phase, ticks its boxes and adds a line to the log at
the bottom.

## Decisions (Kerem, 2026-11-30)

| Item | Decision |
| --- | --- |
| Name | Purist |
| Target | Stock 1.4.0.8 (app `1.4.0.8 (d87ac8c12e9)`, SHA-256 `473fb726…`), including Dev Enhancements and VST2 effects in the Knob FX list |
| Code | A second app in melodee-sample. Purist's own files go in `src/purist/`; everything else is shared with Melodee. |
| Look | Stock's page layouts, drawn new |
| Reference | Stock runs on Kerem's MPC for planned comparison sessions. Between sessions the MPC runs our apps. |
| Release | Its own SD-card app and zip, AGPL-3.0 |

## Rules for every phase

- Melodee keeps working: a change to shared code passes Melodee's host tests
  and previews unchanged. Purist-only behaviour lives in `src/purist/` or
  behind the Purist profile.
- Sources, in this order: stock behaviour seen in a comparison session;
  files saved by stock; Akai's guide
  (`https://www.akaipro.com/guides/mpc-sample/<page>.htm`) and the
  [1.4.0 release notes](https://cdn.inmusicbrands.com/akai/sample/MPC%20Sample%201.4.0%20Release%20Notes.pdf);
  the stock binary read through RTTI. Fetch the guide page for the phase at
  hand; don't work from memory.
- Nothing from Akai in the repo: no code, screen art, fonts, sounds or
  factory content. Layouts are copied by drawing them new.
- No "MPC" or "Akai" in the app's name.
- No features beyond stock. A stock bug is fixed only where the open
  questions below say so.
- Every Purist page gets a preview name; `./build.sh` passes.
- Source files: SPDX line and `Copyright (C) 2026 Kerem Kilic (Ellic Studio)`.
- Commits: subject line only, no attribution.

## How Purist reuses Melodee

- **Pages.** A page is a `PageSpec` {draw, pad, wheel, push, soft, nudge}
  (`pages/page.h`). Purist's page map (`src/purist/pages.cpp`) points at
  Melodee's handlers where stock's controls match and gives each page a new
  `draw` in stock's layout. A handler is replaced only where stock does
  something else.
- **Pots.** Pages bind K1-K3 through Melodee's `Binding` kinds
  (`shell/bindings.h`). Purist draws the cards its own way.
- **Profile.** `shell/features.h` hides pages through small checks that the
  shell and the screen both read (`stage_skip`, `menu_tile_shown`,
  `motion_shown`, `looper_shown`). Purist adds its own profile through the
  same checks and hides every page, key and sheet stock doesn't have.
- **Sample mode pages.** Basic leaves a kit track with stock's seven page
  names (Trim, Tune, Amp Env, Play, Mix, Filter, Filt Env), but on Melodee's
  keys: B1 Trim / Tune / Amp Env, B2 Play, B3 Mix / Filter / Filt Env
  (`engine/engine_info.cpp`, `shell/sampler_map.h`). Stock, per
  `MELODEE_PARITY.md` from Akai's guide: B1 Trim / Mix / Amp Env, B2 Tune /
  Play, B3 Filter / Filt Env. Purist reuses the seven handlers with its own
  group table in `src/purist/`, so Melodee's grouping stays. Each page's
  contents and K1-K3 are Melodee's and are checked against stock.
- **Projects.** Melodee's model stays the working model. Load runs
  `mpc_project` import and keeps the opened JSON. Save writes that JSON back
  with only the changed fields patched, so keys Purist doesn't use stay as
  they were. New projects start from a stock-saved template, as
  `mpc3_export` does from `mpc3_template.json`. Purist never writes `.mldp`.
- **Engine and core.** Used as they are. Where Melodee's effect stands in
  for stock's (Flex Beat's fifteen, Delay SYNC, Bus Compressor and others in
  `MELODEE_PARITY.md` phase 7), Purist gets stock's.

## Stock page → Melodee code

| Stock (guide page) | Melodee code reused | Purist work |
| --- | --- | --- |
| Sample mode: Trim, Tune, Amp Env, Play, Mix, Filter, Filt Env (sample_mode) | `stage_page`, `sampler_pages`, `sampler_common`, `pad_mix_page`, `pad_filter_page`, `filter_env_page`, `shell/sampler_map` | Stock's B1-B3 groups; contents and K1-K3 checked against stock; new draws |
| Chop (sample_mode) | `chop_page`, `shell/chop_mode`, `shell/slices_to_pads`, core `mpc_wav_slices` | New draw; stock's chop modes checked |
| Resample Pad (1.4) | `shell/flatten_jobs`, core `engine/pad_flatten.h` | Stock's control and naming |
| Pad play types (pad_play) | `shell/chop_mode`, `shell/loop_sheet`, `shell/mute_mode`, `shell/levels_keys`, `shell/note_repeat` | Mute and Note Repeat as stock; 16 Levels Tune (Scale) (1.4) checked against Melodee's SCALE |
| Sample Record, Recall (sample_record_mode) | `record_page`, `shell/sample_record`, core `capture_ring` | Playback right after a sequence-length take (1.4) |
| Input Config (input_configuration) | `input_config_page`, `input_meter`, `shell/input_route` | New draw |
| Sample Select, Save Sample (loading_and_saving_samples) | `samples_page`, `shell/sample_library`, `shell/sample_lists`, `shell/browse_trim` | Stock's browser layout; Shift preview volume (1.4) |
| Sequences, recording, editing (sequence_mode, recording_sequences, editing_sequences) | `patterns_page`, `shell/sequences`, `shell/seq_layer`, `shell/note_repeat` | Seq button as stock |
| Step Edit (step_edit) | `step_edit_page`, `shell/step_edit`, `shell/note_preview` | Preview (1.4) on Step Edit itself |
| Time Correct (time_correct) | `time_correct_page`, `shell/time_correct` | New draw |
| Song (song_mode) | core `model/song_steps.h`, `shell/song_export` | New page: stock's step list (Melodee's Song is clip arrange) |
| Pad FX (pad_fx) | `shell/pad_fx`, core `engine/punch_mpc.cpp`, `engine/pad_fx_info` | New draw |
| Flex Beat (flex_beat) | `flex_beat_page` | Stock's fifteen in place of Melodee's |
| Knob FX (knob_fx) | `knob_fx_page`, `shell/knob_fx`, core `engine/effects*` | Stock's list and parameters; VST2 effects at the end |
| Compressor (compressor) | `compressor_page`, core `engine/master_comp` | Sidechain is Melodee's own: hidden |
| Fader (fader) | `fader_page`, `shell/fader`, `shell/takeover` | Melodee's context overrides checked against stock |
| MIDI Config (midi_configuration) | `midi_config_page`, `shell/midi_config_rows`, `shell/midi_io` | 1.4 headings, Usage Monitor, Dev Enhancements rows |
| Project (project) | `project_page`, `shell/project_store`, `shell/autosave` | `.xpj` only, stock's folders |
| SD Card Access (1.2) | `card_access_page`, `shell/card_access`, base `card_share` | New draw |
| Shift + Pad 1-16 | `shell/shift_pads`, `shell/shift_pad_jobs` | Stock's sixteen jobs |
| Lights | `shell/lights`, `shell/pad_lights`, `shell/meter_lights`, `shell/pad_colour` | Checked against stock |
| VST2 Knob FX (1.4) | `plugin/vst2_instance`, `plugin/vst2_abi.h`, `plugin/plugin_files` | Stock's folder, `plugin.json`, params 0-5 |

Hidden in Purist (Melodee's own): Keys, Sounds, Edit, Roll, Motion, Mod,
Scenes, Punch, chains (Rack, Bus, Master), Follow, Cloud, Layers, Looper,
plug-in instruments and their pages, Print, Auto Sample, Stems, Mixer, the
encoder menu, lessons, light show, screensaver, companion screens.

## Controls to bring back to stock

From `MELODEE_PARITY.md`'s decisions table, the jobs Melodee moved or added.
Each is checked against stock in a comparison session before it changes.

| Control | Melodee | Purist |
| --- | --- | --- |
| Pad Bank | Hold + pad selects a track; tapped twice opens the track grid | Stock's |
| Seq | Tap to look, hold to steer | Stock's |
| Shift + Seq | Step Edit group (Steps, Roll, Motion) | Stock's |
| Shift + Knob FX | FX SELECT, Melodee's chains | Stock's |
| Note Repeat | Double tap opens Arp | Stock's |
| Mute | Kit pads or tracks by page | Stock's |
| Shift + Sample Select | Save Sample or save sound by track | Stock's |
| Shift + − / + | Undo / redo | Stock's |
| Push | Next card on Stage; Edit on Keys | Stock's |
| Shift + pad in the browser | Loads onto the next empty pad | Stock's |
| MIDI notes in | Selected track and per-track channels | Stock's |

## Facts to plan around

- Stock 1.4 starts a card app from the card's top-level `autorun.sh`, and
  only with Developer Mode on. Purist users switch it on once in stock (MIDI
  Config, Dev Enhancements).
- LoadPin on 1.4 refuses our kernel modules: the panel stays on `st7796s`,
  there is no Screen Mirror, and I2S runs at 44.1 kHz only.
- Local stock files: factory kits and demos from `/content` (data version
  27-28), 37 saves by 1.3.0.12 (data version 28), 3 by 1.2.1.2. **No 1.4.0.8
  saves yet.**
- One 1.3.0.12 save holds 717 key names and 2,671 leaf paths;
  `mpc_project.cpp` reads about 190 names. The clip matrix, arpeggiator, XY
  pad, Q-Link and snapshot blocks are on no MPC Sample page. They must
  survive a save.
- VST2 in stock (probe, 2026-11-22): only `<card>/VST2 Plugins/<maker> - VST - <name>/`
  is scanned; `plugin.json` keys name, manufacturer, version, category, uid,
  isInstrument / kind, numInputs, numOutputs, file64 / file32 / file; two
  instances per Knob FX; K1-K3 params 0-2, Shift + K1-K3 params 3-5,
  labelled Param 1-3; 44.1 kHz, 128-frame blocks.

## Comparison sessions

Each session follows a written script. Kerem switches the MPC to stock,
presses the controls the script lists, and switches back.

- Before: the script lists every press, the project to open, and what is
  captured.
- Captured: stock saves of each project the script makes, stock screenshots,
  and audio recorded on the Mac over USB-C.
- After: start our app again with
  `systemd-run --unit <name> /bin/sh <card>/autorun.sh` or the autorun
  prompt. Delete test projects from the card.

Results go in `reference/purist/` (screens, saves, recordings), outside the
release zip. Factory samples are never copied there.

## Open questions (ask before the phase that needs them)

1. Stock bugs from the 1.4.0 known issues ("Disk Too Slow" while scrubbing a
   long sample, a quickly copied sequence starting muted): copy or fix?
   Proposed: fix.
2. Where Purist saves projects: stock's own folders (card
   `MPC-Sample/Projects`, internal `/data/UserContent/Projects/User`,
   autosave `/data/TempProjects`)? Proposed: yes, so both apps see the same
   projects.
3. Settings: read and write stock's settings file, or keep Purist's own?
4. Screen font: three or four real faces drawn on the real pages at 1× and
   2×. Kerem picks.
5. Sound parity: what residual counts as a match in a null test.
6. Updates: Melodee's web page at melodee.local, or only the card zip?

## Phases

### Phase 0: Purist builds and runs
- [ ] `src/purist/`: app entry over the base runtime, Purist's page map pointing at Melodee's pages as they are, the Purist profile hiding Melodee's own pages and keys.
- [ ] Makefile target `build/purist`; `./build.sh` builds both apps; `device.py start --app purist`.
- [ ] Find how to take stock screenshots and record stock audio over USB with stock 1.4.0.8 running.
- [ ] Comparison session 1: one stock save per feature (pad play types, chop, 16 Levels with Tune (Scale), each Pad FX, Knob FX, Flex Beat, compressor, song, VST2 Knob FX); a screenshot of every page; reference audio for each pad play type, filter type and effect.

### Phase 1: `.xpj` as the project file
- [ ] Load keeps the opened JSON beside the model; save patches changed fields only.
- [ ] New project from a stock-saved template.
- [ ] Round trip: every local stock file and every session save opens and saves to equal JSON.
- [ ] `<name>_[ProjectData]` written and read as stock does; stock's folders.
- [ ] Comparison session: stock opens and plays Purist saves.

### Phase 2: buttons, Shift jobs and lights
- [ ] Stock's button map (the table above) and Shift + Pad 1-16.
- [ ] Lights checked against stock.

### Phase 3: screen frame and Sample mode
- [ ] Font picked (open question 4); header, lists, cards, pop-ups and warnings in stock's layout.
- [ ] Sample mode's B1-B3 groups as stock (B1 Trim / Mix / Amp Env, B2 Tune / Play, B3 Filter / Filt Env), checked in a comparison session.
- [ ] Each of the seven pages' contents and K1-K3 compared with session screenshots; differences fixed in Purist's handlers.
- [ ] Sample mode's seven pages, Chop and Resample Pad drawn as stock.
- [ ] Null tests of pad play types and filters against session audio.

### Phase 4: recording and the browser
- [ ] Sample Record, Recall, Input Config, Sample Select and Save Sample drawn as stock.
- [ ] Playback right after a sequence-length take; Shift preview volume.

### Phase 5: sequencer
- [ ] Sequences, Step Edit with Preview, Time Correct drawn as stock.
- [ ] Seq, Note Repeat, Erase and Mute as stock.
- [ ] Timing and MIDI clock compared with stock.

### Phase 6: Song
- [ ] Song page as stock's step list over `model/song_steps.h`.
- [ ] Export as mixdown and as a new sequence.

### Phase 7: effects
- [ ] Pad FX, Knob FX and Compressor drawn as stock.
- [ ] Flex Beat's fifteen and Knob FX's list as stock's.
- [ ] Each effect null-tested against session audio; residuals logged.

### Phase 8: fader, MIDI Config, Project, SD Card Access
- [ ] Fader targets and takeover as stock.
- [ ] MIDI Config with 1.4's headings, Usage Monitor and Dev Enhancements rows.
- [ ] Project page and SD Card Access drawn as stock.

### Phase 9: VST2 effects
- [ ] Scan card-top `VST2 Plugins`, read `plugin.json`, list effects at the end of Knob FX, map params as stock, save their state as stock does.

### Phase 10: release
- [ ] Own autorun entry and release zip; install steps with the Developer Mode step.
- [ ] README and a short guide that points to Akai's guide and lists any differences.
- [ ] Kerem plays a full session on Purist and on stock.

## Log

- 2026-11-30: plan written. Name, target 1.4.0.8, reference sessions, code in melodee-sample and stock layouts picked by Kerem.
- 2026-11-30: Sample mode corrected: Basic matches stock's seven page names, not stock's B1-B3 grouping or page contents.
