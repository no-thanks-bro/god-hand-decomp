# Loops: shape, and what is taken out of them

Classes `flow`, `code`, `regs` and `order`, when the difference is in or right in front of a loop.

## Shape

- Test at the top and `b` at the bottom, ours tests at the end -> the test calls an inline function: `i < getNum()`; `i < num` gives a test at the end. Write the plain `for`.
- An endless loop not turned round in the game -> before any `goto` try `for (;;)`, `while (1)` and `do { } while (1)` with `break` (they differ), then the test the other way round:
  `if (go on) { ...; wait(1); } else { break; }`, then the result in a variable first: `bool active = p->isActive(); if (!active) break;`.
- Entered by `b` to its bottom, where the step, the exit test and the exit's own code stand -> `for (;;) { step; if (end) { ...; break; } ... }`, the exit first.
- Entered by `b` to the test at its bottom, ours has the test twice (copied in front) -> what comes behind the loop stands inside, in front of the `break`: `while (1) { if (isEnd()) { kill(); break; } ...; }`
  (`Slot1::mainTask`, `taskResult` of r040; the wrong forms had a second test or an inline function that did nothing).
- `b` into the middle, increments and the wait at the top -> `for (;; speed += a, wait(1)) { ...; if (end) break; }`.
- `b` back to the top with the exit in the middle -> `sel = 0; while (sel == 0) { ...; if (end) { sel = 1; break; } wait(1); }`.
- A search loop: `do { if (found) break; if (end) return; i++; } while (1);`, or `do { p = next(p); if (p == NULL) break; if (ok) return p; } while (1); return NULL;`,
  or `if (p[i].isUsed()) continue; found; break;` (the block for "found" then stands in front).
- A search with `bc1t out; move; b top` that keeps its test at the top (`break`, `goto` and `for (;;)` all give another shape) -> what is done with the element found stands inside:
  `i = 1; while (1) { if (x < key[i].frame) { rate = ..; m_Scale = ..; break; } i++; }` (`cCockRader::trans`).
- A variable declared inside the block for "found" stops the turning of the loop: declare it in front.
- `while (*REG & BIT) { }` tests once before the loop -> behind a call it does; behind an inline function count the rounds: `for (i = 0; *REG & BIT; i++) { }`.
- A state machine that starts over -> `do { next = 0; switch (..) { .. next = 1; } } while (next);`; if the constants stay inside the body it was `top:` with `goto top;`.
- `bgez` counting down in the game, ours compares addresses (or `slt ptr,end`) -> how the element is reached: `list[k]` through a reference in the block; a search in a fixed table
  is `do { ..; p++; } while (--num);`; one element address in a variable at the top of the body gives the compare with the end.
- `return x;` out of a loop that does the same as the code behind it -> `break;`.
- `p->next` : `while (p) { if (..) { p = p->next; continue; } ..; p = p->next; }` against `for (; p; p = p->next)`: the same code, but more uses count for the registers.
  Counted on in the slots of all branches = `p++` in both arms.
- "Draw a number, again if it is taken" inside a counted loop, and two pointers to the same element run side by side -> no inner loop: `while (1) { ..; if (same) { continue; } ..; i++; if (i == N) break; }`
  (`continue` gives no loop of its own to `loop.c`, a `do { } while (same)` does; r700 `R700Init`).
- An outer loop without the alignment `nop` at its label, or whose constants stay inside (it looks like `next: ... if (p) goto next;`) -> an inline function with a result that ends with a call of itself, `return moveNow();` (`cSndTransferList::Move`; also possible in `main`): a jump, but no loop for the compiler. A `void` one stays a call.
- A copy of the loop's tests stands in front of it and the game jumps from there into the middle -> a pointer set before the loop too (`INFO *info = NULL;`) is one variable in both places.
- `li v1,2; beqz v1,end` at the top of an outer loop -> the count of the inner one is a variable declared in front of the outer loop.
- The counter is copied behind the loop -> a second variable set before the `break`: `dir = i; break;`.
- Loops of fewer than 6 instructions are filled with `nop`: `tools/ps2as.py` does it.

## What `loop.c` moves out (`loops.py SRC FUNC`)

A constant or address goes out when `T * savings * life >= instructions in the loop`; T starts at 79 (loop with calls; 158 without; the sound code `sde_`: 64 and 128) and falls by 3 with each one moved; two passes. So the game's
asm gives a window for the number of instructions at that time, and instructions that vanish later count. What adds some and leaves no code:

- a value read through an inline getter (+1), a getter inside a getter (`Mgr.getX(no)` -> `getElem(no)->getX()`), narrow return types (`s8`, `s16`: the widening vanishes in combine);
- `list[i].x` in place of a running pointer; `u32 kind` for a `u8`; a value in a local; `no > -1` for `no >= 0`;
- a counter raised by an inline with a reference: `static inline void add(int &size, int num) { size += num; }` (3 each);
- steps: `a -= x; a *= y; a += x;`; code that stands twice and is joined later: `if (a) { if (b) x = 1; else x = 0; } else { x = 0; }`;
- block notes of inline functions between a constant and its use lengthen its `life`. So does a block of its own with a local (`{ f32 u = s; .. }`): `esp37::Trans`, where the `%hi` of an array has to go out only in the second pass
  (then the outer loop leaves it alone: it does not touch what the inner one has just made).

- the `%hi` of global objects (`g_X.f()`) taken out of a loop, or `lui v0; addiu a0,v0` for `lui a0; addiu a0,a0` at each call -> `inline cX &X() { return g_X; }` in the header, used as `X().f()` (`cOmSetParam::setOmData`).
- The game moves other constants out of a loop than ours -> `loops.py`: calculate how many instructions the loop must have, then look for the plainest form with that number: a matrix given to a function as itself
  (`sceVu0CopyMatrix(mtx, pCamWork->m_ScreenMtx)`, a conversion of `cMatrix`) in place of `.m` counts one more, a global pointer in place of its getter lives shorter (`Gp_draw_fan`, 97.8% -> matches).
- Constants and addresses of globals leave a long loop (they are then made anew at each use, in a register that goes round: `lui t2`, `lui v0`, `li a3`), ours keeps them -> count with 79 (`process/leads/vu0_option.md`)
  before the text is changed: with it the plain form was right in `espStrip::Trans`, `PullEmitter`, `Cloth::calcForce`.
- The address of one vector (`addiu a0,sp,0x70; jal; daddu a1,a0`) is made anew at each call in a loop, ours keeps it in a saved register -> every call stands in an inline function with `f32 (&)[4]`,
  used with `.v`: `VecNormalize(side.v)`; a `cVec &` gives no difference (`espStrip::Trans`, 77.5 to 94.2%).

Until 31 December 2026 the files were compiled without `-mvu0-use-vf0-vf15` and T was 64: what older drafts and notes say about counts of loops, missing instructions and refused forms is to be measured again.

Do not leave senseless code (`size++; size--;`, results nobody reads) as the answer: it only shows how many instructions are missing. Look for the getter.

- A constant stays inside in the game, ours takes it out: too many instructions are missing, or it is a variable set inside the body and used in another block:
  `int closed = 2; if (flag) { if (p->getStatus() == closed) ..`. Set in the branch, or as a plain number, it moves out.
- A constant is taken out in the game: a local at the top of the body, `float ofs = 1792.0f;`; two uses by `if (a) { X } else if (b) { X }` in place of `||`.
- Two limits compared in the last lines of a loop, one pair of `slt` turned round -> the far limits are locals in front of all tests (`int maxX = ..; int maxY = ..;`), the near ones are written out (`calcCornerFlat`).
- One constant in two registers for an `int` compare and a byte store is what the build's compiler does by itself. Write the plain form with literals.
- An invariant part (`row * 8`) is computed in front in the game, inside in ours -> a variable as the first line of the body; `(w / 2)` written out at each use, also in the condition,
  gives `srl v0; daddu a3,v0` in front.
- `li s2,6; .. slt` in place of `slti` -> the count is a variable: `int num = sizeof(list) / sizeof(list[0]);` in place; in an inline function it becomes `slti`.
- The base of a table is taken out in the game -> a local pointer to the table, then the index. Address made in place -> the plain global, `obj.member` itself.
- The same address in two saved registers (`addiu s3,X+4; daddu s1,s3`) or a constant loaded anew at each use though equal -> the pointer is set twice in an inline function:
  `T *p = NULL; if (no >= 0 && no < 16) p = &tbl[no]; return p;`. `loop.c` does not join a register that is set twice.
- A loop's member pointer is loaded again at the top though the bottom has just loaded it -> it is read through a getter: `getGroup()->info[i]`.
- The part behind the last pass of an inner loop belongs into it: `while (1) { ..; j++; if (j >= 3) { ..; return; } }`; constants then stay where the game has them.

- The address of a local array (or `%hi` of a table) is made just in front of its loop in the game, ours makes it earlier, at the start of the block, and keeps it -> the count is a local, `int num = sizeof(list) / sizeof(list[0]);`,
  set at the top of the function: the test in front of the loop is then not solved before `gcse`, so the address may not go up past it, and `loop.c` takes it out later (r700 `taskLight`, 98.4% to a match).

## Counters and pointers

- A counter `x += 4` is set to 0 behind the constants that leave the loop (`lui; lui; daddu s1,zero`), next to a plain counter; its shift for a `short` parameter stays in the loop ->
  `(addr >> 8) + i * 4` with `s64 addr = 0` at the top of the function: a start of 64 bits in the sum (`clearVram`, 95% to a match).
- `mult` of 0 with a size in front of a loop -> the counter is set to 0 at its declaration at the top; the `for` has no first part.
- `daddu a0,a1,zero` for the second of two zeros -> `u32 i = 0; u32 sum = 0; for (i = 0; ..)`.
- A counter needs half its priority -> it was set to a zero that is known already: `int no = 0;` in front of the loop, `no = 0;` again before the inner one, and `no` is read somewhere.
- Several short loops with counter and pointer exchanged in all -> one `i` for all loops (try `u32`, `int`, `s16`), each with its own pointer; a loop with calls keeps its own.
- Loops behind each other have their values in the same saved registers -> the variables stand once at the top of the function and all loops fill them; otherwise each block has its own.
- `i * size` computed too early in front of a loop -> a pointer got its first value there (`parts = list[i];`) and is set anew in the loop: the load is dead, the product stays.
- In a loop over `p[i]` two registers hold the same `i * size` -> a local declared in the middle of the body: `INFO *info = p[i].info;`.
- `lh -2(a1)` where the game walks `0(a1)` over a list of structs -> a reference at the top of the body: `TAG &t = tag[i];`.
- A copy of a pointer in front of each inner loop, used only there -> an inline function takes the variable by reference.
- `for (i = 0; i < num; i++, no++)`: two counters give two groups of addresses; the second vanishes.
- Two constants of a loop in each other's saved register, uses equal -> one instruction more or less in the loop turns it (an argument taken into a variable first).
- `lbu v0; beq v0,i; daddu v1,v0` (a loaded bound is copied before the loop), ours loads it into `v1` at once -> the bound is read in the loop's condition, not in a local
  (`p < m_pList->m_pEnd`), or through a getter with the member's narrow type: `getPartsNum() != i` (`cOmDoor::Initialize`).
- The game jumps to the test at the bottom (`b`), ours copies the test in front of the loop -> a part of the test is an inline function that takes a `const int &`: `i < getGroupEnd(group)` (`cOl12::breakGroup`).
  The copy is made only while the test has 20 instructions or fewer: a nested `bool` inline (`isZero(num) == true`) lengthens it and vanishes later (r040 `taskResult`).
- `[i][0]`, `[i][1]`, `[i][2]` read as -8, -4, 0 from one pointer, and the loop counts down -> the element goes through an inline with `const int &`, and the float array beside it through one with `f32 &` (r020 `SetPos_LevelID`).
- The bound is calculated in front of the loop and copied to a second register (`addu v1; sltu; daddu a2,v1`) -> no local for it: the expression stands in the condition (`while (p < (u64 *)((u8 *)pSave + SIZE))`, `i < size / 4`).
- No test in front of a second loop though its counter was set far above (`sll v0,a2,2; addu ...` with a counter that is 0) -> `do { } while (no < NUM)` with a `break`.
- Two pointers to one local array in a loop (`lbu a1,0(s1)` beside `daddu a0,s0`), one of them made anew from `sp`; ours has one -> the member is read through a getter: `set(list[i].getNo()); list[i].start();` (r601 `taskEm`, `R601Init`).
- Packets written in a loop, other constants stay in front of it than in the game -> `p->set(a, b, c)` (inline: each constant lives until the stores) against three assignments, per packet; a limit as `int max = 38;` in the loop.
- `slti` whose result nobody reads, and a value made twice around it -> an `if` whose two ways end in the same code.
- A value stays in front of the inner loop in the game, ours takes it out of the outer one too -> the test on entry of the inner loop counts though it is gone at the end: `k < div` with `div` a local constant, not `k < 6`
  (`esp03::setup`). The dump `-dL` gives the reason for each value: `Insn n: regno r (life n), savings n  moved` / `not desirable`.
- The address of a local (`addiu a0,sp,0x50`) is made anew in the loop, ours takes it out into a saved register -> the call into the vector library stands in an inline function that takes the vector as `f32 (&)[4]`, or a `cVec` by value: `MtxApply`, `VecDiv`, `MtxRotX` of `mtx.h` (`Draw_Line2`, `drawCircleLine`).
- A loop counts 8 to 1 with `bnel`, ours 7 to 0 with `bgezl` -> a second counter that runs down: `int num = 8; for (int i = 0; num != 0; i++, num--)`.
- An address of a local is moved out in ours and made anew in the game, or the other way round, by one or two in `life` (`loops.py`): the notes of inline functions count. `a += b` of `cVec` has life 5, `vu0AddVectorXYZ(a.v, b.v)` 3; a copy through one more inline function has one more.
  Which of the two runs moved it can be read from the asm: what the second run takes out stands behind all of the first. An address or `sw` that comes a few places late = its `life` was too short for the first run.
- `li v0,160` made anew in the body (`&pen[no]`), ours keeps it for the loop -> one of the places that use it stands there once too often (or too seldom): each one adds to `savings`.

## Which of the two passes over a loop took a constant out (`checkGoal`, `moveRace` of `DogRace`)

- The compiler goes over each loop twice. In front of the loop the constants and addresses stand in the order in which they were taken out: constants of the first pass, its counted addresses, the counter that
  runs down; then those of the second pass. The game has an address in front of `i = 4`, ours behind it -> the loop could not be turned round in the first pass: `i` had one more use, `Foo *p = &m_Foo[i];` in the body in place of `p++`.
- A constant with a short life (`~2` in `flag &= ~2`) leaves a loop of up to about 60 instructions in the first pass, a bigger one in the second (dump `loop`, `-da`: "not desirable"). A constant behind the addresses, the game has it in front ->
  it lives longer (`u32 mask = ~2; flag &= mask;`) or the loop was shorter.
- The same mask or flag through `setHideFamily(isHide)` against `setFlag(FLAG, isOn)` (the flag as an argument): one step more of `life`, taken out in the first pass in place of the second (r020 `titleGameSel`).
  A value stored through a setter of the object, `getWork(no)->setAlpha(48)`, against one with the number, `setIdAlpha(no, 48)`: another scratch register.
- `list[i * 3 + n]` and `list[i][n]` give different groups of addresses (`mult` by 12 or `sll; addu; addiu; sll`): try both for each loop of the function (r020 `titleLevelSel`: `[0][i * 3 + n]` for most).
- `~2` on a `u32` gives `lui 0xFFFF; ori 0xFFFD`, `~(1 << no)` of `bitOff` gives `addiu -3`: the constant tells which one was written.
- Two pointers of a loop have each other's register and `this + n` stands first -> a pointer to another member, used in a later loop, is declared in front of it (`DogRaceDog **ppGoal = m_pGoal;`).
- One constant in two registers in a loop, for a compare as `int` and a store of two bytes; ours has one -> the store stands in an inline function with `const int &`: `setType(const int &type) { m_Type = type; }` (`cWorldLight::Light_curent_set2`). The first constant is an `int` and the store comes later: only a reference to 64 bits keeps them apart (`cMcSys::setEnd`, a FAKE).
- `a || b || c || d` with a call behind it, and the loop is some 15 instructions short in the first pass -> an `else if` for each reason with the same call in each: 5 instructions each, joined again at the end (`cSnd::MoveRoomBgm`, 88 to 100%).
  A script that writes 200 mixtures of plain forms and prints score and length of the loop (`try.py --variants`, `loops.py --variants`) takes two minutes: calculate the length first, then look only at those that have it.
- One constant (`1` for `== true`) belongs in the game to all tests of a loop but not to a store `m_IsLive = true` in it, whose `li` has a register of its own; ours joins them all, in the first one of the loop -> the constant of the first
  test is not made in the loop: it is compared with a variable set in front of it (r505 `ElectricTask`, 98.8% to a match). Every scratch register behind it that goes round (`v1`, `a0`, `a1`...) turns with one such use more or less.
- A bit's mask is taken out of a long loop in the game, ours makes it at the test -> the test is an inline function: `bitGet(&p->m_Flag, 26)`, `isFlag(p->m_Flag, FLAG)` (`Light_curent_set`, `cWorldLight::Move`).
- The address of a member array (`this + n`) kept over an outer loop, the elements read as `p[i]` from it, while single elements are read as `n(this)` -> the array is a small struct with an inline `operator[]` (or `get` / `set`):
  each use lives one instruction longer. A pointer in front of the loop gives the other operand order (`addu v0,v0,v1`) (`cCollisionScroll::checkSphereSolid`).
- A constant is taken out of a loop behind another one, ours leaves it inside (life 1) or puts it first (set in front) -> an assignment of its own behind the branch: `value = ..; margin = 0.001f; value += margin;` (`ObbCheckObb`).
- The inner loop is not peeled in the game (one test of the end in front, `m_pCard[i]` or its address made once) -> `int j = 0; do { ..; j++; } while (j < NUM);`, with a first value that is not constant `if (j < NUM) { do .. }` (`Poker::IsTwoPair`, `IsOnePair`).
- A table in a loop is read by several running addresses of its own, ours by one -> the member that differs is wider than what is stored (`u32` text number into a `u16`): the narrowed load does not join the others (`cSubScrShopMain::moveCommand`, 80 to 100%).
- A counter lies on the stack in place of a saved register (or the other way round) and its priority in `lreg.py` is within 2% of its neighbour's -> count the copies of `i--; continue;`: one `if` for each reason instead of one `||` adds instructions that are joined again after the registers are given (`moveItem`).
- A constant of a flag (`~0x200000`) is taken out of a long loop though it is used once -> the statement stood in both arms of the `if` in front, through an inline function (`bitOff(flag, no)`): lives and uses of equal constants are added up. `tools/loops.py` shows it.
- Constants and `this + n` of a loop are taken out in the game (also kept on the stack), ours has them inside with `life 1` -> `p->x = (p->x & MASK) | c` and `p->m = list[no]` through small inline functions (`setRgb(p, c)`, `setTex(p, t)`):
  the constant is loaded with the arguments and lives longer. `cCockRoulette::moveSelect`: 73 to 98.8%, stack frame included. `loops.py` prints the life of each one; compare with what the game has in front of the loop.
- A constant from `.rodata` is read through its whole address, made anew at the use (`lui; addiu; lwc1 0(v0)`), and another address has the saved register that ours gives to its upper half
  -> `const int &num = FLAG_NUM;` in front of the loop, `num` at that use (r003, r105 `MoveFlag`).
- A number stays inside a loop with `life 1`, the game takes it out in the first pass -> it comes from an inline function that returns it as `int`: `static int GetTestCardNone() { return TEST_CARD_NONE; }`
  (life 3; `s16` / `u16` as return type gives 1 again). A number as argument of an inline function that builds the vector (`getFront(6.0f)` for `cVec(0.0f, 0.0f, 6.0f)`): life 7 in place of 5 (`BlackJack::StepDealCard`, `cCockRader::move`).
- `this + n` kept over the loop in one arm (`addu v0,s6,s4`) but made anew behind the `if` (`addiu a0,s0,n; addu a0,a0,s4; lw 0(a0)`, the first half also in the delay slot of the `b`) -> the element is read
  through an inline function with the array and the number: `static T *&GetCard(T **p, int no) { return p[no]; }`; the call that fills it keeps `&m_pCard[i]` (`BlackJack::StepDealCard`).
- About 25 instructions too few in a long loop with many tests of one `s8` member -> its getter lies in a second one with another width: `s16 getMarkType(obj) { return obj->getRaderMark(); }`, each use makes three that vanish.
  `s8` over `s8` leaves `sll; sra`, `int` over `s8` gives none (`cCockRader::move`, 90 to 99.5%).
- Two constants of a loop stand in the wrong order in front of it, and the first pass takes both out -> their `life` has to be so short, or the loop so long, that only the second pass moves them: life 2 by
  `(src & ~mask) | (dst & mask)` in an inline function (written out 1, as an argument 6); 6 to 11 instructions more by getters with `bool` and `s16` (`cCockRoulette::moveSelect`, 98.8% to a match).
- Two constants of a loop in each other's saved register, one of them the mask of `bitOff` (`addiu -2`) with life 2: it is taken out in the second pass -> the mask as the argument of one more inline
  (`flagAnd(flag, ~(1 << no))`) lives 4 and goes in the first (r200 `R200Move`).
- Values taken out of a short loop stand in another order in front of it (`srl` of a colour in front of `addiu p,pos,16`, ours behind) -> no walking pointer in the source: `pos[i - 1]` in the loop, the compiler makes the pointer
  itself and sets it up after the values that `gcse` took out (`Gp_draw_sprite`, `_spriteFT4`, `_spriteTim2`: 94 to 100% in one step).
- The masks of several flag tests in one loop: only some are taken out of it -> count the instructions with `loops.py`; `bitCk` behind one more `bool` inline (`ckFlag5ec(no)`) makes the loop 2 longer per test
  (r103 `taskGuard`, uniform and plain with T = 79; the mixed tests that matched with 64 were wrong).
- The game loads the bound (`p->num`) again in each round though nothing in the loop writes, ours keeps it in a register -> the test in front of the loop reads it through another variable than the loop: the typed pointer is
  declared inside the test of the parameter, `if (pMotion) { MOTION_DATA *motion = (MOTION_DATA *)pMotion; for (..)`, not above it (`MotionGetParam`: 71 to 100%).

- **In a loop over an array the pointer stays at the element and a byte is read with an offset (`lbu $v0, 0x3($s1)`), ours has moved the offset into the pointer:** the byte was cut out of a whole word, `(u8)(x[i].rgba >> 24)`;
  the compiler makes the `lbu` only behind the loop pass (`ClutColorSetWorkInterpolate`).
- Two loops with the same body, only in one of them `this + offset` is taken out -> it has 3 or 4 instructions too few in the first pass: a getter for a member of 8 bits (`s8 getClutOfs()`) or a setter
  with a parameter of another type adds them, and they are gone at the end (`MESH::setTexture`). A constant that leaves the loop although the game loads it at each use -> the test is `isFlag(flag, CONST)`.
- **All operations right, but one or two constants leave the loop that stay in the game's** (order and registers wrong everywhere): the loop is one to three instructions short. A group of lines that stands in several functions
  is an inline function with the values as parameters: each parameter is an instruction more that is gone at the end (`setTex0` in `texture.cpp`). Or a pointer that goes on behind the last use too (`Tim2LoadTexture`).
- `&obj.m_Member` (or `i + n`) shared by the later calls of a block, but the first call of the block calculates it anew, in ours one register for all of them that also leaves the loop -> the test of a constant inside an inline
  function is solved only by the first `cse`: the value goes in changed, `setDisp(no, true)` with `getIDWork(no)->setHideFamily(!isDisp)`; with the constant itself the test is gone before (`JukeBox::DispBgm`, 67% to a match).
- The offset of a member is added in front of the loop (`addiu v0,v0,0x1E; .. lb 0(p)`), ours keeps it in the load (`lb 0x1E(p)`) -> the local that is compared with the member has its narrow type (`signed char prio`), and the element
  is a pointer in the loop (`SdeChannelGetPrio`).
- A loop that the compiler does not turn round and whose back jump goes to a step in front of a call (`.. p->z += speed; sleep(1); test; way += speed; b` to the step) -> the step is written twice, in front of the loop and as the last
  line of its body, and the exit stands in the middle: `step; do { sleep(1); if (!(a < b)) { break; } way += speed; step; } while (1);`. `while (1)` is turned round (r205 `taskOpenDoor`, 74% to a match).
