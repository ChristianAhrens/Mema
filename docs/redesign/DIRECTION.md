# App redesign: direction (answers to Stage R0)

Status: 2026-11-28. Written by the desktop design session that ran alongside the analysis, the bug fixing and Stage 2. It records what the owner decided there, the visual language that was mocked up and accepted, and what is still open. `PLAN.md` stays the process document; this file holds the decisions. Where this file and `PLAN.md` section 1.2 disagree, ask the owner; nothing here overrides a later decision.

Visual reference: the design canvas "Mema Redesign Mockups" (claude.ai artifact, owner's account: https://claude.ai/artifact/HyQ87yKkUNodKVr27p4SyN), page **"Stufe 2 · auf Basis der Analyse"**. It holds the building block catalogue (`S2Katalog`) and the Mema.Re matrix today/target pair (`S2ReMatrix*`), with tweaks for Dark/Light, all five accents and `--noconfigui`. The page **"Vorentwurf (veraltet)"** is an early draft made before the code analysis; it contains facts that the analysis disproved and must not be used as a reference.

Labels used below: **decided** = the owner chose it explicitly; **accepted** = shown in the mock-up and approved by the owner without change; **proposal** = shown or written, not yet approved; **open** = needs an answer.

## 1. What "complete redesign" means

- **Decided:** the redesign of all four apps is a redesign of the **components without a structural layout change**. The owner judged this "the sensible maximum for now" for every app, after three levels of invasiveness were mocked up (theme only / components / layout and structure).
- Stage 2 as released (Mema 0.12.0, Umsci 0.6.4) delivered the foundation and the states. It did **not** yet change the look of the components: controls are still square, mutes are still filled, crosspoints and meters are drawn as before. That visual change is the next stage. In the terms of `PLAN.md`: R1 (only the tokens listed in section 4) and R2 (the blocks in section 3), then R3 applies them app by app **inside the existing layouts**.
- **Not pursued (decided):** the "Stage 3" layout ideas of the early draft: fixed side bar instead of floating toolbar icons, inspector column in Umsci, Mema.Re inputs as a channel list, status bars, view/format segmented controls instead of the settings menu.
- Allowed within "no layout change": local corrections where a component overlaps or hides content (examples in section 5). Each one is named in this file or asked first.

## 2. Answers to the R0 questions

| # | Question (PLAN.md R0) | Answer | Status |
|---|---|---|---|
| 1 | Goal and priority | The apps should look less raw and be generally improved while keeping contents, functions and colour schemes. **Consistency between the four apps comes first**, then appearance, then clear states. **Touch is a goal** as far as the apps are deployed on touch devices: Umsci, Mema.Mo and Mema.Re on iOS/iPadOS and on touch-capable Linux must work fully by touch. Density was not named as a goal. | decided |
| 2 | Layout freedom per app | None structural, for all four apps (section 1). Views and their arrangement stay; components are redrawn in place. | decided |
| 3 | Visual language | Section 3 and 4. Corner radius 3 px for controls; surfaces instead of borders; mute off as outline; crosspoint and meter drawing as specified. Font family stays the JUCE default. Spacing scale and elevation beyond surfaces: not discussed. | accepted (blocks), **open** (spacing, menu font size, see 6) |
| 4 | Palettes | The two palettes and five accents are final, with unchanged values (accent values: Green `#228B22`, Red `#FF4500`, Blue `#1E90FF`, Pink `#FF1493`, Laser `#D1FF4F`). New roles may be derived from them. | decided |
| 5 | Platforms | macOS as today; **iOS/iPadOS** (Umsci, Mema.Mo, Mema.Re) and **touch-capable Linux** must work by touch; the **Raspberry Pi 5 kiosk is a release requirement** (software rendering, small displays). Windows: not discussed, builds as today. | decided |
| 6 | Constraints | `--noconfigui` unchanged (hides the toolbar, in Mema.Re also plug-in enable/post); Mute is always the fixed red; 2D field legends stay JUCE channel abbreviations and must stay visible; Material Design SVG icons from AppBasics are kept, no other icon style; accent stored by name without migration; native window title bar. | decided |
| 7 | Reference | The design canvas named above. No external apps were named. | decided |

### 2.1 Consequences of the platform and touch decisions

These follow from R0 Q1 and Q5. They are requirements for R1–R4, not design decisions; how to meet them is open.

- **Pi 5 performance is a gate, not an observation.** The measurement procedure of `PLAN.md` R4 (paint cost of the Mema.Re matrix with many channels, the Umsci scene, the Mema.Mo meters) is needed **before** R2 changes the drawing, as a baseline, and again before each release. The caching question of R1 item 4 (resolve role colours in `lookAndFeelChanged` instead of every `paint()`) must be decided on these numbers. The new drawing of section 3 (scale labels and grid lines, arcs, plates, overlays) must not make the heaviest views slower on the Pi 5 than the baseline without the owner's consent; static parts such as meter scales and grid lines are candidates for caching.
- **Touch is part of every block's definition.** For each block in section 3, the mock-up and the `ThemeGallery` must show that it works without hover: hover may add feedback but must never be the only way to see a state or to reach a function (e.g. the value label while dragging must also appear on touch drag). Hit areas must be usable by finger at the controls sizes the apps use on touch devices; whether S (35 px) is enough as a touch default on iOS and the Pi kiosk is to be checked in R3, without changing the decided default S unless the owner agrees.
- **Small displays:** the Pi kiosk displays (800x480 up to 1280x800) are part of the "smallest target display" check of R3 for Mema.Mo, Mema.Re and Umsci, and for Mema's free window on Linux.
- **Consistency first** means that a block looks and behaves the same in all four apps before any app-specific refinement; where an app needs a deviation, it is named in this file.

## 3. Building blocks: target look

Applies to Mema, Mema.Mo, Mema.Re and Umsci alike, through `CustomLookAndFeel`, and is shown first in the `ThemeGallery`. The state rules of Stage 2 stay as implemented (hover/pressed overlay of the text colour with `Alpha::hover` 0.12 and `Alpha::pressed` 0.18, focus 1 px outline, disabled alpha). The mock-up used 0.08 for hover; the implemented 0.12 wins.

### 3.1 Text button and select button (B1) — accepted
- Corner radius **3 px** (today 0). Fill and text colours unchanged (`control fill` / `text primary`).
- On state of select buttons (Mema.Re "In n" / "Out m"): **accent fill**, text in an **on-accent colour**: white for Green, Red, Blue, Pink; **black for Laser**. This needs a new role or helper "text on accent" (section 4).

### 3.2 Mute button (B1) — accepted
- On: fixed red fill (`StateMuteColourId`), white text, unchanged.
- **Off: outline only** – transparent fill, 1 px border in a line colour (between surface and muted text; mock-up `#6A6A6A` Dark / `#9A9A9A` Light, derive from the palette, do not type), text in the muted text colour. Hover/pressed: the usual overlay plus border and text in the stronger colour.
- Reason: rows and columns of filled grey "M" buttons dominate large matrices.

### 3.3 Icon button (B2) — accepted
- States as implemented in Stage 2.
- **Toolbar plate:** the floating toolbar group of Mema.Mo, Mema.Re and Umsci sits on a subtle surface plate with the control radius (radius + 3 for the plate). This keeps the toolbar where it is, but separates it from content underneath (the Mema.Mo meter bridge range text collided with the icons). Size tokens stay (`Size::toolbarIcon` 30, `toolbarRow` 35).

### 3.4 Crosspoint rotary, `ToggleStateSlider` rotary (B3) — accepted
Mema.Re matrix (and every other rotary toggle slider).
- **Off:** only the background track (4 px, darker than the surface) and the stored value as a **thin 1.5 px arc in the muted colour**; **no thumb**.
- **On:** value arc 4 px in the **accent**, thumb (small filled circle) in the text colour.
- **Hover:** the **track becomes lighter** (track mixed ~20 % towards the text colour). No additional ring. A full circle at the arc radius was tried and **rejected** by the owner: it closes the open bottom segment of the rotary and has no meaning.
- **Dragging:** as on. The small value label (e.g. "−6.0 dB") in a pill in text colour that the mock-up shows is **left out for now**, enhancement option for later (section 6.1).
- **Focus:** 1 px outline around the cell with the control radius.
- **Disabled:** alpha as implemented.

### 3.5 Linear fader, `ToggleStateSlider` linear (B3) — accepted
Fader strip of Mema.Re after selecting an input or output (no Phase-5 screenshot exists of this view; the README showreel has one).
- Track 4 px rounded. **Off:** value as thin muted line, hollow thumb with the channel number in muted colour. **On:** value in accent, filled thumb in text colour with the number in surface colour. Dragging: as on; the value text next to the thumb is left out for now like the label in 3.4.

### 3.6 Mema crosspoint (`CrosspointsControlComponent`) — accepted
Mema call out and free window.
- **Off:** thin ring (1 px) in the line colour.
- **Hover:** ring 1.5 px in the text colour.
- **On (unity):** filled circle in the **accent** (today: text colour). Decided via tweak "crosspoint on: accent".
- **Partial gain:** 1 px accent ring with a **filled pie sector proportional to the gain** – the existing "moon phase" logic, in accent instead of text colour. A variant with a thick dark track ring and an accent arc was **rejected** by the owner because it did not match the other states.
- **Focus:** ring outside the crosspoint. **Disabled:** alpha.
- Rule: all crosspoint states lie on one scale: ring (off) → partial fill (gain) → full fill (unity).

### 3.7 Level meter, bar type (B16) — accepted
Mema and Mema.Mo meter bridges.
- **dB scale** with tick labels 0, −6, −12, −24, −48, −80 and faint grid lines **replaces the text "-80 ... 0 dBFS"**. Scale values match today's range (−80…0 dBFS).
- **Channel number below the bar** in text colour (muted when there is no signal), not on the bar.
- RMS in accent, peak in accent darker (Dark) / brighter (Light) as today, hold line 2 px grey (`MeteringHoldColourId`).
- Umsci's polygon level meter was not mocked; it should use the same roles.

### 3.8 Load bar (B15) — accepted
Mema PLoad/NLoad. Track in the recessed surface, control radius, normal fill in the "control on" colour, warning/critical/alert colours unchanged, label "PLoad n %" in text colour on the bar.

### 3.9 Combo box (B5) and text editor (B7) — accepted
Control radius; states as implemented. Text editor field on the window surface with 1 px line border, focus border in the outline colour.

## 4. Tokens and roles the target look needs (input for R1)

| Token / role | Value | Note |
|---|---|---|
| `Size::controlRadius` | 3 px | new; `calloutRadius` 8 stays |
| plate radius | `controlRadius` + 3 | toolbar plate |
| `TextOnAccentColourId` (or a helper on `Theme::AccentColour`) | white; black for Laser | select on state, Mema.Re/Umsci accent fills |
| line colour role for outlines | between surface and muted text, per palette | mute off border, Mema crosspoint off ring |
| track role | darker than the surface (Dark) / darker than the light surface (Light) | rotary and linear tracks, load bar track |
| `Type::menu` | 17 today | the owner decided 16 in the decision round, but `PLAN.md` 1.2 says "values unchanged": **confirm** (section 6) |

All other tokens of `Theme.h` stay. Every new token goes into `ThemeGoldenValuesTest` and the `ThemeGallery` (rules of `PLAN.md` R1).

## 5. Applying the blocks to the views (input for R3)

Mocked so far: **Mema.Re fader bank in matrix state** (size M), pixel-identical layout, blocks 3.1–3.4 applied, toolbar plate, thin scroll bars. `--noconfigui` only hides the toolbar plate.

Mocked up, approved and built (2026-11-29): Mema call out and free window (toolbar and plug-in row on plates, outline mute buttons); Mema.Mo meter bridge, 2D field, waveform, spectrum and discover; Mema.Re panning legend and plug-in header. The Mema.Re fader strip needed no change beyond the blocks. Not mocked yet; to be mocked and approved before the app is changed: Umsci scene, panels, connecting/disconnected.

Facts from the analysis that the mock-ups and R3 must respect (the early draft got them wrong):
- Mema.Re has no separate matrix mode: the matrix is the fader bank without a selection; selecting an input or output switches to a fader strip. Select buttons are exclusive across inputs and outputs.
- Mema.Re panning: loudspeakers are drawn as dashed axes with the JUCE channel abbreviation at the circle edge; the grey numbered circles are the **input knobs**, not loudspeakers.
- Umsci: the accent circles on the rings are **upmix channels** with JUCE abbreviations; loudspeakers are SVG icons without text; soundobjects are unfilled accent circles with a number.
- Mema.Mo 2D fields show abbreviations, guide lines and the range text; height field top left, LFE bar bottom right.

Local corrections that are allowed within "no layout change" (proposals, to confirm per view):
- Mema.Re panning size S: the channel abbreviations at the circle edge are partly covered by the input knobs in their default positions; keep the legend readable (E6 requires it to stay).
- Umsci: the out-of-sync hint text lies over the scene without a backdrop and covers ring elements; give it a backdrop.
- Umsci: "Re-fit to bounding cube" and the height annotation use the accent colour; check against the button style of 3.1.

## 6. Open questions for the owner (to close R0)

1. Menu font: 16 as decided in the decision round, or keep 17 as implemented?
2. Spacing scale and elevation: introduce tokens now or leave the literals until a view needs them?
3. Value label while dragging (3.4, 3.5): wanted?
4. Umsci level meter and 2D fields of Mema.Mo/Umsci: same line/track roles as above, or keep their current drawing apart from colours?
5. Order of the remaining mock-ups (suggestion: Mema call out, then Mema.Mo meter bridge, then Mema.Re panning and strip, then Umsci).

## 6.1 Answers to the open questions (2026-11-28)

The owner delegated 1 and 2 to the assistant ("whatever makes sense for the new design"; earlier decisions were based on the legacy design). Resolved as follows; the owner can still overrule.

1. **Menu font: 16.** One step fewer in the type scale (equals `dialogBody`), and the 3 px radius and 35 px rows read better with slightly smaller menu text. `Type::menu` changes from 17 to 16 together with the popup menu restyle in R2, not before, so the pixels stay unchanged in R1.
2. **Spacing scale: introduce now**, 4 px base: `Space::xs` 2, `s` 4, `m` 8, `l` 12, `xl` 16, `xxl` 24. Elevation stays surfaces plus 1 px lines (no shadows except the call out box). Literals in the apps are converted to the tokens view by view in R3, without changing pixels unless a view is redrawn anyway.
3. **Value label while dragging (3.4, 3.5): left out for now**, kept as an enhancement option for later. The slider blocks are restyled without it; if it is added later it must work on touch drag as well (section 2.1).
4. **Answered (2026-11-29):** the 2D fields of Mema.Mo use the same line and track roles as the meters (neutral outline and axes, faint level rings at the meter bridge ticks instead of the range text). Umsci follows the same scheme when it is redesigned.

## 7. Decision log (from the design session)

Earlier decisions of the analysis (E1–E14) and of the decision round before the bug fixing (E15–E30) are summarised in `PLAN.md` 1.2 where they still apply. Added in this session after the analysis:

| Date | Decision |
|---|---|
| 2026-10-31 | Components without structural layout change is the maximum for all four apps (section 1) |
| 2026-10-31 | Tweaks accepted: control radius 3; mute off as outline; Mema crosspoint on in accent |
| 2026-10-31 | Rotary hover: lighter track, no ring (rejected: full circle at arc radius) |
| 2026-10-31 | Mema crosspoint partial gain: accent ring with pie sector (rejected: dark track ring with arc) |
| 2026-10-31 | Building block catalogue approved otherwise unchanged |
| 2026-11-28 | Consistency between the apps is the first priority; touch must work fully where the apps are deployed on touch devices (iOS/iPadOS for Umsci, Mema.Mo, Mema.Re; touch-capable Linux) |
| 2026-11-28 | The Raspberry Pi 5 kiosk is a release requirement |
