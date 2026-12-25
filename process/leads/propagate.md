# tools/propagate.py (part F7a d): not written yet, what is settled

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
