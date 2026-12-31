# The two rules of `tools/late_loads.py`: what the whole game says (31 December 2026)

Repeat: `process/tools/late_loads_test.py lib | all | plain | parked` (nothing of the build changes; each rule is switched off alone, with the flags of the build. The profile `ee-gcc2.95.3-136-late-loads`
in `config/compiler.json` has no `-fbyte-bool`: do not compare with it as it is).

**Recommendation.** Rule 1 (late loads): change, for all C++ files at once, after a fresh agent has tried to refute it. Rule 2 (one constant of two widths): keep the compiler as it is; one open function is no proof.

## Rule 1

The rule is `fixed_scalar_and_varying_struct_p` of `alias.c`: a plain variable at a fixed address and a store to a member at an address that varies cannot be the same. It asks for the two marks "scalar" and "in a struct" of the
memory, so a reference, an array element or a member of an object is not covered.

1. **The C library of the game was compiled without it.** `atexit` (0x3a7b88) and `printf` (0x3a6a20), in the published text of the library, with `extern struct _reent *_impure_ptr`: build 1.36 gives 82.1% and 72.0%, the only difference
   is `_impure_ptr` loaded again behind a store to a member; with rule 1 off in `cc1.exe` both MATCH at the first try. C has no references, and `volatile` is out (the first lines of `atexit` use one load three times).
   No build at hand gives `atexit` (15 to 67% for the others); the registers are saved as only 1.36 does it. The text is from memory, not from a file; it is short and matches word for word. Sources: `process/parked/compiler/`.
   - `_S_chunk_alloc` says the same (95.33%, MATCH without the rule), but its line is from memory too, and a local for the piece gives 95.33% with both. With a list of `volatile` pointers nothing changes.
   - The other templates of the library in the game (sort, heap, find, `_S_refill`, `_S_oom_malloc`) have no plain variable behind such a store: they match with both.
   - The opposite: `__register_frame_info` and `__register_frame_info_table` (0xcdc8, 0xce20 of `McPort`; 0x3224d0 of main) load the plain pointer `objects` in front of all stores, so their compiler had the rule. It was another build: their
     neighbours save `$s0` with `sd` and end with `j`, which 1.36 and the game never do. So a compiler with the rule is seen where there was one.
2. **Finished files as they are:** 8,363 functions (inline copies and modules in it, each source once): 8,362 stay MATCH. Not only the match: the code of all others is the same, byte for byte. The one is `R021Init`.
   - `R021Init` is no counterexample: it sets `m_State`, `m_Step` and `m_Count` through `pRoom` with one load; with `void setState(int state)` in the class it matches with both compilers. Needed when the compiler is changed.
3. **Drafts:** 225 functions compared (87 of 288 texts gave no result in the first run, nearly all because the headers have changed since). Rule 1 off: 3 nearer, of these `cActionButton::move` (99.3%) MATCH; `taskDoors` of r304 worse (99.23 -> 95.00).
   Before `cIDBase::initialize` and `setWorkFromData` were landed: 5 nearer, 3 MATCH. With plain variables also `cMessage::roomInit` (73% -> MATCH) and `taskGuard` of r103 (92.7 -> 95.2).
   - `taskDoors` is no counterexample either, but open: the game loads `g_SaveManager` *behind* the last stores into `ang`, as without the rule; only the upper half of its address stands at the top of the function. No form gives both (21 tried with each compiler).
4. **Plain variables.** Not ten functions but all: every getter that returns a reference to a pointer or number (27 names, 60 variables) replaced by the variable, by script, nothing else changed. Of 8,275 functions:

   | | functions |
   | --- | --- |
   | MATCH with both | 8,108 |
   | MATCH only without the rule | 159 |
   | with neither | 7 |
   | MATCH only with the rule (`R021Init`, above) | 1 |

   The 167 that are not MATCH with both stand in 81 files. The 159 include, one per file, `setPlCamera`, `cMessDrawFont::draw`, `cPlCamera::calcNormal`, `esp06::copyScreen`, `cCockRoulette::systemInit`, `transFade`, `openCasino`, `startLoadRel`, `drawBlur`, `cSnd::MoveVol`: ten of ten.
   The 7 match in plain form with both compilers after a small natural change: `skipTask` with two `if` in each other for `&&`; the six copies of `taskCountDead` when the number comes from an inline member of the room, or with an unused pointer to the room in front.
   **So 0x10f8 of `r100`, the only function that stood against plain variables (`docs/compiler.md`), has a plain form.** Not compared: 83 start functions and local types, whose names hold the path.
5. **Counterexamples: none found.** The count of `global_scan.py` finds 88 places where a value is kept over a store. 34 stand in finished functions that match in plain form without the rule. The other 54 are in open functions: most are stores of 8 bytes into a
   packet, the kind that also stands 13 times among the 34. Read by hand: nine of the functions, no place that needs the rule (in 0x2d45b0 `FILTER_ADDR` must then be read into a local variable; 0x1698 of `r101` is an error of the script; `CoreSave` is an object). The rest is not proven.

**The strongest argument against.** No published or original compiler without this rule is at hand, and 1.36 with references gives every finished function: 8,363 of 8,363. The terms in `CLAUDE.md` 4 allow a changed copy only if no original build gives the game's code.
Strictly that holds only for source with plain variables, and that they were plain is a conclusion. The C library proves that a compiler like 1.36 without the rule existed, not that the game was compiled with it. The change brings almost no new matches, and the repository would build with a compiler that nobody can download.
Against that: without the rule one cause explains 159 functions of about 80 files with natural source, down to numbers that one function uses, and no place was found that speaks for the rule.

If it is changed: `R021Init` gets `setState()`, the `FAKE` in `stl_alloc.h` goes, the getters can be replaced file by file later (`X()->` gives the same code with both). C files need the same three bytes in `cc1.exe`.

## Rule 2

- Off: all 8,363 finished functions keep their code, none needs it and none speaks against it. Drafts: 2 nearer, 0 worse; `cMcBoot::fileLoad` MATCH (91.28%), `ElectricTask` 90.30 -> 90.99.
- `fileLoad` has only an unnatural form for build 1.36, `setEnd(const u64 &)`, marked FAKE (12 more tried here: setters by value, by reference to `int`, `u32` and `bool`, a pointer, an enumerator, a constant, `|=`, two orders of the `if`). `Light_curent_set2` and its two sisters have one (`setType(const int &)`).
- `espStrip::Trans`, `TransSmooth` and `PullEmitter`: no change with rule 1, rule 2 or both off (77.68, 82.94, 57.89%). Constants that the game takes out of a loop are not a matter of these rules.
- It has nothing to do with rule 1: another file of the compiler, no library function with published source shows it.
