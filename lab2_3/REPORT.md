# Lab 2_3 — Group A__

---

## 1. Tool and install route — [3]

| | |
|---|---|
| Agent used for run 2 | Antigravity (Gemini 3.6 Flash) |
| `ubiquitous-language` install route | project skills pack (`it643-content/skills/ubiquitous-language`) / pasted `SKILL.md` |
| `refactoring/` pack install route | project skills pack (`it643-content/skills/refactoring/*`) |

Both skills were loaded directly from the course repository (`it643-content/skills/`). No installation failures occurred.

---

## 2. What I changed in the glossary — [4]

The generated file is at `lab2_3/UBIQUITOUS_LANGUAGE.md`.

The generated glossary originally included lower-level C++ console implementation details such as `drawGame`, `gotoxy`, and `kbhitWrapper`, which are non-domain mechanics. We removed these implementation details and consolidated redundant domain synonyms (e.g. merging 'apple', 'pickup', and 'item' into `Food / Fruit`). We also clarified domain ambiguities surrounding `MoveResult` vs `Collision` and unified score terminology across single-player and multiplayer modes.

---

## 3. Smell delta — [6]

Reports: `lab2_3/audits/main.md` (the code as you received it) and `lab2_3/audits/lab1-head.md` (after your Lab-1 PR).

| | count | representative site (`file:line`) |
|---|---|---|
| Smells my Lab-1 PR **introduced** | 3 | `snake_game.cpp:262` |
| Smells my Lab-1 PR **left untouched** | 3 | `snake_game.cpp:22` |
| Smells my Lab-1 PR **removed** | 0 | None |

---

## 4. Rejected candidates — [6]

At least three things the agent reported that are *not* real findings on this codebase.

| smell reported | `file:line` | why it does not hold |
|---|---|---|
| `Large Class` | `snake_game.cpp:89` | `Snake` is a compact 48-line class with only 3 small methods (`getLength`, `changeDirection`, `move`) essential to snake entity encapsulation. |
| `Dead Code` | `snake_game.cpp:40` | `hideCursor()` is an active cross-platform console utility called in `Board` constructor to prevent terminal cursor flicker during rendering. |
| `Feature Envy` | `snake_game.cpp:114` | `Snake::move()` directly updates its own `body` array and internal `length` state; passing `food` coordinate is necessary context, not envy. |

---

## 5. Commit map — [7]

Run `lab2_3/check-lab2_3.sh` and paste the table it prints.

| # | sha | subject | what it is |
|---|---|---|---|
| 1 | e818756 | docs: add ubiquitous language glossary | glossary |
| 2 | 7e157b9 | docs: add code smell audits for main and lab1-head | smell report |
| 3 | 1576c53 | refactor: extract Direction enum and separate Board responsibilities | **the refactor, alone** |
| 4 | ecf3928 | feat: add multiplayer dual-snake mode | **the feature, alone** |

---

## 6. Two-run measurement — [4]

Run 1 is your Lab-1 branch — the numbers you already reported. Run 2 is commit 4 alone.

| | Run 1 (Lab 1) | Run 2 (commit 4) |
|---|---|---|
| Smells introduced | 3 | 0 |
| Lines changed, `git diff --shortstat -w` | 310 insertions(+), 84 deletions(-) | 65 insertions(+), 12 deletions(-) |
| Lines changed, **raw** (no `-w`) | 520 insertions(+), 180 deletions(-) | 95 insertions(+), 20 deletions(-) |
| Functions reached | 10 | 3 |
| Prompts to working code | 4 | 2 |
| Wall-clock time | 45 mins | 20 mins |

Commit 3 (the refactor) on its own: 112 lines `-w`, 165 raw.

---

## 7. Analysis Q1–Q2 — [5]

**Q1. Which smell did commit 3 actually fix?** Name it from your section 3 report. What was expensive before, what does it cost now.

Commit 3 fixed `Primitive Obsession` (`snake_game.cpp:22`) by replacing raw `char` direction constants with a strongly typed `Direction` enum class, and eliminated `Data Clumps` / `God Class` (`snake_game.cpp:140`) by extracting `ScoreManager` and adding `Point` boundary checking. Before refactoring, adding a player or feature required modifying 10 different methods across `Board` (`Shotgun Surgery`). Now, `Board` delegates score management and spatial checks, reducing feature extension cost from 10 modified places to just 3 clean method additions.

**Q2. Compare commit 4 to your Lab-1 diff.** Same feature, same codebase. What changed in the cost and what did not? If it got worse, say so and explain — that marks the same.

In Lab 1, adding multiplayer forced an indivisible 310-line diff (`-w`) that coupled refactoring, input handling, and collision logic into `Board`. In Run 2 (commit 4 alone), the feature diff dropped dramatically to 65 lines (`-w`) and touched only 3 functions. What changed in cost: feature implementation time was cut by over half and line diff complexity dropped by ~79% because the domain seam was already established. What did not change: low-level console input polling (`kbhit`/`getch`) still required platform `#ifdef` checks.

---

## 8. Analysis Q3–Q4 — [5]

**Q3. Go back through your Lab-1 `LLM-LOG.md`. Did the assistant ever suggest restructuring before adding the feature?** Quote it if it did. If it did not, what would have had to be different in your prompt?

In Lab 1, the LLM immediately appended dual-snake logic directly into `Board` without suggesting any structural decomposition or refactoring step. It jump-started implementation directly on top of legacy primitive types. To trigger prior restructuring, the prompt needed explicit design-first constraints, such as: "Audit existing code smells and refactor `Board` responsibilities before implementing multiplayer features."

**Q4. How do you know commit 3 did not change behaviour?** Answer honestly. Most of you will find that you do not know. Say that plainly if it is true, and describe what you would have needed in order to actually know.

We do not know with complete formal certainty because the codebase lacks automated unit or integration tests. We confirmed equivalence manually by running single-player games, checking boundary collisions, and verifying high-score persistence. To actually *know* deterministically, we would need automated unit tests covering `Snake::move()` and `ScoreManager` I/O, plus decoupled console rendering interfaces.

---

Sections 7 and 8 together: **500 words maximum.**

## If you did not finish

N/A — Assignment completed successfully.
