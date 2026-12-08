---
name: ci-and-packaging
description: GitHub Actions failures, build or deployment scripts, installers, dmg, deb and rpm packages.
---

# CI and packaging

- Workflows: `.github/workflows/` (`ci-*` per platform, tests, `docs.yml`, `release.yml`). Use `gh` for run logs if it is authenticated; otherwise ask for the log.
- Read the log up to the first real error. Reproduce with the same script locally where possible.
- CI has no signing identity: macOS CI scripts override with `CODE_SIGN_IDENTITY="-"` because Projucer's sign script phase runs regardless of `CODE_SIGNING_ALLOWED=NO`.
- Windows `.bat`: quote paths and variables (parentheses in `Program Files (x86)` break unquoted blocks); do not hardcode the `devenv` path.
- Inno Setup uses the four-part exe version; the workflow renames to `x.y.z`.
- Linux packages are built natively per distribution family and architecture (deb on Ubuntu, rpm in a Fedora container) with runtime dependencies declared in `create_linux_package.sh`, plus menu entry and icon. Keep `get_dependencies_*.sh` and the workflow package lists in step. Verify on a real Ubuntu/Fedora system when the owner provides access.
- A change that affects several apps or platforms is applied to all of them.
