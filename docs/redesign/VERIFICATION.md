# Verification routine for UI changes

What to run before a UI change is merged. Screenshots and benchmark results stay outside the repository.

## 1. Build all apps

On macOS, per app (`Builds/MacOSX`, `MemaMo/Builds/MacOSX`, `MemaRe/Builds/MacOSX`):

    xcodebuild -project <app>/Builds/MacOSX/*.xcodeproj -configuration Release CODE_SIGNING_ALLOWED=NO build

Only the signing step fails without a signing identity; compile errors show as `error:` lines. Windows and Linux are built by the
`ci-*` workflows on every push.

To run an unsigned build locally, sign it ad hoc. Mema needs the audio input entitlement, otherwise macOS silently blocks audio:

    codesign --force --deep -s - --options runtime --entitlements <file with device.audio-input> Mema.app

Do not use the multicast entitlement for an ad-hoc build, it needs a provisioning profile and the app will not start. Back up
`~/Library/Mema*` before running the apps, they rewrite their configuration.

## 2. Tests

`Tests/CMakeLists.txt` builds `MemaTests` on every platform (the Projucer project only exports a Linux makefile):

    cmake -S Tests -B build/tests -DCMAKE_BUILD_TYPE=Release && cmake --build build/tests -j8
    build/tests/MemaTests_artefacts/Release/MemaTests

Theme values are pinned in `ThemeGoldenValuesTest`: dump the value from the running code, never type it.

## 3. Colours: Dark, Light and every accent

`Tools/ThemeSheet` renders the basic blocks in both palettes with all accents into one image. Look at the text on the accent fill,
the mute red and the crosspoint and meter colours.

## 4. Paint cost

`Tools/PaintBenchmark` times the heaviest views (meterbridge with 16 channels, 2D field 7.1.4, crosspoint matrix 16x16). Compare a
revision with the one before it by exporting both and pointing `MEMA_ROOT` and `APPBASICS_ROOT` at them:

    git archive <revision> Source Resources | tar -x -C /tmp/old/mema
    git -C submodules/JUCE-AppBasics archive <revision> | tar -x -C /tmp/old/appb

Run it with and without `BENCH_SOFTWARE_RENDERER=1`. The software renderer is what Linux targets use, and it is the one that
exposed an expensive cached image on the meterbridge that the native renderer hid.

On the Pi 5, run the benchmark with `BENCH_SOFTWARE_RENDERER=1` for the old and the new revision and compare the ratios; the
absolute numbers of a Mac say little about the Pi.
