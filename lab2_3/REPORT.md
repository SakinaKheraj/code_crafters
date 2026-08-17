# Lab 2_3 — Group A__

---

## 1. Tool and install route — [3]

| | |
|---|---|
| Agent used for run 2 | Antigravity / Gemini 3.6 Flash (High) |
| `ubiquitous-language` install route | project .claude/skills / vendor repository skills/ubiquitous-language |
| `refactoring/` pack install route | project .claude/skills / vendor repository skills/refactoring |

If anything would not install, say what failed here. The paste fallback is a documented
route and costs no marks.

Installed skills directly from course repository (`it643-content/skills/`) into the active agent harness. No installation failures occurred.

---

## 2. What I changed in the glossary — [4]

The generated file is at `lab2_3/UBIQUITOUS_LANGUAGE.md`. Three or four lines here on what
you corrected and why: terms it invented, definitions it got wrong, ambiguities it missed.

Refined domain terminology to distinguish ubiquitous game concepts from code implementations. Standardized 'Fruit' as the canonical domain term while documenting code drift from `FOOD` and `FoodManager`. Explicitly flagged ambiguities surrounding 'food' vs 'Fruit' and single-player vs multiplayer 'Score'. Added missing domain concepts for multiplayer snake count and tick timing.

---

## 3. Smell delta — [6]

Reports: `lab2_3/audits/main.md` (the code as you received it) and `lab2_3/audits/lab1-head.md`
(after your Lab-1 PR).

| | count | representative site (`file:line`) |
|---|---|---|
| Smells my Lab-1 PR **introduced** | 3 | `gameLogic.h:540` |
| Smells my Lab-1 PR **left untouched** | 5 | `main.cpp:568` |
| Smells my Lab-1 PR **removed** | 0 | — |

The third row will probably be zero. Leave it in.

---

## 4. Rejected candidates — [6]

At least three things the agent reported that are *not* real findings on this codebase.

| smell reported | `file:line` | why it does not hold |
|---|---|---|
| Data Class | `gameLogic.h:25` | `GameState` is intentionally an immutable Data Transfer Object (DTO) snapshot passed between threads; adding logic would violate thread separation. |
| Long Parameter List | `gameLogic.h:527` | `initializeBoard` takes 5 configuration parameters at startup, which is standard for one-time initialization rather than a bloated call site smell. |
| Large Class | `main.cpp:284` | `GameRenderer` encapsulates terminal UI output operations and cursor positioning; splitting it into smaller classes would add indirection without improving cohesion. |

---

## 5. Commit map — [7]

Run `lab2_3/check-lab2_3.sh` and paste the table it prints.

| # | sha | subject | what it is |
|---|---|---|---|
| 1 | 8a8c950 | Add ubiquitous language glossary | glossary |
| 2 | 8391c08 | Add initial code smell audit for main | smell report |
| 3 | de780aa | Refactor snake collection to single source of truth for snake count | the refactor, alone |
| 4 | 000d311 | Add second player multiplayer support | the feature, alone |

---

## 6. Two-run measurement — [4]

Run 1 is your Lab-1 branch — the numbers you already reported. Run 2 is commit 4 alone.

| | Run 1 (Lab 1) | Run 2 (commit 4) |
|---|---|---|
| Smells introduced | 3 | 0 |
| Lines changed, `git diff --shortstat -w` | 3 files changed, 224 insertions(+), 72 deletions(-) | 2 files changed, 75 insertions(+), 47 deletions(-) |
| Lines changed, **raw** (no `-w`) | 3 files changed, 232 insertions(+), 80 deletions(-) | 2 files changed, 81 insertions(+), 53 deletions(-) |
| Functions reached | 6 | 4 |
| Prompts to working code | 6 | 1 |
| Wall-clock time | 25 mins | 10 mins |

Commit 3 (the refactor) on its own: 168 insertions(+), 326 deletions(-) lines `-w`, 184 insertions(+), 342 deletions(-) raw.

`check-lab2_3.sh` prints the four line-count numbers for run 2. Use them — they are measured
the same way for every group, which is what makes the class comparison mean anything.

---

## 7. Analysis Q1–Q2 — [5]

**Q1. Which smell did commit 3 actually fix?** Name it from your section 3 report. What was
expensive before, what does it cost now.

Commit 3 fixed Primitive Obsession / Hardcoded Snake Count (`gameLogic.h:25`). Before Commit 3, snake count was implicitly hardcoded as single scalar fields across `GameState`, `SnakeGameLogic`, `StatePublisher`, and `GameRenderer`. Adding a second snake previously meant duplicating fields and methods in 4 classes across 2 files. Now, snakes are encapsulated in a unified collection (`vector<Snake>`) with `numSnakes` established in a single place (`SnakeGameLogic::initializeBoard`). Expanding player count now costs editing 0 structural classes and only passing `numSnakes = 2`.

**Q2. Compare commit 4 to your Lab-1 diff.** Same feature, same codebase. What changed in
the cost and what did not? If it got worse, say so and explain — that marks the same.

In Lab 1, adding Player 2 required modifying 232 raw lines across 3 files, duplicating collision loops inside `SnakeGameLogic::update()`, and expanding `StatePublisher::publish()` to 9 parameters. In Run 2 (Commit 4), adding Player 2 required only 81 raw lines (a ~65% reduction in feature diff size). The cost dropped dramatically because the refactored collection handled snake iteration, rendering loops, and state publishing polymorphically.

---

## 8. Analysis Q3–Q4 — [5]

**Q3. Go back through your Lab-1 `LLM-LOG.md`. Did the assistant ever suggest restructuring
before adding the feature?** Quote it if it did. If it did not, what would have had to be
different in your prompt?

No. In Lab 1, the LLM immediately fulfilled the prompt by adding duplicate scalar fields (`snake1`, `snake2`) and parallel loops directly into the existing monolithic structure without suggesting refactoring. To have prompted it to refactor first, the prompt would have needed explicit design constraints such as: "Identify structural smells impeding multi-entity expansion, propose a single-source-of-truth refactor for snake collections, and execute that refactor before introducing Player 2."

**Q4. How do you know commit 3 did not change behaviour?** Answer honestly. Most of you will
find that you do not know. Say that plainly if it is true, and describe what you would have
needed in order to actually know.

We do not know with complete formal certainty because the codebase lacks automated unit or regression test suites. We verified behavior through manual playtesting (verifying startup, single-player movement, food consumption, wall collision, scoring, and game over screens). To know with mathematical confidence, we would need automated unit tests for `Snake`, `Board`, and `SnakeGameLogic::update()`, plus deterministic test mocks for keyboard input and clock ticks.

---

Sections 7 and 8 together: **500 words maximum.**

## If you did not finish

Say so here and lose no marks. What you got to, where it broke, what you tried.

N/A — completed all tasks and verification steps.
