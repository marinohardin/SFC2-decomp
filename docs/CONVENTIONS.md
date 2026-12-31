# SFC2-decomp — Conventions

The standard every change is held to. `DESIGN.md` says what the system does; this says what the code looks like. The automated review reads this and `AGENTS.md`.

---

## 1. Toolchain

| Tool | Convention |
| --- | --- |
| Languages | `op/`: C++ that compiles with VC6 SP4 (§4.1); tooling: Python 3.9 or later, standard library only |
| Compiler | VC6 SP4 from `toolchain/`, run under wibo: in the `sfcop-msvc6` container, or natively on macOS (`toolchain/bin/cl-native`, the same compiler files, which score every claimed function as the container does; the harness's scoring uses it when installed; a consumer's build and the scheduled Docker audit use the container; the per-pull-request CI check uses the native compiler on the Mac runner and the container on the Linux runner). Versions in `toolchain/VERSIONS.md` |
| Tests | `python3 -m pytest tests harness/tests` for tooling; the harness's byte check and the gates through `sh scripts/check.sh` |
| Format | `op/` keeps the original's style and is never reformatted |
| CI | GitHub Actions: the hosted `tests` job, and `check` on whichever self-hosted runner with the retail install is free (the Mac runner or the Linux runner), plus a weekly Docker audit of the same `scripts/check.sh` with the image on the Linux runner; the same `scripts/check.sh` as locally |

Versions are pinned in a file in the repository, never "latest".

## 2. Repository layout

```
op/                 the decompiled original, one file per original translation unit at its original path
  Source/...          SFC2_5\Source: the game proper
  Meta/...            the Dynaverse client
  Common/...          Taldren's utility layer (SharedR)
  Switch/...          nSwitch
  dmp3d/, Tiger/      the inherited engine and platform libraries, shared with Empires at War (DESIGN §7.5)
  unsorted/           units whose original file is not known yet (harness/SRC_LAYOUT.md)
  port/               types.h and the few headers a consumer's compile mode needs; nothing else
eaw/                  Empires at War, once it starts (DESIGN §7.5)
harness/, toolchain/, analysis/, ghidra/   the decompilation's judges and evidence (hotspots where marked)
tools/                the manifest and unit-map generators, progress charts, the batch check
scripts/              check.sh, progress.py, the small scripts the documents name
tests/                Python tests for the tooling
docs/                 DESIGN.md, CONVENTIONS.md, INTERFACE.md
```

`op/` includes only `op/`, by paths from the `op/` root (§4.1). Generated files (objects, Ghidra projects, build directories) live under `work/` outside the clone, never in git.

## 3. Naming

Files

| Kind | Convention | Example |
| --- | --- | --- |
| Decompiled unit | The original path and file name, drive and project root dropped | `op/Common/DynamicAllocator.cpp` |
| Unknown-origin unit | `op/unsorted/<Class>.cpp`, or `fn_<page>.cpp` for free functions by 4 KB page (`fn_<first address>.cpp` for a page's later run, split by a class or an object start). Such a page unit that is mostly one class is `<Class>_<first address>.cpp` once `analysis/results/unit_names.tsv` names it (`op/README.md`); the name says what is in it, not what the original called it | `op/unsorted/tShipYard.cpp`, `op/unsorted/tFighterSpec_00401B2D.cpp` |
| Tests | `tests/test_<topic>.py` | `tests/test_manifest.py` |
| Documents and data | `UPPER.md` for the documents the workflow names, lowercase for data | `docs/INTERFACE.md`, `analysis/results/matched_set.json` |

Identifiers

| Kind | Convention | Example |
| --- | --- | --- |
| Original classes, functions, members | The original identifier, exactly, once evidence gives it (a symbol, RTTI, an assertion string, an SDK match) | `tDynamicAllocator::Instance` |
| Ours, proven by the code | `dc_` ("decompiled") and a name that says what the code certainly does (§3.1) | `dc_GetActualPlayer`, `dc_g_actualPlayer` |
| Not known yet | The address | `fn_006fc690`, `g_00917cdc` |
| Locals and parameters | Any readable, honest name, no prefix (§3.1) | `weapon`, `index` |
| Names that exist only in a leaked or unlicensed source | Never used, not behind `dc_` either; a name of ours from what the code shows, or the address | |
| Macros in `op/port/` | `SFCOP_` prefix | `SFCOP_GUEST` |

### 3.1 Names of our own

Most original names are gone, and `fn_0049f46c` tells a reader nothing. A name of ours may take its place, on these terms:

- **A function's name starts with a verb** (`dc_GetActualPlayer`). `dc_t` and a capital starts the name of a class (`dc_tShipList`), and the checks read it as one.
- **`dc_` is not for guesses.** The name says only what the body and its callers show. If the honest description needs "probably" or "seems to", or there is a second reading, the address name stays. It marks the function as one to come back to; a guess would be taken for an answer.
- **The original name wins.** It never gets the prefix, and when evidence for one turns up it replaces the `dc_` name. A name we made up never goes without the prefix, locals and parameters excepted.
- **The address is never lost.** A function keeps its `// FUNCTION:` line; only a function defined in the tree gets a `dc_` name. Any variable renamed from an address keeps that address in a comment, and a global always does, on every declaration: `extern tActualPlayer *dc_g_actualPlayer;	// 0x00917cdc`. A member carries its offset (`// +0x510`), a virtual function its slot (`// slot 12`).
- **One name, one address, everywhere at once.** A `dc_` name is used for one address only (within its class): two overloads, or two `static` functions in different files, get two different names, so that a search finds one function. The change that introduces a name renames every use of the old name. A grind lane or a contributor may name what it writes for the first time; a name that other files already use is reported, and the integrator renames it.
- **Every `dc_` name is challenged before it lands.** A reviewer who sees the code and the name, not the reasoning, tries to prove it wrong. On a doubt the code supports, the address name comes back. The reason for a name that is not plain from the body stands in a comment at the end of the definition's line, never on a line of its own (line numbers are compiled in).
- **`dc_` is not evidence.** The progress figures do not count it as named, and the symbol table keeps `fn_<address>` in its name column. A class with a `dc_` name is a stand-in to the harness, refused in a lane like any other.
- **Locals and parameters** (not a `static` inside a function: that has an address and follows the rule for globals) left no trace in the executable, so no original can be confused with them: give them the best readable name. It must not mislead: where the purpose is unclear, use a neutral word (`value`, `count`, `index`). A name that an assertion text or the SDK's source gives is used as it is.

`tools/lint_claims.py` (`own-name`), `tools/symbols.py check` and the rename guard check what a script can: that functions, globals and statics keep their address, members their offset and virtual functions their slot. Whether the offset, the slot and the name are true is for the reviewer.

Branches follow §7.1. Commit scopes are the top-level directory or the component: `feat(op/Common): ...`, `fix(harness): ...`, `docs(design): ...`.

## 4. Code style

### 4.1 Decompiled code (`op/`)

- The goal is the original's source, so the style is the original's: its spacing, its idioms, its member order. The matched SDK sources (`Common/`, the scripting library) show that style; follow it.
- Every function carries its `// FUNCTION: STARFLEETOP 0x...` or `// STUB:` line (DESIGN §6.3). Functions appear in address order inside a unit.
- A function VC6 generates from a global object's definition, with no source line of its own, is claimed by annotations stacked directly above that definition (`tINIMgr g_tINIMgr;`), never by a stand-in function: counted upwards from the definition, the dynamic initializer (whose annotation is the one directly above the line), the atexit registration, the atexit destructor (`tools/manifest.py`).
- Any other function VC6 generates with no source line (a default constructor closure, `??_F`) is claimed by its decorated symbol after the address, on an annotation of its own (`// FUNCTION: STARFLEETOP 0x004cf9b3 ??_F?$set@...@QAEXXZ`), never by a stand-in function. So is a deleting destructor (`??_G`, `??_E`) in which its class's destructor is expanded or which calls one the compiler wrote as well; one that calls a destructor with a definition keeps the stacked form (`harness/SRC_LAYOUT.md`).
- Includes are paths from the `op/` root: `#include "Common/DynamicAllocator.h"`, with `op/` and `op/port/` the only include directories (owner's decision, 2026-11-04). The original wrote bare file names with a long list of include directories; its include lines are rewritten to this form when a unit is imported, and that rewrite is the one standing exception to "the original's source", since include lines change no code bytes.
- Only what VC6 SP4 compiles: no C++11 or later, no `long long`, no anonymous namespaces where the original had none. A construct a consumer's compiler rejects is fixed with a `PORT:` line, never by forking the file.
- A `PORT:` line is one line, tagged on the line itself: `// PORT: <reason>`. The reasons allowed: 64-bit or pointer-size hygiene, undefined behavior the original relied on, a platform difference a consumer cannot absorb outside `op/`.
- A fix to game code never goes in `op/` (no `#if SFCOP_FIX(name)`, no changed line); it belongs to a consumer such as the port.
- Pointer-typed members and `long` keep the original's VC6 types. A consumer links the VC6 object of a unit (DESIGN §7.2, §12.4), so `op/` is never compiled in a guest mode.
- A `MATCH-ONLY:` comment marks code in `op/` whose form exists only to make VC6 emit the original bytes: an `inline` the original's compiler chose by itself, a compiler-generated member written out, a load order, or a helper with no original address that is never called and exists only so the compiler emits an original function out of line. The comment names the function it serves and why the plain form does not match. A helper of that last kind, a function or a class, is named `fn_emit_` and the address of the function it serves (`fn_emit_0075065b`; the first one, if it serves several), never `dc_`, which marks code of the game's; helpers already named otherwise may stay. It carries no `// FUNCTION:` line, is not counted or claimed, and stays in the unit of the function it serves; when a later match makes it unnecessary it is deleted. `MATCH-ONLY:` never changes behavior; a change in behavior is a `PORT:` line or a fix.
- x86 assembly (`__asm`, `_emit`, `naked`) is written only where the original is assembly or no C++ gives its bytes. Every function or inline helper that holds any has the marker `// X86-ASSEMBLY: a port to any other processor must replace this function.` (or `helper.`) above its `// FUNCTION:` line, followed by the lines `Does:`, `In:`, `Out:`, `Changes:`, `Uses:` and `Replace with:`, and a row in `op/X86_ASSEMBLY.tsv`. They are written for a porter who reads no assembly: say what happens, not which instruction does it. Its replacement is described, never written here. `tests/test_x86_assembly.py` checks marker, row and code against each other.
- No comment restates the code, except the steps of an assembly routine. A comment records evidence (`// matches SharedR.lib DynamicAllocator.obj`), a judgement (`// the original reads one past the end here; kept`) or a `PORT:` reason.

## 5. Dependencies

- Python standard library only (pytest for the tests); the Docker image is pinned in `toolchain/VERSIONS.md`. Adding a dependency is the integrator's decision.

## 6. Testing

- Tests sit in `tests/`, and the harness's own in `harness/tests/`.
- There is no line-coverage threshold. Progress is measured by `scripts/progress.py` as percent of original code bytes that are byte-exact, plus percent of functions named; no pull request may lower any function's score, compared by original address.
- Every new feature and every bug fix comes with tests. A bug fix comes with a test that fails without the fix.
- Test names say what is guaranteed, not what function is called.
- No network, no real external services, no real clock in unit tests. Pass time in or fake it.
- No real personal or confidential data in fixtures. Fixtures are plainly invented.
- Expected values are written out, not computed by calling the code under test.
- Decompiled code is tested by the harness (byte exact), not by unit tests.
- A test that needs the retail install is marked `pytest.mark.retail` and is skipped, not failed, where the install is absent.
- Fixtures are invented: addresses in the game's range, names like `TestCaptain`, addresses from the RFC 5737 ranges, keys in the game's format but made up.

## 7. Git and pull requests

### 7.1 Branches

| Branch | Purpose |
| --- | --- |
| `main` | What is released |
| `develop` | Integrated work. The default branch and the base for all new work |
| `feature/<slug>` | Longer-running work. Receives small pull requests; merged into `develop` when the whole thing is done |
| `feat/<slug>`, `fix/<slug>` | One pull request's worth of work |
| `wp/<id>-<slug>` | A work package |
| `grind/<batch>-<lane>` | A grind lane (`harness/loop.sh`) |

- **Never commit to `main` or `develop` directly.** Both accept changes only through pull requests. The hooks in `.githooks/`, switched on once per clone with `sh .githooks/install.sh`, refuse such a commit or push.
- **Never work in the main checkout.** Every change is done in its own git worktree, on its own branch cut from `develop`. Worktrees are created by Claude Code under `.claude/worktrees/` and the branch is then renamed.
- **Releases** are a pull request from `develop` into `main`, merged with a merge commit, never squashed.

### 7.2 Commits

- Small and atomic. One logical change per commit.
- Conventional Commits with the module as scope. Imperative subject, 72 characters or fewer. The body says why when the diff does not.
- The tests for a change are in the same commit as the change.
- Pull requests are squash-merged: what lands on `develop` is one commit per pull request, named after it.

### 7.3 Pull requests

- Atomic: one concern each. Small enough to review in one sitting, or split, or sent through a `feature/` branch in pieces.
- `sh scripts/check.sh` passes before pushing.
- Opened as a draft; marked ready when the checks pass, which starts the automated review. Never left in draft when handed to the owner. Nobody comments `@claude` to ask for a review. A grind landing (a `grind/` or `integrate/` branch) gets no automated review: `check` judges its functions.
- The checks are `tests`, `check` and `hotspots`. A pull request is merged only when they are green; from a fork, where `check` does not run, the description carries the last lines of a local `sh scripts/check.sh`. The automated review is advisory: read it, fix what is right, say why when it is not.
- Title: a Conventional Commits subject. Description: what changed, why, how it was tested.
- A pull request that changes behavior described in DESIGN.md or a rule in this document updates that document in the same pull request.
- Never commit generated output, secrets, the owner's local configuration or anything under `.agent/`.

## 8. Checklists

**Decompiling a function**
1. Find it in `ghidra/exports/functions.csv`; take the unit path from its evidence, or `op/unsorted/`.
2. Write it at its address position in the unit with its `// FUNCTION:` line and the original identifiers.
3. `harness/build-and-verify.sh 0x<address>` until exact, or until the harness's stop rule ends the run; the harness lists it outside the repository (harness/README.md, "Model tiers and the stop rule").
4. Who records the score depends on who did the work. A grind lane, and an outside contributor's `contrib/` branch (CONTRIBUTING.md), commit source only, with a `Harness-Score:` trailer, and skip this step: the maintainer runs `harness/landing.sh` once after merging them (harness/README.md, "Lanes commit source only"). Only the owner's own by-hand work outside a lane runs `harness/update-matched-set.sh 0x<address>` and `python3 scripts/progress.py --gate` here.
5. Commit: `feat(op/<dir>): decompile <Class>::<Method>`; by hand, the matched set change in the same commit.

**Closing a grind batch**
1. Once the batch's pull requests are merged, on a branch cut from `develop`: `python3 scripts/progress.py --markdown --matched-set analysis/results/matched_set.json`, then `python3 tools/progress_chart.py`. Nothing in the output is edited by hand, and a warning from the second script is fixed, not ignored.
2. Commit the progress files, the README badges and the treemap together: `chore(progress): regenerate after <batch>`, with the before and after figures in the body.
3. The progress files are regenerated here and nowhere else: no CI job writes them, and another pull request does so only when it changes how they are computed. Batch pull requests then never conflict over them.
