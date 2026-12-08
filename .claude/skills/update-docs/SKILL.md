---
name: update-docs
description: Updating README.md, CHANGELOG.md, doxygen comments or diagrams.
---

# Documentation

- Touch only the documents asked for. README and CHANGELOG are separate requests.
- Verify statements against the code on the checked-out branch (normally `develop`), not `main`.
- README serves users first (use cases, first steps, operation), then developers (architecture). Avoid repeating the same content in two sections; keep the table of contents and anchors correct.
- After the owner reworked a section, align the rest with it instead of rewriting it.
- Command-line parameters are documented in the README whenever one is added or changed.
- Screenshots are created by the owner: insert placeholders and describe exactly what each should show.
- README is also rendered by GitHub Pages / doxygen (`Doxyfile`, `.github/workflows/docs.yml`): image paths must work in both; wrap Mermaid blocks in an HTML block as the existing ones are, and check the Mermaid syntax.
- CHANGELOG: user-facing wording, see skill `release`.
