---
name: build-and-launch
description: Building the app(s) and launching them for testing on macOS, Linux or Windows.
---

# Build and launch

## macOS (unsigned, for verification)
Export with Projucer, then per app (`.`, `MemaMo`, `MemaRe`):

    <Projucer> --resave <app>.jucer --fix-missing-dependencies
    xcodebuild -project <dir>/Builds/MacOSX/*.xcodeproj -configuration Release CODE_SIGNING_ALLOWED=NO build

`Resources/Deployment/macOS/build_*_CI.sh` do this including Projucer (run them from their directory). `build_Mema.sh` and friends need the owner's provisioning profile.

## Launching for the owner
1. Back up `~/Library/Mema*`; quit older instances.
2. Ad-hoc sign: `codesign --force --deep -s - --options runtime --entitlements <file> <App>.app`.
   Mema needs `com.apple.security.device.audio-input`, otherwise macOS silently blocks audio (no sound, no meters). Do not add the multicast entitlement: the app then does not start. Loading third-party plug-ins additionally needs `com.apple.security.cs.disable-library-validation`.
3. Before reporting "no audio" as a code regression, rule out signing and microphone permission.
4. Mema is a menu bar app (Options -> Show as standalone window). Mema.Mo and Mema.Re need a running Mema of the same protocol version; an installed older release will not accept them.

## Linux / Windows
Scripts in `Resources/Deployment/Linux` and `Resources/Deployment/Windows` (also used by CI). Windows uses the VS2026 exporter on GitHub.

After launching, say what to look at, wait for the owner's verdict, then quit and restore configurations.
