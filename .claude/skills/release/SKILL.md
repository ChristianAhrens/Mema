---
name: release
description: Preparing a version bump, changelog section, release merge, tag, or fixing the GitHub release workflow.
---

# Release

Only on request; push only when explicitly told to.

1. On `develop`: set `version="x.y.z"` in `Mema.jucer`, `MemaMo/MemaMo.jucer` and `MemaRe/MemaRe.jucer`; commit "Bump version to x.y.z".
2. Merge `develop` into `main` with a merge commit.
3. On `main`: turn `[Unreleased]` in `CHANGELOG.md` into `## [x.y.z] YYYY-MM-DD`; commit "Added vx.y.z changelog entry".
4. Check `scripts/release-notes.sh --latest` prints `x.y.z`; create the tag `x.y.z` (no `v` prefix).
5. Bump `develop` to the next fix level and merge `main` back into `develop`.
6. Stop and report. After the owner's go: push `main`, `develop` and the tag.

The tag push runs `.github/workflows/release.yml`: tag/changelog/jucer check, tests, macOS dmg, Windows installer, Linux deb and rpm for x64 and arm64, all attached to a **draft** release. The owner replaces the macOS images with signed and notarized ones and publishes by hand.

A fixed workflow can be re-run for an existing tag: `gh workflow run release.yml --ref develop -f tag=x.y.z`. Read failing job logs with `gh run view --log-failed`. Never move a published tag.

## Changelog style
Keep a Changelog sections. Write what **users** get, not what changed in code. Compact: a new feature is one "Added" entry, not a list of its parts or later tweaks to it; leave out trivia.

iOS ships through TestFlight (`Resources/Deployment/iOS`), uploaded by the owner. TestFlight builds expire after 90 days, so `develop` should stay releasable.
