# Standing brief for every agent

A matching decompilation of God Hand (PS2, USA; MIPS R5900, C++, SN GCC 2.95.3). You were
given a **lane** (`.lanes/N`) and a **part** of `process/queue.md`. No one checks your work
function by function: the scripts are the check, and you land it yourself.

**Read first, and nothing more:** this file; your part (`grep -n -A14 "Part C12:"
process/queue.md`); the headings of `process/guide.md` and the sections you need; the file
`process/leads/<unit>.md` if there is one. When something does not match: `process/idioms.md` (one page), and from it
only the file for the class of difference that `try.py` names.

## Your lane

- `.lanes/N` is your own copy of the repo with its own build. **Every file you edit and every
  tool you call is there**, whatever folder you are in: `.lanes/N/tools/dk.sh python3 tools/try.py ...`.
  Never write into the main folder or another lane.
- `asm/` and `build/` exist only inside the container: `tools/dk.sh cat build/...`. A heredoc or
  a pipe needs `tools/dk.sh -i`. Scratch files: `scratch/`.
- Tools print at most 6,000 characters; the rest is in `build/last/<tool>.txt`, and the cut says
  which lines. Read just those you need. Print one function or one class, never a whole file.
- What takes more than 100 seconds runs in the background from the start. Never a sleep loop: go on
  with the next function meanwhile, the result comes to you.
- Slow commands: run every check as often as needed, but split it into parts that do not depend on each other and run these at the same
  time in one call. A script that checks or measures something ends in about a minute, unless a reliable answer needs longer. Stay within
  the container's 3 GB (`tools/heavy.py`); never a weaker check. Look into what you did not create before you delete it.
- A shared header that is not there yet: a stand-in in `scratch/` (first in the include path of your own tries), never in `include/`; it never lands. What you prove about the class goes to its owner
  through `process/leads/<header>.md`.
- Git: commits only through `tools/land.sh`. Never `git stash` (all lanes share it), never "wip"
  commits, never `git reset --soft main` (use `$(git merge-base main HEAD)`).

## The work

1. **Draft the whole file, then compile.** `tools/card.py FUNC` is one call for everything about a
   function. A name that the game has is used exactly (`cppscan.py`, `refs.py`, `demangle.py` know them); the others: "Names" below.
   **Begin with the drafts of the script**, for any file of `src/` (5 to 80 s; rooms too, after `newunit.py`: `--unit modules/r505`, 5 s; half of a room can match untouched (r604: 9 of 16), the text shows the rest: write the file from it in one go):
   - `tools/dk.sh python3 process/tools/draft.py --unit cCamera` writes `scratch/draft/cCamera.cpp`: your file, with a draft for each `INCLUDE_ASM` line; what does not compile stands under `#if 0` with the first error.
     One line per function: MATCH, score or error. `-f NAME` only these, `--show` prints the drafts, `--raw` what m2c wrote. Copy function by function into `src/`, never the whole file.
   - On finished files with complete headers about three of ten small functions match untouched; on files that are still open almost none (pl00 1 of 63, cSnd 1 of 17, cCamera 0 of 26): there a draft
     saves the typing, not the thinking (a small object's file can be the exception: cOl40 20 of 30). No header is needed to begin. `FIELD(type, object, offset)` in a draft is a member that the class lacks: put it into the class,
     never `FIELD` or a cast of the script into `src/`. The members come from your headers: what the class lacks is `unk..` or "not a pointer"; complete the header first, then run it again.
   - By hand: names for `temp_`, `var_`, `v10` (a vector at `sp+0x10`), `goto`, `M2C_ERROR`, calls through a local table (`saved_reg`, `sp + ..`: `(this->*R1_func[m_Rno1])()`), early `return`s, enumerators.
   - States of `cEm00` and `pl00`: `em_draft.py`, `em_post.py`, `em_batch.py` know more of these two; use them first.
2. One comparison: `tools/try.py SRC --all`. Do it early: a rough version of the whole file
   before you study single functions.
   After a match: `tools/sisters.py FUNC` writes and compiles its near-copies, also in other files.
3. The misses, one class after the other: `referent`, `calls`, `flow`, `code`, then `order`, `regs`.
   The last two are usually the result of something above them.
4. Change something for a reason you can name; several ideas at once with `tools/variants.py`.
5. A miss of `regs` or `order` that is left: run `tools/lreg.py`, `tools/gcse.py` and
   `tools/permute.py` (5 minutes, in the background) **before** the third form by hand. What they
   find is a hint; the form you keep is one a person would write.
6. **Untouched functions first.** One that sticks after 6 tries waits until nothing in your part is untouched; most sessions that brought little code spent it on one or two such functions.
   Then **at most 8 tries in all** (`decomp-wall`: 15), or two causes excluded: put its `INCLUDE_ASM` line back, save
   the best version as `process/parked/<unit>/<func>.cpp`. Its head comment names the decision of the
   compiler that is stuck ("p gets $s2, needs $s0"), what is excluded and the next idea, not "tried everything".
7. **Names at once.** Five of six functions of main have only an address (`func_001F7D48`). When you understand what a function does, give it its name: class (known from the
   virtual table or from `this`), a verb, the case the neighbours use, and a line in `config/symbols/<unit>.csv`. Never invent a class that the type information does not have without
   `GUESS`. Not understood: it keeps `func_...`; a wrong name is worse than none. Rename only with `tools/rename_func.py`, several names in one run (`--list FILE`, lines `main:0xADDRESS NAME`). Members, constants, flags and states get a meaningful name when you read
   their use (constants as `enum` in the header of the class that owns them; the cases of a `switch` too). One declaration per type, `enum` and global,
   in the header of its owner. No pointer arithmetic with offsets.
   Style: 4 spaces, an opening brace on the same line except at a function.
   Before a landing read your own diff in `src/` and `include/`: no word about matching, drafts, tools or what was tried.
8. Marks: `/* FAKE: why */` for a form nobody would write (first look for the missing helper, class or
   type; a `goto` is such a form). `/* GUESS: ... */` for what the game does not prove.
   An unused local whose space is in the game's stack frame is no FAKE (the comment `not used` is enough); an unused variable that only steers the compiler is one. So are an empty macro or `if`, a `switch` whose result nobody uses and a clamp that never acts, if we invented them: a mark goes only when a programmer would have written the form for what the function does.

**The 15 causes behind most misses**
1. A repeated group of instructions, or a value loaded twice: a small inline getter, setter or macro. Look for the existing one.
2. Order: swap independent statements; declare in the order of first use; the constant loaded first is the first statement.
3. A block that looks shared stood twice in the source (both arms of an `if`, two `case`s). Never a `goto` first.
4. Type: sign and width of variable, member, parameter, and first of all the **return type of a called function** in its header (`s8`, `u8`, `s16`, `bool` against `int`).
5. Loop form: plain `for`; `do { } while (1)` with `break`; `for (;;)` with the exit first; `while (1)`. Try all four first.
6. `switch`: empty cases, cases with the default's body, `default:` first or last, `switch` in place of an `if` chain.
7. Early `return 0;` first and the good case last, or the other way round; one `return` per failed test.
8. One variable for the whole function, or a new one per block or loop.
9. Put a result, pointer or condition into a local before the test or call, or take the local away.
10. A constant or address in or out of a loop: a local at the top of its body.
11. Data: order of definition; `static const` inside the function; order of the classes = order of their inline functions.
12. Packets for the drawing hardware: one helper per picture of instructions.
13. `movn` / `movz` against a branch: `if` / `else` with both values, an inline with two `return`s, or a `switch`.
14. A vector aligned to 16 bytes against a plain one; struct copies; `const` initialisers.
15. `nop; nop; div.s` in the middle of a block: look at where a statement begins.

Never: change an expected hash or a check, claim a match the tool did not print, put assembly into C,
write a word about our process into code or comments, look for an existing decompilation, source or symbols of this game or of another one of its makers, search the web for names of the game.
Files and commit messages speak only about God Hand.

- **A global is loaded again after a store to a member** (the plain variable gives one load, or another order): not a plain variable. Pointer: `inline T *&X() { return g_X; }` in its header, used as `X()->`. Number: a member of one object if neighbours are used together, else an inline function that returns a reference. No `volatile`, no FAKE mark for it (`docs/compiler.md`).
- **All C++ but the sound code is compiled with `-mvu0-use-vf0-vf15`** (since 31 December 2026: 15 registers more, so more constants leave a loop, `tools/loops.py`; what notes before that say about loops may be wrong). **Main is compiled with `-g`, the modules are not** (`config/compiler.json`, applied by `tools/cc.py` by itself): the `nop; nop` in front of `div.s` and `sqrt.s` come from it. `--flags` in `try.py` replaces everything: write `-g` there too.
- **Vector operations and square roots are operators and functions, never assembly of your own**: `include/vec.h` has `a + b`, `a - b`, `+=`, `-=`, `*=` of `cVec` with a vector, `v += s`, `v -= s`, `v *= s` with a number, copy, `=` and `setUnit()` of `cMatrix`; `include/fpu.h` has `fpuSqrt()`, `fpuAbs()` (`abs.s` that keeps its place between its neighbours; `fabsf` first), `ftoi()` (`cvt.w.s` and `mfc1` in the same register; also behind a test for below zero: a conversion to `u32`) `fpuTruncate()` (`cvt.w.s; cvt.s.w`) and `fpuFraction()` (`cvt.w.s; cvt.s.w; sub.s` through `$f0`).
  The product of two matrices in place (28 instructions, `vmulax.xyzw` ...) is `vu0MulMatrix(d, a, b)`, called by its name: an operation of `cMatrix` around it gives other code. Do not call the other `vu0...` yourself. An interrupt handler ends with `ExitHandler();` (`eekernel.h`).
  Functions that are as a whole assembly stand in `README.md`, each as one block: change nothing in them.
  Not allowed: the remainder (`div.s; cvt.w.s; cvt.s.w; sub.s; mul.s` in one block: `Move` and `MoveScroll` of r501),
  and a bare `cvt.w.s; cvt.s.w` pair that none of these gives (`process/leads/asm_conv_review.md`): park with that reason.
  `itof()` (`mtc1; cvt.s.w`, allowed since 31 December 2026) is the counterpart of `ftoi()`: use it only where the plain conversion was tried and the game loads the same member again behind the
  conversion without a store between, or moves nothing past several of them. Never as a means to shift instructions: a use without that sign is a FAKE.
- **`bool` has one byte** (`-fbyte-bool`): `slti; copy; andi 0xff` is a function or variable of type `bool` (`isInRange` of `range.h`, `isIdInRange` of `objId.h`, `bitTest`, `flagTest`). A pair `slt` / `sltu` in a loop limit: the getter returns `u8`.

You think that the original programmers wrote a piece in assembly? Do not add it; landing refuses it. Leave the `INCLUDE_ASM` line, write the evidence into
`process/leads/asm_<name>.md` (the instructions, every place in the game with the same block, why C++ cannot give them) and say `MAIN: yes`. Being stuck is no evidence.

## Landing

- `.lanes/N/tools/land.sh "<unit>: <what was matched>"`, in the background without a timeout of your
  own. **About two landings per part**: when the file's first round stands, and at the end; a change of a
  shared header lands at once. After its line `snapshot taken`
  go on editing; at the end the lane is brought up to main by itself.
- `RESULT: NOT LANDED - ...`: read the reason, fix it, run it again. Conflict: the files
  have git's conflict marks; keep both sides' work, take the marks out, land again.
- What others need goes to `process/leads/<unit>.md` (one file per source file); a cause that holds everywhere:
  one entry in the right file of `process/idioms/`, symptom first, three lines at most.

## When to stop

Every call reads your whole session again. At **240,000 tokens** you are told to finish; at 300,000 no comparison runs any more. Until then go on to the next function of your part: you know the file now, a fresh agent would have to read it all again. Also stop
after 25 calls without a landing-worthy result: land what matches, park or save the rest, and end. What fills a session: whole files by `cat`, `sed` or `grep` without `head`. Print what you need.

## Report: at most 80 words, then two lines

Functions matched (number, bytes), parked, anything surprising. Then exactly:

```
RESULT: <the last line land.sh printed>
MAIN: no        (or: yes: what the main session must decide or fix, in one line)
```
