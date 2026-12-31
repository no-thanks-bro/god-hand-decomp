# Effects (`esp..`, `espEmitter..`, `espSys`): how they work

- `SetEffect` looks up a file of effect data by type and id; it begins with "EST\0", its count is at 4, from 0x10 on stand `EST_DATA` of 0x2F0 bytes. 0x3066d0 makes one emitter for each (0x300458 by `m_EmitterId`,
  0x303a30 fills it in). An emitter makes its effects with `PullEsp`, 0x300ef8 fills one in (6,296 bytes: most members of `espBase` can be read there), then slot 3 of the effect. 0 from slot 3: it is removed.
- Pool: `g_EspBuf`, three bit fields `g_EspUsed`, `g_EspKill`, `g_EspKillOld` (`espWork.cpp`).
- What the slots do. `espWork`: 3 set up, with the `tagEFF_PARAM` of the emitter; 4 move if `FLAG_STOP` is not set, calls 2, the move itself; 5 draw if not hidden, calls 16, the drawing itself; 6 vanish after n frames;
  7 set the last frame. `espBase`, all called by 0x2fbfb0 in this order: 9 step the picture, 1 = ended; 11 to 14 not read (movement); 15 after the speed was added to the position; 10 leave the parent at `m_DetachFrame`.
  `espEmitter`: 3 set up; 4 move and make effects; 5 set the last frame; 6 fill in one effect; 7 turn; 8 move; 9 speed and gravity; 10 leave the parent.
- `cNode::getWorld...()` and `getLocal...()` return a `cVec` by value (hidden first argument); the classes copy a `cVec` in two ways: whole (`lqc2`) and x, y, z only, with a test for the same address (`operator=`).
- `espBase` 0x188 and 0x1f8 are set like a `cVec` of 1, but are not aligned to 16: a type of four floats without a name yet, `f32 [4]` in the header.
- `espStrip`: buffers from `_MemoryAlloc` in 0x2ebd10.

## Writing an effect file (`esp16`, `esp24`, `esp26`, `esp33` are complete models)

- Names of the slots: 2 `update` (one frame; calls `espBase::update()`, mostly last), 3 `setup(tagEFF_PARAM *)` (reads the parameters; 0 = the effect is not made), 5 `Trans`, 6 `vanish`, 7 `setEndFrame`, 9 `stepPattern`,
  10 `leaveParent`, 16 `draw`. A slot `jalr` at 0x50 of the table is 10, at 0x10 is 2 (8 bytes for each).
- Parameters: `EST_DATA::m_ParamF[]` (0x13C), `m_ParamI[]` (0x16C), `m_ParamB[]` (0x18C, `s8`; `lbu` = `(u8)` in front of it). `s16 = s8` gives `lbu; sll; sra; sh`, no cast needed.
- Destructor: behind the type function -> `virtual ~espNN() {}` in the class; in front of the ordinary functions (`esp24`) -> written in the .cpp. The constructor is only declared, `espWork.cpp` has it.
- `bad_alloc` at the start of `.rodata` = `#include <new>` first. `Trans` as `jr ra; nop` = an effect without picture.
- `if (p == 0) p = usual;` for a parameter, with `mov.s` in the slot of `bc1f` = `getParamOr()` (`espWork.h`).
- Position: `cVec camera = CamWork()->m_Pos;` (whole, `lqc2`) or `cVec camera; camera = CamWork()->m_Pos;` (x, y, z with a test for the same address). `cVec d = a - b;` as a variable of its own, then
  `m_StartPos + d * rate`; in one expression the places on the stack differ. `cVec next = pos; setWorldTranslation(next);` for one more copy.
- `tagEFF_PARAM param;` has a constructor (0x60 to 0x74 on the stack: 1.0f, -1, 255, zeros). `ESP_COLOR` (four `f32`, aligned to 4: `ldl` / `ldr`) is the colour in it and in `espBase` at 0x188; alpha is 0x194, `Trans` often
  makes it smaller, calls `espBase::Trans()` and puts it back.
- `func_002D9F68(this, text, ...)` is `printEffErr` (`dbEffErr.h`). `ChkLine` is in `cCollisionScroll.h`.
- `cParts::getWorldTranslation()` (`cParts.h`) is the place of a part; written out, the places on the stack differ. An inline function of the class in the text behind its type function that is not put into its
  only caller: declared `inline` in the class, body at the end of the .cpp (`esp30::getHalfWay`).
- A parameter with a usual value, `m_pEst` loaded again for each: `if (param == 0.0f) { m_X = usual; } else { m_X = param; }`, all of them in the same form (`esp38::setup`). `s8 range = m_ParamB[1]; irand() % range` keeps the `s8`.
- `tagEFF_PARAM::m_pTarget`, `m_TargetPartsNo`, `m_TargetPos`: the object and the place on it that 29 flies to.
- `m_pControl` (0x120, `ESP_CONTROL`): the fade at the end of `update` or in `Trans` is `getFadeRate()` (`espWork.h`), its test `isControlled()`; 0x307118 (`ESP_CONTROL::isValid`) is called in 0x2e1a08, 0x2e6868, 0x2eaf70, 0x2ec398,
  0x2edf70, 0x2f02b8, 0x2f2250, 0x2f34b0, 0x2fec38: look for the same two inlines there.
- `EspModel` (0x741dc8, `cEspModel` in `espSys.h`, name guessed): models and motions of the effects ("EMD" files). 0x2e63c0 and 0x2f1b60 use `getModel` like `esp25::createModel`, 0x2f1d58 sets the blending like `esp25::setup`.
- The number of the blending is `m_BlendId` (0x247), the values are `SCE_GS_SET_ALPHA` (`libgraph.h`). Four stores in a row whose loads come in another order: move the store of the fifth value in front of them (`esp05::setup`).
- `f32 frame = last * m_MotionPos;` before the call, not in its arguments (`esp25::update`): else the pointers are loaded in another order.
- Drawing packets: `process/leads/packets.md` (the head of `espStrip` is read there, not written). Next by size: `esp19` (2,404), `esp32` (2,416), `esp31` (2,816).
- What they are: 5 a light of the room (`LIGHT_DATA_TBL`, `worldLight.h`), 16 makes other effects, 21 draws itself several times (circle, line), 24 shakes the camera, 25 a model (`cObjTestSet`), 26 lies on the ground, 29 flies to a part of another object, 30 between two parts, 33 far distance, 35 box around the
  camera, 38 shadow below a part.
- `lbu 0x11D; andi 1` (bit 8 of `m_Flag`): `isFlag(FLAG_NO_SPEED_RATE)`, an inline `bool`; with the test of `FLAG2_OWN_SPEED` and of `Sys` it is `scaleSpeed(speed)` (`espWork.h`), also in 0x2fd078, 0x2fd530, 0x2fd610.
- Strips: `espStrip::createBuffer(pParam, m_PointNum)` is slot 17, called with the class name; test of the object and of its part in one `if (!a || !b) return 0;` (`esp32::setup`). 0x2f71a0 (`esp36`) is a copy of `getOffsetTranslation` of `esp32.cpp`.
- Whole: `esp20` (a model whose picture moves over it; `esp04` has 0x2e63c0 like `esp20::createModel`). `esp36` = `esp32` with a colour for each corner; `esp01` = the usual flat picture, all but `draw`.
- **The picture of an effect**: `esp22::drawOne` (0x2f34b0) matches and is the pattern for 0x2f02b8 (`esp18`), 0x2e9d48 (`esp07`), 0x2eaf70 (`esp08`); `process/parked/esp01/draw__5esp01.cpp` (99.2%) has the same head.
  Head: fade by `m_NearFade` / `m_FarFade` / `m_FadeWidth` with two variables `start` and `end` for both tests, `m_FadeWidth` read from the member each time, `fpuAbs` (`fpu.h`).
  Packet, two ways that must not be mixed in one function: `esp01` uses `putPacketReg(p, value, no)`, `putPacketSt`, `putGifTag` (`packet.h`, they move `p` on); `esp22` writes `p[0] = ..; p[1] = ..; p += 2;`
  as statements, the GIF tag too (sign: the q of a corner is loaded twice for s and t). `u64 *pReg = (u64 *)Gp_alloc(n); .. PACKET_HEAD *pPacket = pReg` if the pointer is copied behind the test.
  `isFlagClear(m_Flag, 0x80000)` (`bit.h`) for ZBUF.
- `PACKET_REG` is aligned to 16: `sd 0xB0(base)` behind a call in place of `addiu base, 0xB0` in front of it.
- `esp02` (a picture) and `esp04` (a model) fall, lie or bounce and make another effect where they hit: complete. `EspSys.getEst()` (0x306030) gives a file of effect data.
  Found there: the length of a vector from the members, not from a copy (`lengthSq = m_Pos[0] * m_Pos[0] + ..`); `if (a) x = a; else x = 30;` keeps the later load of a flag word, `?:` does not;
  `rot.x = rot.y = rot.z = 0.0f` gives `mtc1 $zero` where `set(0, 0, 0)` gives `sw $zero`; `dot(cVec a, cVec b)` copies both vectors.
- Text on the picture is `src/moji.cpp`, curves are `src/ESLib.cpp` (both were in front of `esp01`). Signs: `.rodata` (`bad_alloc` and the names of the fonts, the matrix, the table of `esp01`), calls and subject; no proof.
- `esp07`, `esp08`, `esp18`: all but the drawing. The matrix of an effect on the screen (three arms: `checkFlag(FLAG_CAMERA_ROT) && checkFlag(FLAG_KEEP_ROT) && checkFlag(FLAG_FACE_CAMERA)`, only `FLAG_KEEP_ROT`, neither) stands
  written out in `esp08::calcPoint`, which matches; the same text is in `esp08::draw`, `esp18::Trans`, `espBase::calcCorner` (0x2fe0d8). `checkFlag` because plain `m_Flag & a && m_Flag & b` becomes one test. The places on the
  stack show the order of the declarations: matrices first, `pos` where it is set. A place that is given to the vector unit without a constructor is `sceVu0FVECTOR`, `mtx.h` functions take it.
- `if (a) isOut = f(); else isOut = g(); if (isOut) return 0;` for two calls with one `bnez` behind them; four limits in one `if` with `||`, else the last one becomes `xori`.
- 0x2ff8a0 is `addOt` with five numbers, 0x2fdda8 `calcDepth`, 0x2fde60 `calcDepthOffset` (`espWork.h`).
- `s_FanOrder` {0, 1, 3, 2, 0} stands in `.data` (0x3c3b80 `esp07`, 0x3c3b98 `esp18`): not `const`.
- The pictures over the screen (`esp18::Trans` 90%, `esp08::draw` 99.2%, both parked): `int tcc = 1;` for the texture keeps the 1 in a saved register and moves the depth to the stack; `Sys.isType578()`; the pointer of the packet
  copied behind its test. Not carried over yet: `esp07::Trans` has the same text (`tcc`, `isType578()`, the pointer), try these first there.
- `m_Speed` (0x124) is the speed, `m_Accel` (0x134) is added to it; slots 11 to 15 of `espBase`: `stepPic`, `stepScale`, `stepRot`, `stepPos`, `stepSpeed`. `ESP_IS_SCALED` (`espWork.h`) is the condition "moves with the speed of the game", as text, not as a function.
- `createEsp<T>` of `espWork.cpp`: placement `new` with a test for 0 (`throw()` in `include/new`). A class whose constructor stands in it has none in its header. The same functions for the emitters: 0x304d48 to 0x304df0, called by 0x300458:
  `espEmitter.cpp` has the same pool loops as `espWork.cpp` (0x3005d8 to 0x300e30); copy them: `getEsp(i)` inline, `if (used && !kill && !old) { pointer; if (..) ..; }`, removed ones with the bits in the same order.
- `cEspVecPool` (`espSys.h`, 0x306d18 to 0x307060): read and declared, not written yet. `espSys::m_IsInArea` is set by `checkArea` (0x305c20).
- 0x2fa350 (`addFrameRate`) and 0x2fa3e0 belong to `effEvent`, see `process/leads/asm_conv/effEvent.cpp`.
- `espEmitter.cpp`: all but `PullEmitter` (57.9%, only constants that the game takes out of the loop) and `espBase::init` (99.75%), both in `process/parked/espEmitter/`; each head says what is stuck. `EST_DATA` is read as a whole there: `EST_EMITTER` (0x198) is the movement of the emitter. `if`s in a row, not `switch`, on `m_Axis`.
  Found there: the block that puts an emitter on its part stands written out in `Move`, `getMakeNum` and `init`; as an inline function the addresses of its matrices are made anew for each call. `cParts *p = pObj->getParts(no); pParts = p;` in the arm that calls it,
  `pParts = pObj` in the other one. `checkFlag(FLAG_END)` as a method: the constant lives one instruction longer and leaves the loop.
- The leftovers of the game behind `__tf7espBase` show inline setters of `espBase` that are not in its header yet: `m_PatCols` (`sb 0x245`), `m_PivotX`, `m_ScaleAdd`, `m_SpeedZ`, `m_RotSpeed`, `m_OwnerId`, eight or more that end with a store to `m_Flag`
  (`tools/deadstrip.py --notes`, `espWork: WRONG`). `init__7espBase...` probably calls them: write them first, then compare it again.
- `espFF` is a file of its own: the type names of `espEmitter` end its literals at 0x44fdf8.
- `espBase::init`: `espBase::m_Flag` is an `int` (proved by `li -0x1001`); the setters `setCameraRot(int on)`.. of `espBase` stand in the header.
  Still to do for the leftovers behind `__tf7espBase`: nine setters give `sw 0x11C`, seven inline tests `sltu`, one `slti` (`FLAG_CAMERA_ROT`); run `tools/deadstrip.py --notes` after a build and fit them.
- `espSys.cpp` is written; the open functions are in `process/parked/espSys/`, each head says what is stuck. Two `return 0` that the game does not join: `if (..) { .. } else { return 0; } return 1;` (`cEspModel::addFile`, `removeFile`).
- **`esp37::Trans` matches; use the same text for the corners in `esp03::Trans` and `espStrip`**: a block for each corner, `f32 u = s; ..st.s = u * g_EspCornerQ[0]; f32 v = t; ..st.t = v * g_EspCornerQ[0];`. The two marks of a block or of an inline
  function count for the `life` of the address of `g_EspCornerQ` (`loops.py`): below 7 it stays in the loop in both passes and joins the other corners, at 9 it goes out in the first pass; the game needs 7 or 8.
- `esp19` whole (parts of a light on the line through the middle of the picture; `checkEsp19Light` reads the depths back). `esp37` whole (a tube with eight sides between two places).
  Found there: a last packet written through `u64 *` with `putPacketReg` keeps its store in front of the load of `DISPLAY_W`; the test of a corner is `if (place[2] < 0) { flag } else { int x = ..; int y = ..; if (..) flag }`; `m_pPoint[i] *= rot` in place of
  `sceVu0ApplyMatrix`; two flags beside each other in one `||` are `bool`, not `u8`; `setPatNum(1)`. Try the first two on `Trans` of `espStrip` (their tests and ends are the same).
- `esp06` (glow: the small copy of the screen, blurred to the sides and up and down): all but `blur` (parked). A packet written with `*p++` in the text: macros, not inline functions (`p` by reference changes the first pass:
  84% for 56%). `p` that has an address on the stack shows the text: `*p = v; p++;` loads `p` again after each store, `*p++ = v` does not. The pointer to the quad is one variable of the function for all quads. `(x - DisplayW() / 2) * 16` in an
  inline function, else the constants are joined. Next to it: `cOm46`, `cOm47`, `cCollisionScroll` have the same quad (`A26A`).
- `esp03` (a layer around an arm: two tubes with eight sides, a ball at each joint; the family of `esp37`): all but `setup` (99.02%, three registers at the top), which is written out completely in
  `process/parked/esp03/`, its head says what is stuck. Found there: `cVec start; cVec end;`, not an array; a pointer from `getParts()` that is copied once more before its translation is read; a number in `.rodata` behind an array
  (6 at 0x44e2ec) = a local set in front of the loops that is only used as `(f32)div` inside them; `f32 y0;` declared in front of the first division puts it before the divisor on the stack.
- For `Trans` of `espStrip`, found in `esp03::Trans` (66 to 94% with them): a variable that lies on the stack and is only written in one loop is one variable for both loops; an index that the game multiplies in each pass
  (`madd`) is a local set at the top of the body (`u32 p = j * 6 + first;`); `do { } while (0)` around the two TEX0 lines ends a part of the schedule there. Each `getParts()` with its `getWorldTranslation()` written out in both arms.
- **`espStrip::Trans` and `TransSmooth` match.** What gave the last part: the test whether a corner is off the picture is two tests,
  `if (x < .. || x > ..) { outFlag |= 1; } else if (y < .. || y > ..) { outFlag |= 1; }` (more uses of outFlag, gone at the end; `esp03::Trans` 94.1 to 99.7% with it), and the alpha of `espBase::TransEsp`:
  `if (m_pObj) { if (!isFlag(FLAG_OWN_ALPHA)) { if (no clip out) .. else .. } else { a *= rate; } } else { a *= rate; }`, the last arm written twice. `TransSmooth` has no test of the model there.
- `esp37`: `.rodata` 0x10 bytes short with everything matched = `#include <new>` first.
- **`espWork.cpp`**: open is `stepColor` (96.5%); macros for `addScreenCopy` in `espPacket.h`, which `esp06.cpp` uses too
  (complete text in `process/parked/espWork/`; the three wrong leftovers are not begun).
- **For the drawing functions of `esp18`, `esp08`, `esp07`, `esp01`** (found in `calcCorner` and `draw`, not carried over yet): `m_Flag` loaded again behind the turning of the pivots = the turning is an inline function;
  1.0f and 0.0f in saved registers during a loop = the argument of an inline function or a local; alpha: `if (m_pObj) { if (!isFlag(FLAG_OWN_ALPHA)) { .. } else { color.a *= rate; } } else { color.a *= rate; }`.
  **The end is solved** (`espBase::draw`, `esp01::draw`, `esp08::draw` match): `nextGifTag(p, tag)` (closes the tag before it and writes the next one, one helper) and `putGsReg(p, number, value)` (`espWork.h`):
  the number as a parameter before the value puts its `li` in front of the value's. `esp37::Trans` needs the other order (`putPacketReg(p, value, number)`). Sign: `li 0x4E` before or behind the `lui 0x3A00` of ZBUF.
- The test of a place on the screen in all four functions of `espWork.cpp`: `if (z < 0) return -1; int x = place[0]; int y = place[1]; if (x < 0xA0 || x > 0xFF60) return -1; if (y ..) return -1;`: x and y are read before the
  first test (`lw` in the slot of its branch). Try the same in the other pictures (`esp07`, `esp08`, `esp18`, `esp31`).
- `MtxApply(point, mtx.m, origin)` (`mtx.h`) in place of `sceVu0ApplyMatrix`: the address on the stack is made again further below (`calcDepthOffset`: 91% -> match).
- `addOt(z, packet, unknown, copy, unknown2)`: with `copy` 1 or 2 the picture so far is copied (`addScreenCopy`).
- **`esp18::Trans` matches.** The places of a texture: `m_Zoom + (f32)(gsToPixel(corner[0][0]) + DISPLAY_W / 2) / DISPLAY_WF ..` with `gsToPixel(x)` = `(x >> 4) - 0x800` as an inline function (91 -> 99.5%); written out, the two constants are joined.
  `TEX0`: `int tcc = 1; int th = 9;` in front of the packet, `th` used in the first arm, `tcc` in the second one: decides which constants of the register are joined.
- `calcGs(pos, half)` with `DISPLAY_H / 2` as the argument (`addScreenCopy`) loads the constant behind the address of `DISPLAY_H`; `calcGsY(y)` with the division inside (`esp06`) in front of it.
- Next in this group: `esp07::Trans` (84.7%, one cause, in the head of its draft), then `espBase::init` and `calcCorner` (not touched since `nextGifTag` and `gsToPixel` were found), `esp31`, `esp06::blur`, `esp36`, `esp21`, `espSys`.
  `esp06::blur` needs `calcGsX` / `calcGsY` as they are: `calcGs(pos, half)` makes it and `drawGlow` worse.
- **31 December 2026, stopped by the user.** `espBase::detach` matches (`MtxInvertRigid`, an inline of `mtx.h`: with it the address of the matrix is made again behind the call). `calcCorner` and `TransEsp` match too;
  `stepColor` 96.5% there with it.
  `espBase::init`: also excluded `const` for min and max, a pointer to the two, `switch` on `m_TransType`, one pair of variables for all arms. Not begun with the option: `esp31`, `esp36`, `esp21`, `espSys`, `esp07::Trans`, `esp06::blur`.
- **31 December 2026, with the option:** `esp03::Trans` matches: `DISPLAY_W` in the value of FRAME read through `DisplayW()` (`display.h`), `data` before `addr`, no `do { } while (0)`. Sign: the `lui` of `DISPLAY_W` stands two or three
  places in front of its `lw`, with the number of the register between them. Try `DisplayW()` / `DisplayH()` wherever only the lines of a FRAME or XYZ are in another order.
  `esp07::Trans` 98.48%, `esp06::blur` 91.74%, `esp03::setup` 99.02% (99.63% with another order): the heads of the drafts say what is measured. `esp06::blur`: the order of the first statements of `PUT_QUAD` decides.
  A constant that lies in two registers (one out of the loop, one not) = a border between its two uses that is gone later: a test the compiler can answer, with `else`.
  Not touched in this round: `espBase::init`, `stepColor`.
- **31 December 2026, later:** whole now: `espStrip`, `esp21`, `esp36`; `esp31` but `setup` (matches with `itof`, `process/leads/asm_itof_esp31.md`), `espSys` but `joinFree`. What gave them:
  `VecScale(pull.v, way.v, q)` / `MtxApply(place.v, mtx.m, radius.v)` of `mtx.h` (arrays by reference) in place of `sceVu0...`: the address on the stack is made anew for the call and not kept in a saved register over the loop;
  `checkFlag(FLAG_FLIP_S)` for the first of two tests and plain `m_Flag & FLAG_FLIP_T` for the second one: the constant keeps its own register;
  a table of places as plain `int *`: `pTable[no] ? pTable[no] + (int)pTable : 0`; `if ((!p && !a) || (p && p->a == a)) { body }` in place of two `continue`.
- **31 December 2026, `espBase::init` and `stepColor` match; `espEmitter.cpp` is whole.** `init`: `frand(min, max, seed)`, the seed is the last parameter (our name had it first): the address of the seed is then set behind `$f12` and `$f13`.
  `stepColor`: `m_PatNum` is read through a getter that returns `s16` everywhere (`getPatNum()`): `lh; sll 16; sra 16` is the sign of such a getter.
  `espWork.cpp`: every function matches, `INCLUDE_DATA` is left for `.bss` only: the game has `s_Center`, `s_Origin`, `s_Place`, `s_Corner` in front of `g_pEspGifTag` and `g_EspCornerQ`; ours has these two first, because their `extern` stands in `espWork.h`.
  To do: the statics in front of all globals (is that `extern` in another header?), then `int g_iObjCnt = 0; int g_EspMaxZ = 1000000;`. The leftovers of the setters of `espBase` still differ (`isFlag` tests with a constant of their own, `deadstrip.py --notes`).
- **`esp03` is whole** (31 December 2026): two variables at the top of `setup`, `layerNum` and `sideNum`, both `BALL_DIV_NUM`, one for the loop over the layers and one for the loop around. How it was found: next entry of `process/idioms/regs.md`.
- **`esp07` is whole** (31 December 2026). What gave `Trans`: `DisplayW()` / `DisplayH()` everywhere but in the first loop (a load that waits for the stores in front of it: a constant is made in its place); the two registers for 1.0f = a test
  whose answer is known and that has an `else` between the uses (`if (rate > 1) .. else if (rate < 0) ..`); two places on the stack exchanged = `i` needs a higher number: five or more variables declared in front of the loop (`gcse.py` prints the hash).
- **`esp06` is whole** (31 December 2026), `blur` with a FAKE mark: its loops need 153 to 155 instructions when the loop pass runs the second time (`loops.py`), so that only the VIF code goes out of them. Counted: `int x1 = GLOW_W; x1 += x0; x1--;` 2 more,
  `u0 = x0; u0 = -u0;` 1 more, a colour given as f32 1 more. A natural form with 5 more in the first loop and 2 to 4 more in the second one (probably the same in both) would replace it. The coordinates that do not change are variables of the loop too: `a | b` with its operands
  exchanged = one of them was known as a number too early. A constant in the same scratch register as another one that went out of the loop is no proof that it went out itself.
- **`espSys` is whole** (31 December 2026): `joinFree` puts the start back too: `p->set(p->m_pVec, p->m_Num + pNext->m_Num)`. Next entry of `process/idioms/regs.md`.
  The word `27bd0090` behind `releaseSlot` is what `dispSlot` gives (a loop with `pSlot++` and `y++`): the removed function is right. `94420010 27bd0010 c4400014` behind `joinFree`: small getters (`m_pUsed[no]->m_Num`), not written.
- **`esp06` is whole without a mark** (31 December 2026). What `blur` needed: `int w = GLOW_W; int h = GLOW_H;` at the top (a number in a local that is put in only by the first pass over the whole function keeps `x0 + w - 1` as two
  instructions while the loop is counted), `u32 red = (u8)(r);` in the macro for each colour (1 instruction more for two of the three, gone later). Count with `loops.py` until both loops have the same number too few: the cause is then in the macro.
- `esp07::Trans`: two FAKE marks left. Excluded: the limit as `clamp`, `min` / `max`, `if` / `if`; the corners as an inline function that returns 1; `center` through inline functions; all orders of the five lines; `int tcc = 1` anywhere; `int z = 1` with the
  tests of the sisters (`if (z < 0) .. else if (z < 1) ..` gives the two registers too, not the order of 1 and 0xFFF00).
