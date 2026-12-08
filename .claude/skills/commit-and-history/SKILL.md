---
name: commit-and-history
description: Writing commit messages, committing, amending, rebasing, or streamlining branch history. Use for any request about commits or git history.
---

# Commits and history

## Messages
- English, short imperative or past-tense subject like the existing log; body explains the why. No AI trailer.
- "Suggest a commit message" means give the text, do not commit.

## Committing
- Check `git status` first: the owner may have staged or changed things. Commit only what belongs to the change.
- Never commit screenshots, logs, build output or analysis scratch files.
- Version bumps and changelog entries are their own commits unless the owner asks otherwise.

## Amending and rebasing
- A fix for an unmerged commit goes **into that commit** (fixup), not on top, when the owner asks to keep the history clean. A fix for a real product bug found by a test is a **separate** commit on top of the test commit.
- Before any rewrite: list the affected commits and branches, check what is on `origin` (`git branch -r --contains <sha>`), create a local backup ref, and get the scope confirmed.
- Never use `filter-branch`/`filter-repo` over `--all` or tags. This once rewrote released history and had to be restored by hand.
- After the rewrite: build and test every rewritten commit, compare the final tree with the backup (`git diff <backup> HEAD`), report, and leave the (force) push to the owner.

## Streamlining a branch
- Few commits, grouped by what changes for the code base, not by the order of work. Propose the grouping before doing it.

## Submodule pointers
- A change in a submodule is committed there first; then the pointer commit here. Tell the owner the push order (submodule first). If submodule commits are renamed or cherry-picked, rewrite the pointers in each commit that referenced them.
