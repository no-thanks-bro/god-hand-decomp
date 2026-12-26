# Effects (`esp..`, `espEmitter..`, `espSys`): how they work

- `SetEffect` looks up a file of effect data by type and id; it begins with "EST\0", its count is at 4, from 0x10 on stand `EST_DATA` of 0x2F0 bytes. 0x3066d0 makes one emitter for each (0x300458 by `m_EmitterId`,
  0x303a30 fills it in). An emitter makes its effects with `PullEsp`, 0x300ef8 fills one in (6,296 bytes: most members of `espBase` can be read there), then slot 3 of the effect. 0 from slot 3: it is removed.
- Pool: 0x400 effects of 0x400 bytes at 0x61b7c0; three bit fields of 0x80 bytes: 0x71b7c0 used, 0x71b840 to be removed, 0x71b8c0 removed in the next frame.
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
- `esp02` and `esp04` are near-copies (an effect that falls, lies or bounces, and makes another one where it lands). `esp02`, read: `m_ParamI[0]` type 0 to 2 (0x2C4), `m_ParamI[1]` 0 to 3 what happens at the hit (0x2C8: 0 bounce,
  1 bounce and effect, 2 effect and end, 3 end), `m_ParamF[0]`, `[1]` times 0.1f (0x2B0 `cVec`: x along the ground, y up), `m_ParamB[0]` to `[7]` (0x2C0 to 0x2C3 type and id of the effect on the ground and on a wall, 0x2D5 to 0x2D7), 0x2CC flags
  (1 lies, 2 the height of the ground 0x2D0 is known, 4 vanishes when it lies). Functions: 0x2e28f0 hit the ground at a height (`f32`), 0x2e2c50 look for the ground once, 0x2e2d40 in each frame, 0x2e2e00 also walls (reflects `m_Speed`).
- Text on the picture is `src/moji.cpp`, curves are `src/ESLib.cpp` (both were in front of `esp01`). Signs: `.rodata` (`bad_alloc` and the names of the fonts, the matrix, the table of `esp01`), calls and subject; no proof.
- `esp07`, `esp08`, `esp18`: all but the drawing. The matrix of an effect on the screen (three arms: `checkFlag(FLAG_CAMERA_ROT) && checkFlag(FLAG_KEEP_ROT) && checkFlag(FLAG_FACE_CAMERA)`, only `FLAG_KEEP_ROT`, neither) stands
  written out in `esp08::calcPoint`, which matches; the same text is in `esp08::draw`, `esp18::Trans`, `espBase::calcCorner` (0x2fe0d8). `checkFlag` because plain `m_Flag & a && m_Flag & b` becomes one test. The places on the
  stack show the order of the declarations: matrices first, `pos` where it is set. A place that is given to the vector unit without a constructor is `sceVu0FVECTOR`, `mtx.h` functions take it.
- `if (a) isOut = f(); else isOut = g(); if (isOut) return 0;` for two calls with one `bnez` behind them; four limits in one `if` with `||`, else the last one becomes `xori`.
- 0x2ff8a0 is `addOt` with five numbers, 0x2fdda8 `calcDepth`, 0x2fde60 `calcDepthOffset` (`espWork.h`); none of the three is written yet.
- `s_FanOrder` {0, 1, 3, 2, 0} stands in `.data` (0x3c3b80 `esp07`, 0x3c3b98 `esp18`): not `const`.
