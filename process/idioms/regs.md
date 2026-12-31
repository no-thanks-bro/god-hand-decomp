# regs: the same operations, other registers

`only stack offsets differ` = frame.md. Constants of a loop = loops.md. Compute before trying: `lreg.py SRC "f32 Func("` prints uses, lengths and priorities.

## How registers are given

1. **Within one block**: values that live in one block only, by `floor(log2(uses)) * uses / length`.
2. **For the whole function**, the same formula: everything that crosses a block. Uses in a loop count more (depth + 1), a variable set to a constant
   counts its length twice. `$s0`, `$s1`, ... go out in this order; on a tie the variable declared first gets the lower one.
3. Equal blocks are joined and repeated stores deleted **after** that. Code that stood twice in the source has counted twice, though it is gone in the end.

So ask for each wrong register: does the value live in one block or in the whole function? Did something count that is no longer seen?

## Causes to check first

- `$v1` behind a call where ours has `$v0` (`lhu v1; addiu v1; sh v1`) -> the callee returns a value nobody reads: `int`, not `void`. Correct the header; `abi.py` shows it.
- A function that only hands on to another one has its saved parameters elsewhere -> `return f(..);`.
- All scratch registers of a block are shifted -> a value lives there that leaves no code: a first value never read (`cFoo *p = NULL;`), a small getter,
  or an address in a local pointer that finds no register (`f32 (*mat)[4] = Work.m_Mat;` in front of the loops).
- `addu a0, OFFSET, this` where ours has `addu a0, this, OFFSET` for an element of a member array -> its member is read through an inline getter of the element: `m_Rel[type].isLinked()`.
- A scratch value sits in the argument register of another call -> one variable `no` for the whole function that elsewhere is that argument.
- A value has the register that the one in front of it just gave up -> a variable with a second life far away: use one variable for both places.
- `lw v0,X; lw v0,n(v0); sw a,m(v0)` several times, ours has `$v1` in the middle -> one pointer variable set anew each time.
- `lui a0; sw zero,sym+0x1C(a0)` where ours uses `v0` -> the pointer variable of the other blocks is used here too.

- Neighbouring short values (`lb; addiu; sw`, three times) have `v1, v0, v1` in place of `v0, v1, v0` -> the first one lived one instruction longer: a constant local at the top of the function
  that is used only far below (divisor, limit of a loop), finds no register and is made again there (`REG_EQUIV`, not in "Register dispositions"). Two such locals of the same value count twice (`esp03::setup`).

- `$v0` / `$v1` swapped over a calculation and a `beqz` in front of it that is a `beql` in the game, both together -> a member is read into a local before the calculation:
  `int hp = m_Hp; if (..) damage *= 2; hp -= damage;`, not `m_Hp - damage` behind it (`cOmBase::checkDamage`). The load moves in the first pass of the scheduler and the second one hides it: the order in the game does not show it.
  Always the same two places wrong: search by these places, not by the percentage (`process/tools/member_variants.py`, `traits`).

## One variable or several

- Try one variable at the top against one in each block, for `i`, `num`, `no`, `p`, `ang`, `len`. Put combinations into one `--variants` file: one change alone can look worse.
- Declared at the top without values (`f32 x3, z3, x0, z0;`), the order of the declarations is free of the order of the loads.
- A small variable set in two branches -> one for the function, declared as the FIRST one.
- A float result one register off -> a variable is used again: `ang = ABSF(diff(..));`, later `ang` for something else. The same float in `$f0` in one block and
  in `$f1` in the next -> a variable of its own in each.
- The constant 1 sits in the register of another variable -> that variable is set to 1 there: `bit = 1;`.
- Two constants in `$v0` / `$v1` the wrong way round in front of two stores -> one of them is a variable that is set in two blocks.
- Two variables change roles: `case A: b = arg; a = tbl[b % 4]; ... case B: a = arg; b = tbl[a];`.
- A sum in another register than its operand -> a variable of its own: `f32 number = value + half;`, not `value += half;`. The other way round: the same variable.
- An extra `daddu` copy of a pointer -> declared up front with `= NULL`, set later. A copy that only ours has -> one `p`, set early and used last: `p = add(1); return p;`.
- `beql` before the last load and `v1` for its address -> `u32 ret; if (..) ret = x; else ret = y; return ret;`, while the first guard returns directly.
- A value is summed up in the register it was read into -> the member is read twice: `no -= info[k].num; int size = info[k].num;`.

## Two saved registers exchanged: more or fewer uses

- `a || b` in front of a short body -> two `if`s, the body written out in each.
- `while (p) { if (..) { p = p->next; continue; } ..; p = p->next; }` in place of `for`: more uses of `p`. `return i;` in the loop in place of `break;`: one more of `i`.
- The variable of a `switch` is too low -> each case has its own copy of the same call. `case a: case b:` with one call counts once. A variable set in each `case`: cases with
  the same value as blocks of their own, in the order of the numbers.
- A parameter tested once -> the same `if (param)` stands in both arms of the `if` in front of it.
- `if (a) { X; if (b) Y; } else { if (b) Y; }` looks in the end exactly like `if (a) X; if (b) Y;`.
- `if (hp <= 0) { X } else { X }` leaves no trace when X does not end with a call and the test uses a register that is there anyway.
- A constant that lives longer than it should -> the same store stands once more further down: `n = 2; if (x) { ..; n = 2; }`.
- A variable set to a constant twice (`int i = 0; ... for (i = 0; ..)`) is too low -> `for (; i < n; i++)`. Its address taken by an inline (`u32 &far`) makes its length single.
- `1 << n` tested twice -> one `u32 bit` for the function. A constant stored after a call from a saved register -> `int step = 1; m_Rno = step; f(); m_Attack = step;`.

## Two saved registers exchanged: a life longer or shorter

- A local narrower than its value or of the other sign, `s16 room = Global.m_Room;`: the widening counts for the life and is gone at the end.
- An argument taken into a variable first: `u32 no = Global.m_No; off(no, ..)`.
- What `combine` removes (casts, copies) does not change the length; a block without a call that stands in both arms does.
- `(float)w` in `$f20` though no call lies between it and its `div.s` -> the division stands behind the next call in the source.
- Exactly 3 local values in a block are sorted by comparing 1-2, 2-3, 1-2: the order can come out wrong. 2 or 4 values turn it.

## Addresses

- `lui; addiu` built anew at each use, ours folds to `%lo(sym+n)` -> a local pointer at the top that found no register: `WORK *wk = &Work;`.
- `addu` with index and base exchanged -> pointer arithmetic with a variable (`u8 *from = ofs + base;`), or `table[no].x` at each place, or an array in place of a cast to `int *`.
- `return a + b` with exchanged operands -> `u16 base = f(); base += i; return base;`.
- `sll a1,i,6; addu a1,a1,base` -> `u32 list = ..; T *p = (T *)(i * sizeof(T) + list);`.
- `p->next` tested and then assigned -> no local, `p->next` written three times.
- `w = a * *p++; h = b * *p++;` with every factor in `$f0` -> the factor goes through one local: `rate = *p++; w = a * rate;`.
- `begin` / `end` of a list in other registers -> first `list = p->begin;`, then `size = p->end - p->begin;`.
- `(u64 *)buf + n` and `buf + n * 2` give the same instructions, but other registers behind them.

## Widths and unions

- `lbu` in `$v1`, the game `$v0`, near `(flag ^ 1) & 1` -> `!(flag & 1)`.
- Getters with a narrow return type (`s8`, `s16`) count more than with `int`: try all pairs in one `--variants` run.
- One parameter has the next higher register, as if one were taken -> a value is put together byte by byte in a local `union { s16 number; u8 part[2]; } half;`:
  it counts as alive from the top of the function. One union = one register further.

## When nothing fits

- `lreg.py` says `local` or too few uses for a variable -> code that stood in both arms, or a variable shared with another branch.
- A wish for `$f12` or `$a0` far from any call came over operands that die on the way: in the compiler's dumps (`-da`) `.greg` shows `preferences`, `.lreg` the `REG_DEAD` notes.
- `permute.py` for some minutes, before anything `FAKE`. It finds narrower locals and declaration orders, not missing getters or wrong return types.
- `do { } while (0)` around a statement raises its loop depth: a probe that shows which use is missing. Then look for the real cause.
- One of two addresses (`lui %hi`) that are made at the top of a function has the last saved register, ours gives it to the other one -> a pointer member that is read before a call into a local of its own block
  (`cOm4f *lever = Room()->m_pLever; lever->setLock(true);`), also far from the place that differs (r608 `taskBridge`; `permute.py` found it in a second).
- `mov.s b,a; neg.s b,a` (the first variable is read again), ours `neg.s b,b` with one register less -> the first variable is mentioned once more behind the last use of the second one,
  also in a store that is thrown away: the next result goes into the same variable (`ang = Turn_dest(..); if (absF(ang) < x) { ang = capVu0MagnitudeSqXZ(..); if (ang < 1.0f)`).

- **`lw $a0; beqz $a0; move $s0, $a0` where ours loads $s0 and copies to $a0, or $v1 in place of $v0 in one `case`**: the variable is declared once at the top of the
  function and several `case`s set it (`pl01 *pJacket;`), not one variable per block. Solved three functions of `cEventActor` that the permuter could not.
- The game copies a loaded pointer (`lw v0,..; daddu a1,v0`) and uses the copy much later, ours loads the member again -> `gcse` keeps a value only if no call stands in front of the load in its block. A test without an effect ended that
- `li $s6,1` in front of a test and used far below in `bne` -> the test calls an inline function with `if (..) { return 1; } return 0;`: `cse` keeps its 1 for the later comparison (`espBase::init`).
  block in the source: `ang = Turn_dest(..); ang = absF(ang);` with `ang` not used (nothing of it is left in the code; `cEm00::ckDamageEm75`).
- `addiu a1,sp,X` anew for each call, ours keeps the address of the local in a saved register -> each use through an inline function with a reference parameter that hands on `m.m` / `v.v`; a conversion operator
  or one direct call with the local makes the register again (`MtxInitUnit`, `MtxRotVec`, `MtxMul` of `mtx.h`).
- `movz a1,s0,v0` or a saved address where the game branches and loads the argument in both arms (`bne; b; addiu a1; addiu a1`) -> the whole call stands in both arms: `if (x) ang = Turn_dest(.., a, PI); else ang = Turn_dest(.., b, PI);`.
- `mov.s f1,f0; .. mov.s f20,f1; neg.s f1,f0` -> the result goes into the variable that was also an argument, its absolute value into a new one: `ang = Turn_dest_dir(x, ang, PI); f32 absAng = absF(ang);`.
- **A constant stays in a saved register or on the stack and is even shifted there** (`li $s4, 0xE00; srl $a2, $s4, 5`), ours computes it -> the variable is set in both arms of an `if` / `else` to the same number;
  the condition leaves at most one load at the top of the function (`lw Sys+0x210`), sometimes nothing. All filters of `classCFILTER_TAG`.
- The square of a distance: `(a.x - b.x) * (a.x - b.x) + ..` written out in the inline function; with `x`, `y`, `z` in locals the second difference has other registers.
- `swc1` of a constant that nobody loads again (a place on the stack for each call) -> `limit()` / `limit2()` of `range.h`: the limits are `const f32 &`.
- Two registers changed places right behind a call whose result nobody uses (5 rows, no order of the statements helps) -> the callee returns `int`, not `void`: look at the return types of its sisters (`SetEffectPos`, `SetEffectParts`).
- A flag in a saved register although no call lies in its life -> one variable for several blocks far apart. Two saved registers changed over and the numbers of `lreg.py` lie close: look at the order of the `case`s; `li s2,1` in the slot of the last `b` of the comparisons = the body `x = 1; break;` is the first arm.
- `x = f() & 7` goes through `$v0` and `sltiu s0,v0,1`, ours `andi s0` -> `x = 0; if ((f() & 7) == 0) x = 1;`.
- **A constant stored to a member gets a later register than ours and is loaded first** (`li a0,3; .. sb a0`, ours `$v0`) -> it is used once more in a branch behind it: the whole `setRno(..)` is written again there, though only one of the four numbers differs (`cEm00::ckHitWall`).
- **`daddu v1, v0` behind an inline function whose result is a pointer (`getParts()`), ours has no copy** -> one pointer variable for the whole function that gets the result through a local:
  `cParts *pStart = m_pObj->getParts(7); pParts = pStart; .. pParts->getWorldTranslation();`. Either change alone does nothing (`esp03::update`: 81 to 88% at ten places).
- `num * (no * 6)` with `no * 6` first and 6 kept outside the loop, ours joins `num * 6` -> the product stands in an inline function with both numbers as parameters (`esp03::getBallPointNo`).
- An address of a local is kept in a saved register over two far blocks (`addiu s5,sp,0x90` early), the game makes it anew in the second -> one more test between them that is known already
  (`x == 0 && y == 0 && z == 0` right behind `y = 0`): the label with two jumps ends the block of `cse` (`ClothHitLink`).
- Sum of products whose partial sums are not in the register of the result, all float registers shifted by one -> `dot = a * b; dot += c * d; dot += e * f;` (87% -> 96%, `ClothHitLink`).
- Loads and stores through a pointer are not reordered (`lwc1; mul; swc1; lwc1; ..`), ours loads all first -> the pointer variable is one for several loops (set twice: the compiler no longer knows its base).
- A sum in another order of the `add.s` and the loads (`cCockRoulette::reset`): `p->x = p->x + a + b;`, not `p->x += a + b;`.
- A block that copies the next element down in a list is followed by the step in only one arm (`daddu` of the size) -> plain `for (u16 j = i; j < num; j++) { if (j != num - 1) { copy } else { f(); } }` (`cCockMiddleBoss::removeDead`).
- All reloads of spilled variables go round other scratch registers (`lw a1,0x100(sp)` in the game, ours only `$v0`, `$v1`, `$a0`) -> one single insn in the whole function needed one more register:
  look for the block where the game holds three values in `$v0`, `$v1`, `$a0` and loads a spilled one. That block is wrong in the source, not the 100 places (`ClothMove`: 87% -> 98%).
- A float has a saved register though no call lies in its life, and the frame is one float too small -> one variable for all angles and rates of the function (`ang`), a second one for limits.
- One scratch register wrong for a value that lives in a small piece, and a shared variable (`no`) is read there -> that piece has a variable of its own (`u8 upper` in place of `no`: `ClothMove`).
- A member is loaded again right behind its store (`swc1; jal f; lwc1 $f12` in the slot) -> the sum stood at the end of both arms of the `if` in front; the arms were joined later (`cOm59::moveParent`).
- The address of a local vector is made anew behind a call, ours keeps it in a saved register -> the members set one by one (`v.x = ..;`), not `set()`, and `v *= mtx` in place of `sceVu0ApplyMatrix` (`EmClothMove`).
- `lui` of a constant vector moved out of a loop, ours not (or the other way round) -> bind it to a reference in front of the call (`const cVec &origin = ..;`).
- The address of a local matrix or vector is made twice, ours keeps it in one saved register (also: other order of the stack places of kept addresses) -> the first use stands in an inline function that gets it by reference.
- Several loops use the same register for the counter -> one `u16 i;` at the top of the function, not one per `for`.
- A float that is only loaded, copied and returned is held in a whole-number register (`lw; mtc1 $a3,$f0`) -> a local `union { f32 f; u32 u; }` (`cWorldLight::getAreaRate`).

- **`lui` of address halves alternates between `$v0` and `$v1` (or the other way round) far above the real difference**: these halves were moved in front of a loop, found no register and are made again at each use, with the spare registers in turn.
  One place that needs a second spare register changes all of them. Look at the end of the block first: in `softReset` the order of the last three stores put 20 rows right.
- **A small constant (`slt v0,v1,t3` with 0x300 in a register, ours `slti`) stands in front of the loop, and an object, a number or a pointer is copied behind the load (`daddu a3,a2`), both copies used later**
  -> an inline test in the loop takes its number and limit by `const int &` (`isFrom(const int &id, const int &min)`). `displayOmLayer` 38%, `searchWeapon` 87% -> matches.
- `daddu` of a size in front of a loop, ours sets it at once -> the pointer has a wider type and the size is divided (`u128 *p; p += size / 16;`): `Tim2LoadClut`.
- The result of a call goes into the register of a parameter (`daddu $t1, $v0`), ours keeps `$v0` -> `no = func(no);` whose variable is still used or set behind the next test (`cScenario::execUpCut`).
- **One value in two registers: a scratch register for the tests up to the first call, a saved one behind it** (`lw $a1; daddu $s1,$a1`), ours has one -> a variable of the whole function that is used again later, and a local copy
  in the loop: `no = List[i]; int skill = no; if (no == 11) ..; list[n].m_Skill = skill;`, later `no = irand() % num;`. The same variable for the swaps (`old`) puts `lw a1; sltu a0` right (`pl00::moveGodReel`).
- In a loop the game copies a saved address back at the end of each turn (`daddu s0,a3` in the slot) and stores through a counter of its own -> two pointers from a getter: `src = getConfig(); dst = getConfig(); for (..; i++, src = getConfig()) dst[i] = f(src[i]);` (`cDir::init`; with the member itself 95%).
- A product of a temporary object loads y, z, w again through a register and x not: the object came as the returned reference of an inline method (`rot = parentRot.Inverse() * rot`, `Inverse()` returns `*this`).
- Two equal loads in the wrong order next to `speed *= rate`: write the product out at each use (`(speed * rate) * (speed * rate)`), no changed variable.
- One constant in two or three registers, a copy that is never read, a sum that is not joined with its neighbour -> a small inline function with `const T &` parameters (`alignUp(const u32 &n, const u32 &align)`, `src/texture.cpp`).
- `lw $v0; addu $v0, base` at two places, ours takes the saved register of the result -> one variable for both places (set twice, it is no local of the block): `pFile = ofs[0] + base; .. pFile = ofs[i] + base;` (`cVram::loadSet`).
- A constant for the counter of a loop one store too late or early against a constant from inside the loop -> the inner constant in a local in front of the loop (`cVram::beginFrame`).
- The 1 of `1 << no` has a register of its own that is never reused (`li a2,1; sllv a0,a2,a1`), or is taken out of a loop in front of other constants -> two locals in the inline function: `u32 bit = 1; u32 flag = m_Flag[no / 32]; return (flag & (bit << (no % 32))) != 0;`, `bit` first (`cMcSys::isFile`: `GetNewFile`, `setProgressCheck`).
- `lw v0; daddu a0,v0; xori v0,v0,6; beqz; .. xori v0,a0,7`: a loaded member is copied, the first test uses the load, all later ones the copy; ours tests one register -> the comparison is an inline function with two references,
  `isPatt(const T &a, const T &b) { return a == b; }`, called with constants: the constant is stored to a temporary object, so `cse` loads the member again and `gcse` makes the copy (`Slot1::moveRot`, 72% -> matches).
- A scratch register exchanged between two variables of an endless search loop -> the step stands once at each exit (`if (isNg) { n++; ..; continue; }`), not once at the bottom: more uses, joined later (`SlotReel1::move`).
- A constant that is stored gets `v1`, the game has `a0` though `v1` is free again -> the same store stands once more behind the next branch (`m_Line = 5; if (top < 0) { top = 0; m_Line = 5; }`): the second one
  is taken away after the registers are dealt out, its use counts (`cSubScrGodReel::control`).
- `lreg.py` shows twice the length that a variable really has -> its first value is a constant (the note `REG_EQUAL`): its priority is halved. A value that is no constant counts in full. Code that stands twice in the
  source and is joined later counts with all its uses.

- **Temporaries of a sum in a loop have fixed registers of their own (`mfc1 $t0; sll $t0; andi $t0`) that are also used in front of the loop:** one variable for both (`int g = to - from; ... g = (int)(..); g <<= 8; g &= 0xFF00;`), changed in place by
  statements of their own (`makeClut`: 85% to 100%).
- **Behind a call whose result nobody uses, `$v0` and `$v1` (or all short-lived registers) are exchanged up to the end of the block**: the called function gives nothing (`void`), our header says `int`, or the other way round (`scePrintf` in `bg_mode.cpp`).
- The variable that a `switch` sets gets too low a priority (`$t1` for `$t0`), the blocks stand 0, 1, 2 -> a body for every `case` in the order of the numbers (1, 2, 0, 1, 2); the first copies vanish
  behind the later ones (`cSubScrWaza::move`). In the same way a timer: `if (t == 0) { ... } else { t--; }`, not `if (t) { t--; break; }` (`cCockGameOver::moveColiseum`).
- A copy too many, or `bc1fl` for `bc1t`, around a smaller value or an absolute value -> macros, and the result goes back into the variable that was asked: `x = MIN(max, ABS(x))` (`Turn_dest`).
- Only a `mov.s $f12` stands a few places too early or late among the arguments of a call, every form of the call gives the same -> the number stands at another place in the parameter list: the registers do not
  show where, the order does (`cModel::calcLight`, `selectLight` 99.6% to a match).
- `addiu $a0, $sp, N` straight in the slot of a call and the same address made anew behind it, ours keeps it in a saved register -> the array of the vector is the argument: `capVu0Length((to - from).v)` in place of `capVu0Length(to - from)` (`ChkLine`, 86 to 96%).
- `lui %hi(g_X)` leaves a loop in ours -> only a memory reference without a register for the address stays (life 1 in `loops.py`); a getter with a reference has at least 2.
- The address of a global stays in a saved register over a call and nothing uses it (a store of a member to itself matches) -> a `switch` on a member behind the call with three cases that set a local nobody reads (`pl00::checkPlCamera`).
- A temporary at the top of a function is `$v1` where ours has `$v0`, and the address of a global is taken in front -> the address goes through an inline function that takes the object (`getX(Mgr)` or a method in place of
  `Mgr.m_X`): address and sum share one register with more uses, which is given first (r501 `game`).
- The register of reloaded addresses goes round (`$v0, $v1, $a0`) and is one further from some point on -> one constant address in front of it was taken out of the loop in ours and stayed in the game, or the other way round (`loops.py`).
- **Four stores in a row whose `$v0` / `$v1` alternate the other way round, and a struct or union copied behind them** -> `T x = { { a, b, c, d } };` on a union: the compiler fills a temporary object, copies it, and gives its place to the next
  local. It writes a `clobber` in front of the stores, which takes a slot of the first scheduler and leaves no code (`readMotionCurveKeys`). A class or struct with braces calls `memset` instead.
- **A `li 4` (8, 12) that is stored or compared has the register of a longer life, or is loaded one block too early** -> it is the index of a flag word (`bitCk(Sys.m_Flag58c, 59)`: word 1 = offset 4), and `cse` uses it again behind the test.
  Ask through an inline function around `bitCk`: `isFlag58c(59)`, `isFlag5e4(62)` of `Sys.h`; the path of `cse` ends there. `cGame::roomInit` 99.2% and `waitPad` 91% -> match.
- `lui %hi(Sys+0x5E0)` for a plain store, ours takes the pointer of `Sys` that is there -> the store goes through an inline function with a reference: `setFlag(Sys.m_StopFlag2, stop)` (`waitPad` 70% -> 91%).
- **`li 1` for a `bool` store gets the next register of the round, the game takes `$v0`:** the constant was joined with the 1 of an `int` in the same loop (`loops.py`: `savings ?`). A variable set in two places of the loop stays apart: `m_IsHit = isHit = true` (FAKE; `checkLineSolid`).
- **The value that is returned sits in `$a0`, another one that ends earlier in `$v0`** (ours the other way round): the returned variable is alive while a value of one block is in `$v0`; then it no longer asks for `$v0`.
  So it is ONE variable from the start of the calculation on (load, sum, result), not a copy made at the end. Its sums without `andi 0xffff` and with a load of their own = a 16 bit member of a `union` or small `struct` (it lives in a register, without the widening of a `short` variable) (`SdeRnd`).
- A loaded pointer is copied behind the test of its id (`bne v0,t7; daddu a0,a1`), the next tests use the copy and the last one of a chain the first register -> the list element is written out at both places, `*p`, and the test in front is
  an inline function with one `const int &`: `isObjId((*p)->m_Id, OBJ_ID_X)` (r300 `taskMachines`). `cse` then loads twice, `gcse` makes the copy, and each path of `cse` picks its own register.
- **One object in two saved registers (`daddu s0,s1` behind a test, both used later), ours keeps one** -> the pointer variable is set a second time further down to the same object (`pBomb = (cOm60 *)pObj;` again in front of its last use):
  `gcse` no longer puts one name in place of the other (`pl00::kickBomb`, 62% -> matches).
- Two saved registers for one pointer (`move s0,s1`; first the copy is used, behind the next join of branches the original again) -> the copy must be mentioned in the text behind the last use of the original, only then the compiler
  prefers it and keeps both; a cast into a second variable alone gives one register (30 forms, `pl00::kickBomb`).
- **A loaded member that is only read by a test has a register too late (`$a0` for `$v0`), as if it lived on behind the test** -> it is stored again unchanged behind it, and that store is removed after the registers are given:
  a setter of the object with the old value as an argument, `p->set(p->m_pVec, p->m_Num + pNext->m_Num);` (`cEspVecPool::joinFree`). `p->a = p->a;` written out shows nothing: it is dropped at once.
- **Two `lui` / `li` of one cycle whose lives differ by one instruction decide who gets the lower register** (`sched.py --regs`: uses / length): the constant part of a 64 bit tag as a local at the top (`u64 mode = SCE_GIF_SET_TAG(0, .., SCE_GIF_IMAGE, 0);`)
  puts its `li` in front of the other. A constant that stands too late behind the registers' dealing out has a second user of its register that is gone at the end: a returned constant of the same width (`setTransClut`). Then ask the callers whether they see a result.
