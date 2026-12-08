---
name: ui-change
description: Any visual or layout change: styling, new controls or panels, painting, theming, redesign work.
---

# UI changes

1. Look at the current state first (the owner sends window captures, or launch it).
2. For design questions show a mock-up (HTML is fine) and get approval before coding. Check that the mock-up matches the real component structure.
3. Implement shared look in `JUCEAppBasics` (`Theme.h`, `CustomLookAndFeel`, shown in the `ThemeGallery`), not per app. Use tokens and colour roles, no typed colour values.
4. Build, launch, say what to check, iterate on feedback. A rejected change is reverted, not patched over.

## Check
- Dark and Light, every accent, S/M/L control size where the app has it.
- Extreme aspect ratios and the smallest window: no overlapping or clipped labels, controls or dialog buttons. Long lists scroll.
- Touch: nothing may depend on hover. iOS safe areas and rotation.
- `--noconfigui` hides configuration controls only.
- Paint cost: only repaint what changed, rate-limit meter updates, cache static layers carefully (check the software renderer, which Linux and the Raspberry Pi use).
- Setting colour or look options must not interrupt audio or reconnect.

## Standing decisions
- Redesign means new component looks inside the existing layouts, not a structural re-layout.
- Palette (Dark/Light) plus five accents (Green default, Red, Blue, Pink, Laser); accent stored by name. Mute is always red.
- Material Design SVG icons from JUCE-AppBasics, drawable buttons recoloured on look-and-feel change.
- Settings dialogs look and behave like the existing ones.
- Details: `docs/redesign/DIRECTION.md`, `PLAN.md`, `VERIFICATION.md`; tools `Tools/ThemeSheet`, `Tools/PaintBenchmark`.
