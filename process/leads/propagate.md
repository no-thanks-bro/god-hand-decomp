# tools/propagate.py: near-copies without an agent

- How it works and what it never does: the head of the file. Tests: `tools/test_propagate.py`. Log: `python tools/propagate.py --status`; the full list of
  what is held, with reasons: `.lanes/propagate/tools/dk.sh cat build/propagate.json`.
- It runs from the main folder, with the Python of the PC (standard library only); the part `--inside` runs in the container of `.lanes/propagate`.
- Held are above all functions without a name and classes without a header. Each new header or name in `config/symbols/` frees some; nothing has to be told to the tool.
- A file whose last INCLUDE_ASM line it replaces gets `INCLUDE_DATA`: taking that out (data, inline functions) stays work for an agent.
- It makes the source file of a unit that has none yet. An agent who starts on such a unit syncs the lane first and goes on in that file.
- A copy with the text of an unrelated class is only taken if no constant, type or new member of that class is in it. Comments are dropped then, except `FAKE` and `GUESS`.
- Open: a pattern that is an inline function in a header; static functions without a name.
- Open: `sisters.py` compiles a copy first inside the file of its pattern; a function that only the headers of the copy's own file declare is missing there ("implicit declaration"). Next step: compile the texts in the copy's file.
- `tools/sisters.py` has the part that writes and compares: `locate(x)`, `nearly(f, src, name, text, todo)` -> {ref: (score, match, result, text, error[, {header: new text}])}.
  An error that begins with `held` = its class or a name is not known: nothing is invented there. `--write` changes only files in `src/` that have the INCLUDE_ASM line.
- Not solved by `--write`: the `#include`s of the file that gets the copy; a unit that has no file yet (`newunit.py`); the last INCLUDE_ASM line of a file (then `INCLUDE_DATA`);
  the first ordinary virtual function of a class (the compiler then writes `__tf...`, its line has to go); two copies that add a member to the same header (one after the other).
- The index of `similar.py` has only the first copy of equal functions. 1,242 more places in other files (122,676 bytes) are exact copies: take them from the column `dup_of` of `config/functions.csv`.
- Own working copy: `tools/lane.sh new propagate`. A file or header that another lane has changed against main is left out until it has landed (`git -C .lanes/N diff --name-only`, `status`).
  First `tools/verify.sh` there, so that `similar.done()` knows what is finished; what was already tried stays in `build/propagate.json` (text of the pattern, reason of a held one).
- One wrong copy must not stop the others: check all, on failure halve the files. Then one commit by its own `tools/land.sh`. `ALLOW_UNDO` and `ALLOW_PROTECTED` are never set there.
- Proposal for `land.sh` (its owner decides): as the last step before the line `RESULT:`, only when the lane is not `propagate`, start the run in the background without its output;
  a lock with the process number as `land.lock`; a run that finds the lock taken ends, the running one looks at the end whether main has moved.
- Decided for `land.sh`: after each landing, not from the lane `propagate`, it starts `bash tools/propagate.sh COMMIT` in the main folder, in the background, without output and without waiting; nothing happens
  while that file does not exist. It is a shell script because the host has no python: it takes the lock, makes the lane, calls `tools/dk.sh python3 tools/propagate.py` there and then `tools/land.sh`.
- **Not switched on yet.** `land.sh` starts `tools/propagate.sh` after each landing as soon as that file exists. It lies ready as `process/leads/propagate.sh`, not run so far: moving it to `tools/` switches the tool on.
  Before that: watch one more run whose commit has a function with parameters. The first runs took a parameter name from the pattern (`eBgmState size`), which no check sees; since then the name comes from the header, shown by a test only.
- `esp15::~esp15` (main:0x2efc80) matches alone, but `deadstrip.py` refuses `espStrip` with it (function 16 of the file). It was tried again in several rounds, because every new name anywhere changes the key of all: costs some builds each time.
