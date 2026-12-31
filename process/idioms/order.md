# order: the same operations in another order

GCC schedules twice: before the registers are given (within a block, over blocks only in small loops) and after. What decides: the rank of an
instruction (the longest chain behind it), before the registers are given its weight (registers that begin minus those that end), then the number of instructions that depend on it, then its place in the source. `cc.py`'s compiler with `-da -fsched-verbose=5` prints the table (`x.i.sched`).

## Statements

- Two constants or an `ori` one place off -> exchange the two independent statements. The scheduler turns two equal ones round.
- A row of stores of constants with one from the end moved to the front -> the store that comes first in the game was the last in the source. Try each statement as
  the last one. Members with other values are the last statements, zeros in front.
- In a block of loads from one pointer the game has another member last -> the last statement that uses the pointer is preferred: put it one earlier.
- `li v0,1; sb; li v0,2; sb` against both constants loaded first -> four plain assignments against one inline setter with parameters.
- `li v1,1; lui v0; sb` where a plain assignment gives `lui; li; sb` -> a setter with a parameter.
- Stores of an inline constructor in another order at one of its places -> the order of its statements: compare all places, each excludes some orders.
- Several bits set in an array of flags -> the order of the `or`s is that of the source, though constants of one word are joined.
- A sum of squares in the middle of a stored division -> its statement stands in front, and it goes into the variable that gets the result:
  `rate = x * x + y * y; m[i] = p / r; rate = 1.0f - rate / r;`.
- A calculation that the game shows at the top may stand far below in the source, step by step: `half = fovy * 0.5f; ... half *= PI; half /= 180.0f;`.
- `addiu a0,a0,1` before the `addu` of the second part in `tbl[id] + (n - 1) * 2 + 1` -> brackets: `tbl[id] + ((n - 1) * 2 + 1)`.
- `and x,7` before `srl x,3` in `flag[no >> 3] &= ~(1 << (no & 7))` -> `u32 idx = no >> 3;` in front of the bit.
- `a + b % 6 + c % 6` with a constant added to the second rest -> the constant first: `20 + rnd() % 6 + rnd() % 6`.
- Constants and addresses of the statements in front of a loop come one step too early, behind the loop all is equal -> a division in the head of the loop (`i < w / 16`) was a local far in front of it: `int num = w / 16;`
  (a division by a power of two has a branch at first, so it ends the block there; `cMoviePlayer::InitPacket`, 95.0% to a match after 150 other forms).
- `x++` on a parameter stands after the load next to it, the game has it before -> a local that starts with the parameter, all counting in the local.

## Around a call

- **An argument (`ori a1`) or argument copy (`daddu a0,s0`) stands before the stores in front of a call, ours has it behind them or in the slot (or the other way round) ->
  the return type.** The callee returns a value that nobody reads (`int`, not `void`), or the function itself is `return f(..);`. The end of the callee tells
  (`daddu v0,zero,zero` = returns 0); `abi.py FUNC`.
- **Two instructions of equal rank stand the other way round in a block in front of a call (an `addiu` of an address against constants), 20 forms of the statements change nothing -> the return type of a function called
  there (`int`, nobody reads it).** The scheduler's last test but one is the number of later instructions that depend on each: a call that returns a value sets `$v0`, so what goes into `$v0` before it has one fewer and comes
  later. `-fsched-verbose=5` with `-da`: the lists behind `:` in `.sched2` (`cSnd::InitAdx`, 98.89% to a match after 8,500 forms). In the same way a register that is set again soon has fewer. Try `int` and `void` for every callee in the block first.
- The address of a global (`lui s0`) is made before the call whose result goes into it -> the types differ, a conversion stands between: `static u32 size; size = getSize();`
  with an `int` function, or a cast on the call, `icon = (u8 *)allocate(n);`. With equal types it comes behind the call.
- `lw s0,ptr` before a call whose result goes into `ptr->x`, ours loads after it -> an inline getter on the left side: `getWork()->m_Ang = atan2f(x, z);`.
- `lui; addiu` of a global object in front of calls that do not use it -> `cFoo *foo = &Foo;` at the top of the block and `foo->` in it.
- The result of a call is copied late (`daddu s2,v0` in the slot of the next branch) -> the pointer is one variable of two branches, declared at the top.
- `daddu s1,zero` in the slot of a call -> the assignment stands behind the call: `f(); m_Wing = 0;`.
- `i = 0` and addresses stand behind a call, ours moves them in front -> an end of a loop stood between: a macro with `do { } while (0)`.
- A sum for a call and a store in front of the same branch are exchanged -> the variable of the sum is local to its `case`.
- The address of an object (`addiu a0,Mgr`) is made behind `x < num ? p : NULL` -> the choice goes into a local first, not into the argument.

- **A value set by the call (`andi s3,v0,0xffff`) stands behind an independent load, ours has it directly behind the call** -> the variable is set twice in the function. The scheduler moves the only
  `set` of a variable up to where its life begins; with a second one (`flag |= 0x40;` as a statement in place of `f(flag | 0x40)`) it does not.

## Loads and stores

- A global is read again after a store through a pointer, or read after it: the compiler of the build does that by itself (late loads). Look for a local copy
  of the pointer or value that should not be there.
- `lui` of a flag's constant before the `lw` of the flag word, ours after -> an inline with a reference: `bool check(u32 &flag, u32 bit)`, `flagOn(work->m_Flag, bit)`.
- `addiu v1,zero,-0x11` before the `lw` of a flag word where `&= ~0x10` gives `lw; lui; ori` -> an inline with the bit as parameter: `void offFlag(int bit) { m_Flag &= ~bit; }`.
- A member such as `m_pChild` is loaded before everything else in front of a call -> an inline getter with a loop: `getParts(0)`; the loop vanishes, its mark stays.
- A load comes one place later than its rank -> an empty loop in front holds back everything behind it (a macro, else FAKE).
- All loads of a block come one place later -> the first load waits for a copy that is gone at the end: `file = data;`, with `data` set again behind it.
- A store to a hardware register stands in the slot of a call, ours in front with a `nop` -> not `volatile`: bit fields through a struct pointer, `((T_MODE *)T0_MODE)->CUE = 0`.
- One register is loaded anew with each scratchpad address and the stores keep their order -> one `register` pointer, set again for each block.

## Ends of `if` / `else`, borders of blocks

- Stores behind an `if / else` stand too early or too late, counters stand behind the last store, or the last store stands before all loads of the epilogue ->
  the statements stand at the end of **both arms**; the compiler joined them later. Try each number of statements in the arms.
- `li v0,1` of the last `return 1;` lies behind loads that should come after it -> the tail with its `return 1;` stood in two branches.
- `sh` of a flag word in the middle and `swc1` in the slot of `jr ra` -> early `return 0;` first, then the members in the order float, flags, `return 1;`.
- `x = 0;` or `sw zero` in the slot of a branch against in front of it -> it stands in both branches, not in front of the `if`.
- Two neighbours far behind an `if / else` that sets several values -> all in one statement: `c[0] = c[1] = c[2] = test ? a : b;`.
- The first `lui` of a block stands in front of the copies of the parameters -> the edge of a loop behind it: `do { } while (0);` as a macro (else FAKE).

## Divisions and addresses

- `/ n` and `% n` of one member: the test for 0 (`beql; break 7`) stands in front of the load, a constant is loaded that nobody uses -> one variable takes
  the member twice: `pos = m_No; pos %= 6; x = pos * 46; pos = m_No; pos /= 6; y = pos * 42;`. Holds for anything that is there once but is scheduled as if it stood twice.
- `lui; addiu` of one address always together, never split, 0x8000 or more behind the symbol -> the address was made 64 bits wide directly from the pointer:
  `(u64)&end << 32`, not `(u64)(u32)&end << 32`.
- `ALIGN(x, a)` = `((x) + ((a) - 1)) & ~((a) - 1)`; `& -(a)` gives another order.
- In a loop `addiu` of a walking pointer comes right behind its load -> `end = tbl; value = *end++;`. Addresses set up in one order and stepped in another ->
  they belong to two counters side by side: `for (i = 0; i < num; i++, cut++)`.
- Constants or addresses in front of a loop in another order -> the order of the loop's statements, also over a call; then `loops.py`.
- In a loop with calls an `addiu` or `lui` of a later block goes up into an earlier one, or stays -> the first scheduler moves over blocks only in loops of at most
  10 blocks and 100 lines of RTL, notes counted. Small inline functions add notes and no code. Probe: a few `{ int x; }` in the loop.
- `dst = a + b` (also `-`, `* s`) with `cVec`: the game takes the address of `dst` before the calculation, or keeps the test `this != &o` between two local vectors, or stores with `0x10(reg)` of a copied stack address
  -> `vecAdd(a, b, dst)`, `vecSub`, `vecScale` (`cOmSub.h`), inline functions with `dst` as the last reference. Ours has the address behind the calculation, no test. It took `cOmSub` from 32 and 74% to a match.
- Two addresses made in the other order in `a->m_Rot = rot` (local vector to a member) -> an inline function `set(p, const cVec &rot) { p->m_Rot = rot; }` (`cOl40::moveShake`).
- **A store through a pointer (`pos[3].w`) stands in front of a constant, ours behind it, and a global is loaded a few places later for the same call** -> the global is read through an inline function that returns a reference
  (`getStencilCockpitAddr()` of `gp.h`): the load then waits for the store. Solved four `trans` at once; look at every parked call of `Gp_draw_polyFT4`.
- `lui %hi(Sys+0x58c); addiu; addiu -0x58C` = a flag in front of it was asked for and the answer never read (`DogRace::moveBet`).
- A sum or a conversion of an argument stands in front of `frand(..)`, ours behind it -> the operands of the comparison are the other way round: `wait * 2 >= frand(0.0f, 100.0f)`.
- The arguments of a call are loaded in another order though all registers are right -> whole numbers and `f32` have registers of their own, so the code does not show how the parameters are mixed: move the whole numbers behind the floats in our own declaration (`drawTexRot`, `drawNumber` of `cScrSpriteDraw`).
- A load through a parameter stands behind a store to the stack, ours in front -> the parameter goes to an inline function by reference: `cModelData(const MODEL_DATA *const &data)` (`cModel::createParts`).
- `daddu a0,fp` / `addiu a0,sp` exchanged at many calls -> the call written out in place of an inline function with references (`ChkLine` in `cGameObj::searchRoute`).
- A float parameter that is passed on is moved at each call (`mov.s f13,f12` in front of the conversion into f12), ours moves it once at the top -> the callee has its float parameters
  in front of a pointer one: `f(pos, radius, r2, &dist, &hit)`, not `f(pos, &dist, &hit, radius, r2)`. The registers are the same, so the callee alone never shows it.
- `andi a2` of a narrow argument stands behind the copies of the float arguments, ours in front -> the callee has its parameters in another order: whole numbers and floats have registers of their own, so an unnamed function does not show it (`cArea::set`: the kind comes last).
- One `ori` of a flag stands one place too late and a load too early in front of a call -> the flag so far is a variable of its own: `u32 texFlag = a ? X : 0; u32 flag = texFlag | Y;` in place of `flag |= Y` (`createScroll`).
- **The address argument (`$a0`) is set behind `$f12`, `$f13`, in the slot of the `jal`, though the registers of the numbers live on:** the pointer is the last parameter of the called function (`frand(min, max, seed)`), not the first: numbers and pointers are counted apart. Change our own name of it.

**One store of a row of equal ones stands in front of the others** (constructor, `sw $zero` / `sb $zero`): it was the last statement of ours, the pointer ends there, and the compiler takes such an instruction first. In the game
another statement was the last one: move one that needs a constant (a float) to the end (r501 `EnemyShip::Ship`, `m_Pos.x = -17.0f`: 99.7% to MATCH). A last store as `0x20($sp)` in place of `0x20($s2)`: it stands in the caller, not in the constructor.
- A load from a table and the address of the next load the other way round -> the table is `const` (look whether it stands in `.rodata`): then its loads do not wait for stores (`SdePanVolGet`, 97% to a match).
- The same load stands behind two branches that follow each other (`bne; lw v1` .. `bc1f; lw v1`), ours has it once -> ours found the second superfluous (`redundant_insn`): the search back ends at a label or after 10 entries,
  deleted instructions counted. So something that vanished late lies between the two tests. An `asm volatile` between them ends it too: `fpuAbs()` for `fabsf()` (r501 `game`).
- Many stores to the fields of one structure, only the order open -> a search over the order of whole groups (each group plain, in the order of the structure; one part after the other against field by field),
  many versions as functions of one file, compared word by word: 135 a second. The plain order came out in 3 minutes (`setDispEnv`), where a search over single statements gave an unnatural one of 95%.
