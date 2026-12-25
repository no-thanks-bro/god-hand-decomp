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
- What they are: 16 makes other effects, 21 draws itself several times (circle, line), 24 shakes the camera, 26 lies on the ground, 29 flies to a part of another object, 30 between two parts, 33 far distance, 35 box around the
  camera, 38 shadow below a part.
