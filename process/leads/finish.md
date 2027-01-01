# The end: how `process/`, `CLAUDE.md`, `STATE.md` and `.claude/` go, step by step

Tried on 31 December 2026 in a fresh `git clone` without the four, after `README.md` and `docs/building.md`, with containers of its own (`DK_PREFIX`):
- `tools/extract.py`, `tools/verify.sh --clean`: `VERIFY PASS - files: 82 of 82 identical`, 3 minutes, `git status` clean afterwards. `check_rules.py`, `progress.py`, `try.py`, `card.py` work; `selftest.py`: 876 checks, 0 failed.
- Not tried, because nothing was to be downloaded: `tools/get_compilers.sh` (the compiler was copied into its place; it said "already there") and `tools/dk.sh --build` (the image that is here was used).
- **The local git hooks stop the last commit**: they refuse every commit and every push when `tools/check_personal.sh` is missing. Step 2 takes care of it.

**Tried again on 1 January 2027** in a new clone of main (227cfe76), steps 2, 3, 4, 7, 8 and 9, the push to a bare copy beside it: the patch still fitted without a conflict; it was renewed with two more words about landing (`similar.py`, `check_rules.py`).
`verify.sh --clean`: `VERIFY PASS - files: 82 of 82 identical`; `selftest.py`: 799 checks, 0 failed; `git status` clean after both; `progress_svg.py` of step 9 works; a commit and a push go through the moved check, a commit with an e-mail address in a file or in the message and a push of one are refused.
Also right: the commands of `docs/building.md` (a second `verify.sh`, `ninja`, `cp -r build/out scratch/`, `try.py`), a `git worktree` of the clone with its own container. In step 7 only the lines named there are left, and "agents" in `README.md`, which is meant.
The images and volumes of such a trial: give the image a second name (`docker tag`) in place of a build, at the end `dk.sh --reset --wipe`, `docker volume rm <prefix>-cache`, `docker rmi` of the second name.

**Tried a third time on 1 January 2027**, with the changed copy of the compiler in the build and no function open: a new clone with only the original compiler in `tools/compilers/`, only step 3 done (not step 4). `verify.sh --clean` made the copy by itself: `VERIFY PASS - files: 82 of 82 identical`,
6,329 of 6,329 functions; `selftest.py`: 834 checks, 0 failed.

**Done:** the trial above, the repair of `docs/building.md`, the patch and its test in the copy, the moved check of step 2 (commits and a push, the good and the refused one). The copy, its container and volumes are removed.
**Not done:** none of the steps below has been carried out in the project itself. Open besides: the two downloads (step 8); a trial on Linux (this one was on Windows with Git Bash); the names that are only an address (last section).

## Steps, in the main folder

1. No lane has open work (`tools/lane.sh status`), every lane is dropped (`tools/lane.sh drop N`), `main` is pushed.
2. The check of personal details moves out of the repository, so that it goes on working after `tools/check_personal.sh` is gone. It finds the root as the folder above its own, so `.git/` is right:

       cp tools/check_personal.sh .git/check_personal.sh
       sed -i 's#tools/check_personal.sh#.git/check_personal.sh#g' .git/hooks/pre-commit .git/hooks/commit-msg .git/hooks/pre-push
       printf '/local/\n/CLAUDE.local.md\n/.lanes/\n/.claude/\n' >> .git/info/exclude

   The last line comes before step 3: the patch takes these names out of `.gitignore`, and the private notes would show up as new files.
3. The patch for the tools, first as a trial. It was made on the state of 1 January 2027 with `tools/compiler_copy.py` in the build, and with `check_rules.py` asking for its name in `README.md`; where a tool has changed since, `-3` leaves conflict marks:

       git rm -q tools/{land,lane,push,check_personal}.sh tools/{propagate,quick,joinlines,retry_parked,late_loads,test_propagate,test_quick,test_retry_parked}.py
       git -c core.autocrlf=false apply --check process/leads/finish.patch
       git -c core.autocrlf=false apply -3 process/leads/finish.patch
       git ls-files --eol | grep w/crlf

   The last line has to print nothing. Without `-c core.autocrlf=false` Git for Windows now and then (1 of 12 tries) writes the patched files with CRLF, because `.gitattributes` is itself in the patch;
   then `verify.sh` ends with `syntax error near unexpected token`.

4. `git rm -r process CLAUDE.md STATE.md .claude`. A copy of `process/` stays outside of the repository if somebody wants it.
5. `README.md`: the sentence "Until a function is written in C++ ..." when the last one is; "How it is made" as the user wants it. The user sees it before it is published.
6. When no `INCLUDE_ASM`, `INCLUDE_INLINE`, `INCLUDE_DATA` is left: `include/include_asm.h` and its `#include` lines, the marks in `docs/layout.md`, the words about it in `docs/tools.md` and `docs/building.md` ("The rest is taken from your copy").
   `deadstrip.py`, `split.py`, `selftest.py` and `check_headers.py` know the marks too; they may keep them, a build without marks does not need them.
7. `grep -rniE "\blanes?\b|process/|parked|late_loads|land\.sh|agent" tools docs config docker configure.py README.md .gitignore .gitattributes`: what is left must be the words that `check_rules.py` looks for and its tests in `selftest.py`.
8. `bash tools/verify.sh --clean`, then `bash tools/dk.sh python3 tools/selftest.py`. Then the same in a fresh clone with the steps of `docs/building.md` alone, this time with `get_compilers.sh` and `dk.sh --build` (downloads: the user's yes).
9. Commit with plain `git commit` and push with plain `git push origin main`: `land.sh` and `push.sh` are gone, the hooks of step 2 check both.
   The progress display is not written by `land.sh` any more: `python3 tools/progress_svg.py "<progress line>" "<apart line>"` with the two lines of `verify.sh`.

## The tools

| tools | for a stranger | at the end |
| --- | --- | --- |
| `dk.sh`, `look.py`, `tree.py`, `store.py`, `heavy.py`, `cap.py`, `get_compilers.sh`, `extract.py`, `verify.sh`, `configure.py`, `split.py`, `modsplit.py`, `cc.py`, `ps2as.py`, `deadstrip.py`, `modbuild.py`, `mkrel.py`, `link.py`, `check_files.py`, `check_rules.py`, `image.py`, `given.py`, `units.py`, `modunits.py`, `inventory.py`, `demangle.py` | the build and the check | stay |
| `progress.py`, `progress_svg.py` | the number, and the comparison of every function | stay |
| `try.py`, `objcmp.py`, `wall.py`, `card.py`, `funcasm.py`, `switches.py`, `refs.py`, `classes.py`, `classflow.py`, `typeinfo.py`, `abi.py`, `cppscan.py`, `similar.py`, `nearest.py` | compare and understand a function | stay |
| `selftest.py`, `test_*.py` of what stays | whoever changes a tool | stay |
| `sisters.py`, `variants.py`, `permute.py`, `cppforms.py`, `lreg.py`, `gcse.py`, `loops.py`, `members.py`, `rename_func.py`, `check_headers.py`, `bakeoff.py` | improve or rename a function, compare compilers | stay: described in `docs/tools.md`, `docs/compiler.md` uses `bakeoff.py`. They served the way here; taking them out later is possible, `selftest.py` tests most of them |
| `newunit.py`, `headers.py`, `headertext.py`, `inlines.py` | first versions of files; needed by nobody when the source is whole | stay as long as they work (`selftest.py`, `check_headers.py` use parts); else the first to go |
| `land.sh`, `lane.sh`, `push.sh`, `quick.py`, `joinlines.py`, `propagate.py` with their tests | nothing | go: they only bring the work of several lanes together |
| `retry_parked.py` with its test | nothing, it reads `process/parked/` | goes |
| `check_personal.sh` | nothing: it guards the names of this PC, and its hooks would only disturb a stranger | goes from the repository, lives on in `.git/` (step 2) |
| `compiler_copy.py`, its profile and that of the unchanged build 1.36 in `config/compiler.json` | makes the program that all C++ files are compiled with; `look.py` (that is `dk.sh`) calls it, so nobody has to | stay |
| `late_loads.py`, its profile in `config/compiler.json` | nothing is compiled with it, but `configure.py` makes the changed copy in every build, which looks as if it were used | goes; `docs/compiler.md` keeps what was measured and says that the copy is not part of the repository |

`git rm` in step 3 takes the "go" files away, `finish.patch` does what hangs on them: `late_loads.py` goes out of `cc.py`, `configure.py`, `config/compiler.json` and the tests, `compiler_copy.py` stays in all of them; `card.py`, `members.py`, `rename_func.py` and their tests lose the saved versions and `process/`; `selftest.py` its groups `land` and `parked`,
`join_lines` and the part of `compiler_copy` about `late_loads.py`; words about lanes and landing in `check_rules.py`, `dk.sh`, `heavy.py`, `look.py`, `tree.py`, `verify.sh`; `docs/tools.md`, `docs/compiler.md`, `.gitignore`, `.gitattributes`.
Tried in the copy: `VERIFY PASS - files: 82 of 82 identical`, `selftest.py`: 773 checks, 0 failed; a commit goes through the moved check of step 2, one with an e-mail address in a file is refused.
In the patch `dk.sh` calls the container of a worktree `tree-N` in place of `lane-N`: remove the old containers and volumes with `lane.sh drop` first (step 1).

## Names that are still only an address (`grep -rhoE "\bfunc_[0-9A-F]{8}" src include | sort | uniq -c`)
- The library: `func_003229D0` (loads a partition like its neighbours, with sectors of 2048 bytes), `func_00329298` (gives one number), `func_00329278`, `func_00329260` (set one), `func_0032DEF8` (sets a byte of the player), `func_0032DF70` (keeps a phrase and the one behind the last),
  `func_003261F0`, `func_00326208` (a call to the system before and after the piece of memory for the films). They stay: the texts of the library give only numbers of errors for them (`E2003050212`). `mwPlyCalcWorkSst`, `mwPlyAttachSst`, `mwPlyDetachSst`, `mwPlyFxCnvFrmStrip`, `mwPlyFxCnvFrmLine`, `mwPlyExecServer` have names of ours.
- `cEm00`: `func_00208260` (empty), `func_0020D138` (gives 0; asked before `ckEvadeAttack` when he is hit), `func_00273230` (sets `field_0x624` by kind and level, which nothing reads).
- Parameters: header and definition had different names in many places (`setMotionInfo`, `Gp_draw_...`, `SeCall`, ...), now the same. Still two names where both are right (`from` and `pStart`).
