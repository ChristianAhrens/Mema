# CLAUDE.md - Mema

Audio matrix monitoring and control, JUCE/C++, personal open-source project (LGPLv3). Three apps:

- **Mema** (`Source/`): audio matrix and plug-in host; menu bar app, standalone window or `--headless` CLI. macOS, Windows, Linux (incl. Raspberry Pi 5).
- **Mema.Mo** (`MemaMo/`): remote monitoring (meter bridge, 2D fields, waveform, spectrum). Desktop and iOS.
- **Mema.Re** (`MemaRe/`): remote control (fader bank, panning, plug-in parameters, ADM-OSC). Desktop and iOS.

## Layout
- `Source/MemaProcessor/` audio engine, messages, network; `Source/MemaProcessorEditor/` Mema UI; `Source/MemaClientCommon/` code shared by Mo and Re.
- `Tests/`, `MemaMo/Tests/`, `MemaRe/Tests/`, `Tools/`, `docs/redesign/`, `Resources/Deployment/<OS>/`, `scripts/`.
- `submodules/`: JUCE, JUCE-AppBasics (shared own library, also used by Umsci), create-dmg, doxygen-awesome-css.
- Architecture diagrams are in `README.md` ("Architecture").

## Build and test
Projucer projects: `Mema.jucer`, `MemaMo/MemaMo.jucer`, `MemaRe/MemaRe.jucer` (versions are kept identical).

    cmake -S Tests -B build/tests -DCMAKE_BUILD_TYPE=Release && cmake --build build/tests -j8 && build/tests/MemaTests_artefacts/Release/MemaTests

More in the skills `build-and-launch` and `unit-tests`.

## Code conventions

- C++ with JUCE. Follow the style of the surrounding file (`m_` members, `s_`/`sc_` statics, `std::function` callbacks named `on...`).
- New files get the LGPLv3 copyright header of the other sources with the current year, the owner's name and this project; a short content description may follow it.
- Doxygen comments for new and changed classes and API, written so a new contributor gets both the detail and the overall picture. Where intent cannot be derived from code, say so instead of inventing it.
- Prefer enums over bools for modes, also in the persisted XML (store the enum value, not 0/1).
- `juce::MessageManager::callAsync` to get onto the message thread; no empty `postMessage` tricks.
- Strings: build with `<<`/`+` rather than `juce::String::formatted`; non-ASCII only via `juce::CharPointer_UTF8`.
- Platform specifics belong behind an API (e.g. `JUCEAppBasics::iOS_utils`), not as `#if JUCE_IOS` blocks in app code.
- Code must build on macOS, Windows and Linux (x64 and arm64); no `M_PI` or other non-standard extensions.
- New or removed sources and resources must be entered in the `.jucer` project(s). `Builds/` and `JuceLibraryCode/` are generated and ignored: never edit them.
- Editor/LSP diagnostics about `JuceHeader.h` are false positives; only a real build counts.
- Reusable functionality goes to the shared submodule, app-specific functionality stays here. Keep a component to its own responsibility; add a base class or controller instead of growing an unrelated one.
- Config persistence: update `isValid()`, the default config in `Resources/` and the load/dump paths together; trigger a dump after changes, and not on every step of a drag.

## Domain rules
- The audio path comes first: no UI setting may interrupt audio, no blocking work on the audio thread.
- Never assume a channel count limit.
- State must be correct without the Mema UI ever having been opened, and consistent across UI, CLI, config and all clients.
- A feature in a shared client concern applies to Mema.Mo and Mema.Re alike.

## How to work with the owner

- Answer in the language of the request (English or German). Everything that lands in the repository is English.
- **Stay in the asked scope.** "Update the readme" does not mean the changelog. Things you notice on the way are named and offered, not fixed silently.
- **Analyse before changing** when the request is a question or says "suggest". For larger work propose phases, wait for approval, and stop after each phase for review and commit.
- **Root cause, not guesses.** Reproduce or trace first, add temporary debug output if needed (and remove it afterwards). Say what was verified and what was only reasoned. If fixes make things worse, revert and take the issues one at a time.
- If the owner narrows a regression to a commit, investigate that commit instead of proposing generic hardening.
- The owner often changes or commits files in between. Re-read before editing and never revert deliberate edits.
- Several sibling repositories live next to this one (`../Mema`, `../Umsci`, `../NanoOcp`, `../Jumpy`, `../Diorascii`) and serve as references. Read them freely, change them only when asked.

## Git rules (binding)

- Commit, push, tag and release **only when asked**. The owner normally commits reviewed work and pushes; force pushes are always done by the owner.
- **No `Co-Authored-By` or other AI trailer**, whatever the tool's default says.
- Never rewrite history that exists on `origin` unless explicitly asked, with the branches confirmed first. Released tags and `main` are never rewritten.
- Every commit builds and passes the tests on its own, including its submodule pointers.
- History must make sense to an outside developer: no internal plan or step numbers in commits, comments or changelog.
- Branches: `feature/<Name>` off `develop`, merged with `--no-ff`. `main` only receives releases.

Details: skill `commit-and-history`.

## Safety on the owner's machine

- The apps rewrite their configuration. Back up `~/Library/Mema*` before launching them and compare or restore afterwards; never overwrite a configuration without asking.
- Window captures only; do not take full-desktop screenshots. Screenshots, recordings, logs and mirror builds stay out of the repository (scratchpad).
- Never write host addresses, credentials, signing identities or private e-mail addresses into files of this public repository.

## Skills (`.claude/skills/`)
| Skill | Use for |
|---|---|
| `build-and-launch` | building and starting apps for testing |
| `unit-tests` | tests |
| `ui-change` | anything visual |
| `commit-and-history` | commits, rebases, history |
| `release` | version, changelog, tag |
| `update-docs` | README, changelog, doxygen |
| `update-submodules` | JUCE and other submodules |
| `ci-and-packaging` | workflows, installers, packages |
| `audio-and-protocol` | processing, plug-ins, network, CLI |
