# App redesign: plan for the next stage

Status: updated 2026-11-29 (see section 0 for what is built). Originally a draft of 2026-11-28. Written at the end of the "Stage 2" redesign (Mema 0.12.0, Umsci 0.6.4) so that a new working session can pick up without the history of the previous one.

Scope: Mema (menu bar app and its UI), Mema.Mo, Mema.Re (all in this repository) and Umsci (repository `../Umsci`), plus the shared library JUCE-AppBasics (submodule `submodules/JUCE-AppBasics` in both repositories).

## 0. Built state (2026-11-29)

The component redesign inside the existing layouts (decision in `DIRECTION.md`) is implemented and merged into `develop` in Mema and Umsci; nothing of it is pushed or released yet. AppBasics carries it on `feature/RedesignSupport`.

| Stage | State |
|---|---|
| R0 direction | answered, `DIRECTION.md` |
| R1 tokens | built: radius, spacing, alpha, type tokens and the new colour roles (`Surface*`, `StateTextOnAccent`, `Metering*`), pinned in `ThemeGoldenValuesTest` |
| R2 building blocks | built and shown in the ThemeGallery: buttons, mute, icon button, sliders, combo box, tick box, scroll bar, popup menu, text editor (also in alert windows), tabs, tree view, toolbar plate |
| R3 apps | built for Mema, Mema.Mo (meter bridge, 2D fields, waveform, spectrum), Mema.Re (matrix, panning, header plate), the discover view and Umsci (plate, panels, scene helpers); checked live in Dark and Light and with the accents |
| R4 verification | `docs/redesign/VERIFICATION.md`, `Tests/CMakeLists.txt`, `Tools/PaintBenchmark`, `Tools/ThemeSheet` |

Still open:

- Push order: AppBasics first (`feature/RedesignSupport`, then `master`), then Mema and Umsci, so that the submodule pointers resolve.
- Windows and Linux were not built locally; the CI run after the push is the first check there.
- Paint cost on the Raspberry Pi 5 is not measured. Run `Tools/PaintBenchmark` with `BENCH_SOFTWARE_RENDERER=1` on the old and the new tree.
- Dialogs (connection, custom parameter, external control, upmix settings) were not looked at in the running apps.
- At very small Umsci window sizes the toolbar plate covers the top of the first panel handle (the overlap existed before the redesign).
- Parked ideas: value label while dragging a slider, more room in alert windows, evaluating CMake instead of Projucer.
- Lime accent in the Light palette has low contrast (limit of the colour itself).

Sections 1 to 5 below are the original text and describe the situation before this work.

## 1. Where we are

### 1.1 What "Stage 2" was, and that it is finished

Stage 2 was a redesign **without a layout change**: keep contents, functions, palettes (Dark/Light), the five accent colours and the Material Design SVG icons; add a central design foundation and building blocks with defined states. It is released:

| Repository | Release | Notes |
|---|---|---|
| Mema (with Mema.Mo, Mema.Re) | 0.12.0 | see `CHANGELOG.md` |
| Umsci | 0.6.4 | |
| JUCE-AppBasics | `master` (fast-forwarded to the redesign support commits) | `ThemeGallery` target included |

What exists now and can be relied on:

- **Central theme** in AppBasics: `Source/Theme.h` (namespace `JUCEAppBasics::Theme`) with `AccentColour`, `ControlsSize`, `Alpha::*`, `Size::*`, `Type::*`; colour roles as `CustomLookAndFeel::ColourIds` (`State*`, `Overlay*`, `Surface*`) next to the existing JUCE colour ids; `CustomLookAndFeel::applyPaletteStyle` / `applyAccentColour` (one place, notifies all components).
- **Building blocks with states** (hover, pressed, focus, disabled), all in `CustomLookAndFeel`: text button, icon button, `ToggleStateSlider` (also Umsci's spread slider), combo box, tick box, scroll bar, popup menu highlight, tooltip, hyperlink, call out box. State rules: hover/pressed are an overlay of the text colour (`Alpha::hover` 0.12, `Alpha::pressed` 0.18), focus is a 1 px outline, disabled is alpha 0.5 (icon buttons 0.4, hard-coded by JUCE).
- **Shared client code**: `AboutComponent`, `ClientApplication` scaffold, `ControlsSize` (AppBasics); `MemaClientMainComponentBase` (connection state machine, fullscreen, pairing token dialog, look-and-feel menu handling) and `MemaClientAppConfigurationBase` (Mema.Mo and Mema.Re).
- **`ThemeGallery`** (`submodules/JUCE-AppBasics/ThemeGallery`): Dark and Light side by side with accent choice; the reference for every building block. Extend it first when a block changes.
- **Tests**: `Tests/Source/ThemeGoldenValuesTest.cpp` pins the colour roles of both palettes and the accent logic (`MemaTests`); `MemaMoTests` and `MemaReTests` exist. Umsci has no tests.

### 1.2 What was decided (still binding)

- Palette is an input (Dark/Light), never the operating system for the clients; the window title bar always follows the operating system. Mema "Automatic" and Umsci "Follow host" follow the OS day/night mode.
- Accent colours: Green (default), Red, Blue, Pink, Laser; stored by name, unknown values fall back to Green (no migration).
- Mute is always the fixed red. Two-dimensional field legends stay JUCE channel abbreviations. Fixed 2D field colours stay.
- Mema has no controls-size concept, Mema.Mo at most for the toolbar, Mema.Re and Umsci keep S/M/L (35/50/65 px; Umsci scene factor 1.0/1.5/2.0); default is S.
- `--noconfigui` stays as it is.
- Typography so far is token-only (values unchanged, family is the JUCE default).

### 1.3 What is open from Stage 2

None of these block starting the next stage, but they should be closed or consciously carried:

| Item | Why it matters |
|---|---|
| Windows and Linux (Raspberry Pi 5) builds of the redesigned UI were never built or looked at | the colour roles are resolved in every `paint()` without caching; the Pi 5 cost is unmeasured |
| Umsci connected to a simulator: spread slider and scenes were never seen | no Umsci screenshots with data exist |
| Real iOS device | only unsigned generic-device builds were checked |
| About popup of Mema.Mo and Umsci, "connection rejected" path and the fullscreen shortcut after the base class refactoring | only reasoned, not exercised |
| Rest of the client refactoring: menu dispatchers, `performConfigurationDump` / `onConfigUpdated`, `returnToDiscover`; tests for the connection state transitions | the state machine hangs on GUI components, so tests need a seam first |
| Known limits: icon button disabled 0.4, rotary pressed overlay stays while dragging, ThemeGallery shows neither list box nor vertical scroll bar | documented, acceptable |

## 2. Working rules for the next session

These come from the project owner and apply to every step:

- **No push, no tags, no release by the assistant.** The owner pushes. Never rewrite history that exists on `origin`; rewriting is limited to unpushed commits, and the scope is confirmed first.
- **No `Co-Authored-By` trailer** in commit messages. Commit messages are English, short subject, body explains the why.
- **History must be readable for an outside open-source developer.** No internal plan numbering (no "Stage C3", no document references) in code comments, commit messages or the changelog. Group commits by the change they make, not by the order of work.
- **Every commit builds and passes the tests on its own**, including the submodule pointer: an AppBasics change needs the AppBasics commit first, then a pointer commit in Mema and Umsci.
- **Screenshots and recordings are not committed.** Keep them outside the repositories (scratchpad or `/tmp`).
- **Never touch the owner's configuration** under `~/Library/Mema*/` and `~/Library/Umsci/` without a backup and a hash check after restoring. Test with a copy or a fresh configuration.
- Ask before outward-facing or irreversible actions.
- Branch model: feature branches off `develop`, merged `--no-ff`; AppBasics `master` is fast-forwarded. Releases go `develop` to `main`.
- The project documents are written in English from here on.

## 3. Proposal: how to continue

The proposal is deliberately staged so that **every stage ends in a state that can be merged into `develop` and released**. A TestFlight build expires after 90 days, so a release capability must exist at the end of each stage; a stage must not leave the apps half converted.

### Stage R0: decide what "complete redesign" means (no code)

**Status (2026-11-28):** largely answered in `docs/redesign/DIRECTION.md`: no structural layout change in any app; the components get a new look (radius, mute outline, crosspoint, meter scale, toolbar plate) inside the existing layouts. Open points are listed in its section 6; R1 should start with the tokens in its section 4.

The earlier plan ended at "redesign of components without a layout change". A redesign that changes layout and look beyond that was intended but has never been written down. Nothing below R1 should start before this is answered by the owner. The assistant prepares the questions and a visual reference; the owner decides.

Questions to answer, per app and for the shared language:

1. **Goal:** what should be better for the user: orientation, touch operation, density, appearance, consistency between the four apps? Which of these is the priority?
2. **Layout freedom per app:** which views may change structurally?
   - Mema: menu bar call out with the routing matrix, input/output strips, meter bridge, plug-in strip, free window.
   - Mema.Mo: meter bridge, three 2D field formats, waveform, spectrum.
   - Mema.Re: fader bank / crosspoint matrix, panning formats from LRS to 9.1.6, plug-in controls.
   - Umsci: scene with soundobjects, upmix indicator, level meter, panels with grab pills.
3. **Visual language:** corner radius (controls are square today), spacing scale, elevation (borders vs. shadows vs. surfaces), typography (keep the JUCE default font or ship one; size scale), density, icon style on top of the Material Design pool.
4. **Palettes:** are the two palettes and five accents final, or may surfaces and contrast values change (only the values; the mechanism exists)?
5. **Platforms:** which must be first-class: macOS, iOS/iPadOS touch, Windows, Linux/Pi 5 kiosk (software rendering, small displays 800x480 up to 1280x800)?
6. **Constraints:** what must not change (muscle memory, documented screenshots in the READMEs, the `--noconfigui` behaviour, config compatibility)?
7. **Reference:** any apps or screenshots the owner wants to take as direction.

Deliverables: `docs/redesign/DIRECTION.md` (answers, priorities, non-goals) and, if wanted, a click-through mock or annotated sketches per app, kept outside the repository or as text only.

### Stage R1: foundation extension (small, no visible change unless decided in R0)

Extend `Theme.h` and `CustomLookAndFeel` only where R0 needs it, in this order, each as its own mergeable change:

1. Tokens that do not exist yet: radius scale (`Size::calloutRadius` is the only one), spacing scale (the apps use literals), elevation / border roles, typography scale (and font family if decided). Convert literals in the apps to tokens without changing pixels first.
2. Extend `ThemeGoldenValuesTest` for every new token and role; keep the "dump from the running code, do not type values" rule.
3. Extend `ThemeGallery` so each new token is visible in both palettes.
4. Decide and implement the caching question for role colours (resolve in `lookAndFeelChanged` instead of every `paint()`) only if the Pi 5 measurement or the new drawing cost makes it necessary.

### Stage R2: building blocks in the new visual language

Restyle the blocks in `CustomLookAndFeel` in the order of how often they appear: text button, icon button, `ToggleStateSlider` / sliders, combo box, tick box, scroll bar, text editor, popup menu, alert window, tooltip, call out box, load bar, meters. Each block: gallery first, then golden values, then the apps. Rules from Stage 2 stay (overlay states, 1 px focus outline, disabled alpha).

Gate: the gallery is signed off by the owner before any app layout changes.

### Stage R3: app by app

Suggested order (smallest risk and shared code first), each app a releasable step:

1. **Mema.Mo** and **Mema.Re** together where they share base classes; first the common frame (toolbar, status, connection screens, settings menu), then the views.
2. **Umsci** (separate repository; needs a simulator for any visual check, and has no tests).
3. **Mema** (menu bar app; call out and free window; most platform-specific).

For every app: inventory of views and states, the decisions from R0 applied view by view, a runnable check in Dark and Light and with every accent, and the same check on the smallest target display.

### Stage R4: verification and release routine

Because the verification tooling of Stage 2 lived outside the repositories and is gone, rebuild what is needed, in the repository where it helps others:

- A script or documented procedure to build all apps and run `MemaTests`, `MemaMoTests`, `MemaReTests` (macOS first, Linux/Windows by CI).
- A repeatable screenshot procedure for the apps and the gallery (outputs stay outside the repository), including a pixel comparison to detect unintended changes.
- CI builds for Windows and Linux so that the redesigned UI is at least compiled there on every change.
- A measurement procedure for the Pi 5 (paint cost of the heaviest views: Mema.Re matrix with many channels, Umsci scene, Mema.Mo meters).

## 4. Suggested first steps for the next session

1. Read this file, `CHANGELOG.md`, `submodules/JUCE-AppBasics/Source/Theme.h`, `CustomLookAndFeel.{h,cpp}` and the `ThemeGallery` sources.
2. Run the ThemeGallery and the four apps to see the current state in Dark and Light (back up the configurations first, see section 2).
3. Close or consciously carry the open items in 1.3; at least build for Windows and Linux.
4. Walk through Stage R0 with the owner. Do not design before the answers exist.
5. Create the working branches: `feature/RedesignFoundation` (Mema, Umsci) and `feature/RedesignSupport` (AppBasics), then proceed stage by stage.

## 5. Background

- The analysis of the four apps (views, modes, command line parameters, mechanics, open questions) and the Stage 2 specification and logs were written in German in `docs/ui-analysis/` during the previous stage. They contained several hundred screenshots and are deliberately not part of the history. The text of these documents exists on the local branch `redesign/stufeC-bausteine` of the owner's Mema clone (`docs/ui-analysis/00`-`16`), if details are needed; the facts that still matter are summarised above.
- Mema.Re and Mema.Mo can only be tested meaningfully against a running Mema. A third-party plug-in can be loaded for Mema.Re by an AU/VST3; on macOS a mirror build must be signed with the `disable-library-validation` entitlement for that.
