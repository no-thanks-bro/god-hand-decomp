# flow: other branches, blocks or targets

`bnel` / `beql` have the first instruction of their target in the slot. Loops: loops.md. Equal calls joined or not: calls.md.

## Returns

- `bltz` where the game has `bgez` over a shared `return false`; or `bnez x,L; b end; li v0,0; L:` where the game has `beqz x,L` and `return 0` at the very end ->
  turn it round. Guards first (`if (!p) return 0;`), the last test positive: `if (ok) { ...; return 1; } return 0;`.
- `beq` to a block at the end that loads 0 -> the early return first: `if (type != 1) return 0.0f; return x;`.
- `bnel v0; b end; li v0,0` for a failed call -> `if (f()) { ...; return true; } else { return false; }`.
- A block `return 0` in the middle that later tests jump back to -> `if (ok) { ... } else { return 0; } return ret;`; or guard clauses in place of nested `if`s
  with one `return -1` at the end.
- `if (a || b) return 0;` whose first test jumps over a second `return 0` -> two statements: `if (a) return 0; if (b) return 0;`.
- `if (a >= MAX) return 0; if (!b) return 0; ...` jumps to the end, the game into the last `return 0` -> `if (a < MAX) { if (!b) return 0; ... } else { return 0; }`.
- `return 0` keeps a block of its own while another condition goes straight to the end -> only that one sets a result variable (`else { ret = 0; }`).
- `return true` in the middle where ours jumps to the one at the end -> each branch in front of it has its own `return true`.
- `b` to the very next instruction, both with `li v0,1` -> `if (!call()) { return 1; } return 1;`.
- `bnel v0,zero; li v0,X; jr ra; nop` at the end where ours makes `movz` -> the `return 0;` at the end is missing in the source.
- A second `return 1;` seems to need `goto found` -> turn the tests round: each failure returns 0, one `return 1;` at the end.

## Tests

- Error test first or good case first: `beqz` with the good case first and the error last = `if (no >= MAX) { return -1; } ...; return 0;`.
- `bne` over the body with `return 0` as the last block, ours begins with `beql` -> early return of the wrong case first.
- `beq 5; beq 6; bne 7` to one body, ours a range test or `movz` -> the member through its getter in each test: `getStep() == 5 || getStep() == 6 || getStep() == 7`.
  Same cause for `a == 9 && f >= 0 || a == 10 && f >= 0` that becomes one test.
- `a < N && (a != 0 && t[a])`: the brackets keep two tests of `a` from becoming one range test.
- `beql v0,zero` and then `bnel v0,4` to the same place, ours only the second -> `if ((x = f()) && x == 4)`.
- `sltu; bnez L; b M; move v0,zero; L: lw v0` for an element with its number -> an inline getter with `if (no >= num) return NULL; return list[no];`, not `? :`.
- A member tested twice behind each other: ours skips the second test -> the second stands in an inline function with a narrow parameter, or a local with a first value
  stands between and is set in the second block: `int isOn = 0; if (x == 1) { isOn = g(); ... }`.
- A failed test jumps into the `else` of a later `if` (looks like `goto`) -> the test is kept in a local and asked twice:
  `bool cancel = ck(A); if (cancel || ck(B)) { if (!cancel && ok) { .. } else { .. } }`.
- `(A && x) || (B && y)` with one body: ours reads the flag word once, the game each time -> `if (A && x) f(); else if (B && y) f();`, joined by the compiler.
- `if (p && p->x > 0) A else B` where the game loads `p` a second time at A -> three arms: `if (p) { if (p->x <= 0) B else A } else B`.
- `if (a || b) X;` and a global is loaded again at X -> the test stood the other way round with something in the first arm that is gone:
  `if (!(a || b)) { ... } else { X; }`. A label with two jumps ends what the compiler knows.
- `xori; andi; bnez` over the whole body -> `bool off = !(flag & BIT); if (!off)`, no early return.
- `bnel` to the one arm in the game, `beql` to the other in ours, a value from one of two places -> `if ((flag & 1) == 0) { x = b; } else { x = a; }`; `!(flag & 1)` is not the same (`cMcSave::makeSaveData`).
- `sltiu x,1` / `xori 1` for bit 0: `!(flag & 1)` gives `xori v0,v0,1; andi`, `(flag & 1) == 0` the plain branch.
- Both arms of an `if` jump to one A and one B -> `if (a ? x > 1.0f : x > 0.0f) A else B`.
- `li v0,1; bnez v0` (a test whose result is known) -> a variable that only ever gets 1 (`int ok = 1;` at the top, tested later): it gets no register, its stores vanish.

## Branch or conditional move (`movn` / `movz` / `sltu`)

- `andi; beqz; ori x,x,2` where ours has `ori; movn` for `if (x & 1) x |= 2;` -> the bit is set by the inline function of `bit.h`: `bitOn(x, 1)`.
- Two `li` with a branch where ours makes `movn`: the choice stands in an inline function with a small return type and two `return`s,
  `inline char kind(p) { if (!x) return 5; return 4; }`; or a `switch` with cases written out in front of `default:`; or the other value is set in each arm of an `if / else`.
- `li x,1` before a branch and `movz x,zero,flag` behind it, ours `sltu` for `no = 0; if (flag & bit) no = 1;` -> the condition around it is an inline function that gives 1 or 0
  (`if (isMirror())` with `if (mode & 2) return 1; return 0;`), or a variable that was just set to 1: its 1 is in a register (`cEma6::dispHands`, two FAKE less).
- `beqz; li s,2; b; move s,zero` for a bit that a test sets or takes away (ours `movn`) -> written as bits: `if (x) flag &= ~2; else flag |= 2;`; both become constants only after the pass that makes `movn`.
- `bc1tl; li v1,1` where ours has `bc1t; li; li; movn` for `if (f(a, b) <= r) ret = 1;` -> the result into a variable first: `f32 dist = f(a, b); if (dist <= r) ret = 1;`.
- `bc1f; addiu s,1; daddu s,0` -> both ways written: `if (x < y) side = 0; else side = 1;`.
- `slti; beql; subu` (or `bne; move; addiu`) around one short value where ours makes `movz` -> the arm makes the value in two steps, over another variable: `ang = 360 - val; val = ang;`, `x = y; x++;`. One plain assignment is always turned into `movz`.
- `x = b; if (!x) x = a;` becomes `movz`, the game has `bnez; move; move` -> a third case: `if (b) x = b; else if (a) x = a; else x = 0;`.
- `beqz v0,+2; x = y` where ours makes `movn` -> the arm works its value out itself: `if (k > data->num - 1) { k = data->num - 1; }`.
- `x = p ? &p[n] : 0;` where the game works out the whole value first (`beqz` + `b`) -> the value comes from an inline function.
- Forms: `if (x & bit) return 1; return 0;` = `li v0,1; movz`; `int r = 0; if (a != 1) r = 1;` = `movn`; a ternary or the bare expression = `sltu` / `sltiu`;
  `bool b = false; if (x & BIT) b = true;` = `and; sltu $zero` (ours `sra; andi` for `!= 0`).
- `li x,2; sltiu c,r,8; movz x,3`, ours `li 3; li 7; sltu; movz` -> no `?:` and no `else`: `n = 2; if (r >= 8) n = 3;`.
- A row `x = 0; if (a == 2) x = 1; ...` gives `movn` for the first test, `movz` in the game -> it begins with the case 0: `if (a == 0) x = 0;`.
- `movz` between two values, ours `movn` -> the clamped variable is an `int`, the value cast: `int n = (s16)(x / 5 + 1); if (n >= 2) n = 2;`; or change the parameter itself.
- `slt; movn a0` on a copy of `abs(value)` -> no variable for the kept one: `limit = abs(value); if (limit > MAX) limit = MAX; ... abs(value) / top`.

## Switch

- Compare tree in ours, jump table in the game (or the other way round): the table needs enough values in a small range. `case a: case b:` with one body becomes one range;
  a text of its own for each `case N:` keeps the table. An empty case far away (`case 99: break;`) makes the range too wide: a tree.
- The table starts at 0 though the first case with code is 5 -> the empty cases are written out in front of `default:`.
- Tests `== 1`, `== 0`, `== 2` with no `slti` between -> the variable is unsigned. `slti 3; beql; bgtz` over 1, 2, 3 -> there is a `case 0: break;` too.
- Ranges (`slti 0x30`, `0x5A`) that all go to the default -> cases with the default's body written out; which test comes first tells how many there are on each side.
- `bnez state,end`, and the first call of `case 0` sets `a0` anew although it still holds it -> an empty second case: `case 1: break;`.
- `beqz x,else` with `li s0,1` in its slot long before `= 1` is stored -> `switch (x) { case 1: default: ..; break; case 0: ..; break; }`.
- Every case keeps its own `sb`, ours has one at the end -> `default:` stands last. `default` first in the asm = first in the source.
- `sll 24; sra 24` in front of the table = an `s8` variable; without = `int sel = f(); switch (sel)`.
- The tests for `case 4`, 5, 9, 6 as `beq; slti; slti` -> all values of the enum are written out, one far away.
- A `switch` behind `u32 r = rnd() % 10` with cases 0 to 4 and 5 to 9 gives `sltiu x,5; beqz; li; li`: no conditional move.

- Two tests of a compare tree share only their last `beq` (`li v0,A; b X; .. li v0,B; X: beq v0`) -> the default body stands first in the source, and a `case` further down has the same body written out again.

## Shared ends

- Blocks that seem to need `goto`: write the block twice; the compiler joins equal ends. It joins from the last instruction up, in front of a jump from two equal
  instructions on, in front of code from one.
- A block that stands twice is joined only from its last store on, the game joins all of it -> the short arm first: `if (a < 2) { x = 10; } else { long }`.
- Two arms share only their last store while ours stores in both -> the statement behind the outer `if` stands at the end of both of its arms.
- Two branches with the same last tests are merged in ours -> `return a < b;` as the last test in one of them.
- The address of a local is set once more in a block that ours enters with the register already right -> two jumps go to that block in the game: one body for both tests, not the body written twice.
- A store through a saved pointer in each arm with a copy of the pointer in front -> `bar = &work[N]; bar->w = x;` written out in every arm.
- `m = 0;` in the slot of `beqz` and `b end`, ours one `bnez` to the end -> it stands in both branches.

## Slots

- One `nop` too many in the slot of a branch near the end of a function that returns `$v0` -> an unconditional jump to the end stands behind the branch: look for the block that needs it.
- A row of `if (x) break;` where ours fills a slot from the target and the game does not; or a branch with an empty slot that keeps its first target -> the note of a vanished loop
  stands there: an empty `do { } while (0)` among the tests (macro, else FAKE).
- A label behind a jump is aligned to 8 (a `nop`) for no reason -> a loop note: a getter with a loop, or `do { } while (0)`.

## Range of a number

- `r = 0; slti v0,id,LO; bnez; slti v0,id,HI; r = v0; andi v0,r,0xff` (or `bltz` / `slt` with a 0 in a register, the upper bound stored to the stack) -> `isInRange(no, min, max)` of `include/range.h` (min in, max out).
  The cause is `bool` with one byte (`-fbyte-bool`, live; `process/leads/byte_bool.md`). Object numbers use `isIdInRange` of `objId.h`.
  It takes `const int &`: a number of another type is stored to the stack. No store in the game -> an inline function around it that takes the number by value: `inline int isEnemy(int id) { return isInRange(id, 0x200, 0x300); }`.

- **`beqz p; move $v0, $zero; lhu $v0`: `p ? p->x : 0` whose value comes from an inline getter** (`p ? p->getX() : 0`); with the member itself the zero is loaded earlier, with an `if` and two `return`s a `b` is added.
- The game jumps back to an early `return 0` (`beqzl` over it, tables and tests lead there), ours to the last one -> the function does not end with `return 0`: `if (!isOk) { return 0; } ..; return 1;` (0x20d398).
- A test on the same member in every `case` that looks half merged (`sltiu 3` in front of a jump into the next test) -> it stands once behind the `switch` (0x211c08).
- `if (cond) return 1; .. return 1;` against `if .. else ..; return 1;`: with one `return` for both arms the `li v0,1` comes behind the last store, with a `return` in each arm in front of it.
- A joined block stands behind a LATER `case` in the game, ours behind an earlier one -> the last `case` falls into `default:` (`if (setNextAttack()) { break; } default: setNextAfterAttack(); break;`).
- A test for 0 (`beqz`) in the tree of a `switch` where ours has `slti v0,x,2; bnez` -> the variable is `u32`. A table that begins at 0 or ends later than our cases -> the end case stands beside `default:` (`case 0: case 16: default:`).
- Two tests with different limits joined from `c.lt.s` on (`lui 16; b; lui 6.25; c.lt.s`) -> two `if` with the same body, one in each arm, each with its own braces and no `else if`.
- **The tree of a small `switch` begins with another case, the operations are the same**: with an `int` and only cases from 0 to 127 the compiler weighs them like letters (0x38 counts more than 0x3C);
  the middle one of three first = the value is an `enum`, or a case lies above 127. Seen in `pl00::checkDamage` (`getNo46()`).
- Each arm of a `switch` loads its own arguments (`$a0` again in each) and one shared `jal` with a `nop` follows -> the arms hold the call **and the whole `if` behind it**, not `x = f(18);` with a test afterwards.
- `li 1; sltu; movn` for a value cut off to 0 at 1 or less, not `sltiu 2; movz` -> one variable: `u32 num = get(); if (num <= 1) num = 0;`.
- Many ends `setRno(..); return 1;` stay apart in the game and only the last store is shared, ours joins them whole -> the **last** arm of the function also ends `setRno(..); return 1;` (no common `return 1;` behind the `switch`): a jump that shares one instruction with the code in front of its label is not compared with the other jumps.
- `li v0,1` stands inside an arm: `return 1;` in the arm; arms that go to a common `b end; li v0,1`: `break;` and one `return 1;` behind.
- A `switch` over 1, 2, 3 to 5 has a jump table in the game, ours compares -> two of the equal numbers have their own body (`case 3: case 4: x = 5; break; case 5: x = 5; break;`). A table that begins lower or ends higher than ours: these numbers stand as `case` at the `default`.
- A label is aligned to 8 (a `nop` in front of it) behind the one statement of an `if` (`bc1tl L; mov.s; nop; L:`) -> a loop note: `while (x > max) x = max;` in place of `if`.
- `sltiu t,x == 2; movz t,2; movz t,3` -> `t = 0;` and one plain `if (x == ..) t = ..;` after the other, no `else`, no `? :`. A `switch` over it that has the entry 0 in its table: `case 0: break;` is there.
- `slti 0x200; slti 0x300` on one loaded id, ours one range test -> the id comes from an inline getter that returns `int`, called in each test.
- `state = NEXT` whose constant stands in a register of its own in front of the loops of that `case` -> `state++` (the compiler knows the value from the `switch`; r204 `taskBattle`).
- **Every `case` with `return 0;` ends in a branch of its own (`beqz; daddu v0; b`), ours joins them all into the last one** -> the last test of the function is also turned round: `if (!init()) { return 0; } ..; return 1;`,
  not `if (init()) { ..; return 1; } return 0;` (`cEmad::setup`: 79% to a match).
- The second `return 0;` or a jump over the second test is missing in ours -> one of two tests of the same flag through `isFlagClear()` (`bit.h`), or `if (ok) { ..; return x; } return 0;` twice, nested (`cEmBase::Trans_Extra`, `getRubyAddr`).
- `xori v0,N; bnel v0,zero` where ours keeps N in a saved register over the loop -> a `bool` function for the test: `isEnd() { return m_State == STATE_END; }`. `lbu; xori 1; andi 1` -> `bool m_IsOn : 1` and `isOff() { return m_IsOn == false; }`.
- Many `case`s with the same call, each with its own `jal`, ours has one -> `return f();` in each case and `default: return ..;` as the **first** case (`MessScript::runCode`).
- `b` over a single instruction that is the same in both ways (`b L; daddu a0,s1; daddu a0,s1; L: jal`), and a 0 in a saved register -> the call stands in both arms with all that follows it
  (`if (t > 0.0f) { blend = t / all; f(p); p->rate = blend; } else { f(p); p->rate = 0.0f; }`): joined from the `jal` on (`moveMotion`).
- Nested `switch` with numbers in every arm: the tree tells how many cases there are; one test more in the middle = a `case` in front of `default:` with the default's body. Where the equal arms were joined tells which inner
  `switch` was the last one: move an outer case until the last blocks are in the game's order (`GetEm00CharIndex`).
- **Waiting loops of the rooms: each has one of three forms, try them for every loop on its own** (with `sleep(1)` inside): `do { if (c) { what follows; break; } sleep; } while (1);`, `while (1) { if (c) { what follows; break; } sleep; }`
  and `while (1) { if (!c) { sleep; } else { break; } }`; two reasons to stop can each have their own (`if (dead) { ..; break; } if (!won) { sleep; } else { break; }`). The statement behind the wait stood in the `if` in front of its `break`:
  sign: only the register of one address differs, a copy of it (`daddu s3,s0`) is used behind the loop, or a constant's `lui` stands in another place (r508 `checkBridge`, r500 `QuoitsEventHuman`, `QuoitsEventEnemy` 70% to a match).
- `and` with 0x40000000 and `bltz` on the same flag word -> `bitCkTop(&flag, 1)`, `bitCkTop(&flag, 0)` of `bit.h`: a bare `flag & BIT` gives another order of the two tests (`PathFinding::search`).
- `li 1; copy; movz x, zero, bit` in both arms where ours shares one `movz`, or gives `sltu` -> the variable has a first value in front of the `if` around it (`no = 1; if (isFree()) { no = 0; if (bit) no = 1; .. }`): `cEm00::dispHands`.
- An address of a global is copied (`daddu s2,s1` in the slot of the branch) and only the block behind the branch uses the copy, all else the first one -> the `if` is a `switch` with a second, empty case: `switch (answer) { case 0: ..; break; case 1: break; }`
  (r000 `taskTicketDoor`, 82% to a match).
- **A dead `li r,0` in front of a label that nothing jumps to** (and behind it an address made a second time, though `cse` should have joined the two): an `if` whose test the compiler solved only in `combine`, behind the pass that deletes
  dead code, and whose two arms became the same store. Look for an inline function with a clamp that gets the limit itself: `m_HpMax = hp; setHp(hp);` with `if (hp >= m_HpMax) m_Hp = m_HpMax; else m_Hp = hp;` (`cOl40::Initialize`, 92.75% to a match).
  How it was found: an empty loop in that place gave all other registers right.
- **Two branches go on in one piece that others jump over (a `goto` into an `else`, or into another `case`)** -> an inline function: the others `return` early, the piece stands at its end (`cTaskWork::resume`, `setObjData`).
