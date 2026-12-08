---
name: update-submodules
description: Updating JUCE, JUCE-AppBasics, NanoOcp or other submodules and adapting code to breaking changes.
---

# Submodule updates

1. Check the submodule is clean, fetch, check out the requested tag or branch HEAD.
2. Read the upstream change list: what breaks, what is fixed, what behaves differently (rendering, modal dialogs, layout, signing scripts). Report all three, not just compile fixes.
3. Adapt the code, replace deprecated API, build, run tests.
4. Verify at runtime what a compiler cannot: audio, dialogs and menus (especially from the Mema call out), iOS rotation and safe areas.
5. One commit: pointer plus adaptation, e.g. "Updated submodule JUCE to tag x.y.z".

JUCE-AppBasics is shared with Umsci and other projects: changes there must stay generic, with self-explaining file names. It has its own branches and push by the owner; push order is submodule first. Keep both apps on the same AppBasics commit when a change affects both.

Do not edit anything inside `submodules/JUCE`.
