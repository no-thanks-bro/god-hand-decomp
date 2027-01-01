# Quaternion (0x157568 to 0x15a3e4)

- Two files, probably: the motions (0x157568 to 0x159fc3) and the class Quaternion (0x159fc8 on, its rest is at the head of `Quaternion_2`). The packets `Gp_...` of `Quaternion_2` would then be a third one. Not tested.
- All 25 functions match, and the file is whole. `getMotionCurve` rounds up with `fpuCeil` (`asm_ceil.md`).
- The functions of the table `MotionTrackFunc` (0x3bd910, seven entries, .data of this file) and all helpers are `static` in the end; they stand without it as long as their users are assembly (table `ours`, not `static`).
- The motion members of `cObjBase` have their names (31 December): `m_MotionPos`, `m_MotionRot`, `m_MotionScale` with `Old` and `Diff`, `m_pMotionData`, `m_pSeq`, `m_MotionFrame`, `m_MotionMode` (`MOTION_...`), `m_SeqFlag` (was 0x3AC), `m_SeqSpeed`; an older text is brought up with `tools/members.py --rename -f process/notes/cObjBase_names.txt --done`.
- `swap` in `initMotionCurves`: `int swap = 0; if (a && b) { swap = isFlagClear(flag, bit); } if (swap)` where `a && b && !(flag & bit)` gives 88%.
- The product of two quaternions and `Conjugate()` give their four results to the constructor, and the class has a copy constructor of its own that copies number by number
  (`Quaternion::Rotate` matches with them): try `R0_wait` of cOl0c, cOl1c, cOl30, cOm57 with that, the inverse too.
  First try in cOl0c: 73.14% (from 70.5%) with `parent.Inverse(); Quaternion local = parent * rot; MtxMulRotQuaternion(.., local);`, the inverse as four single statements; no other form of the inverse is better. Still open: y, z, w of the inverse are loaded again.
- `process/tools/vasm.py FUNC` prints a function with the vector instructions as one operation each: 10 of 12 functions of `obb` were written straight from it.
- `Quaternion_2`: 0x4a6e10 is its `.bss`: the two buffers of packets and the next free place. Done: the four packets without a texture (line, poly3, poly4, polyG4) and three of the six functions that write
  the transfer of a texture into a packet. Open: `setTransImage` (parked) and, not begun, `Gp_draw_polyFT4`, `Gp_draw_fan`, the three `Gp_draw_sprite..`.
  What brought the first four, and is in the open five too: the points are a class with `operator int *` (`cIVec`), not `int[4]`; the loops are written out in each function, no inline function;
  in the loop over places in the picture `p` goes down in a statement of its own (`*p` then `p--`), in the other one `*p--`; one `p` for both arms; colour, its register and the registers of a point are
  plain assignments (`pPacket->rgbaq.data = ..; pPacket->rgbaq.addr = ..;`), `f32 q = 1.0f;` once; the place in the list is written out in front of the first point (`getOtNo` as an inline function only in poly3), and `!(num & 1)` is written each time.
  The packet of polyFT4: `GP_TEX_PACKET` (0x160), PACKET_HEAD (0x11 quadwords, tag SCE_GIF_SET_TAG(6, 0, 0, 0, PACKED, 1)), texFlush 0x180, alpha 0x190, test 0x1A0, clamp 0x1B0, tex0 0x1C0, tex1 0x1D0 (0x60), gif 0x1E0,
  rgbaq 0x1F0, four times st and xyz from 0x200, PACKET_TAG end 0x280 (DMA_TAG_END, VIF1_FLUSH), `OtManager.add(otType, no, pPacket, &pPacket->end)`. A switch over getTexFileKind(tex) (kind of the file) calls
  `setTexTim2` (0), `setTexTim2Fast` (1), `setTexPack` (2; then TBP0 += texAddr, CBP = clutAddr, TCC = 1), 3 gives 0. The sprites have two points and end 0x240, the fan its number of points.
- An angle that is an argument beside the address of a global matrix goes into a local first, else the address is made in front of the call that gives the angle.
- `operator-` of Quaternion: the four results are the arguments of a constructor; `cVec = (const f32 *)quaternion` leaves w out.
- `R0_wait` of cOl0c, cOl1c, cOl30, cOm57: a product and an inverse built with that constructor give 69% too.
- `IK::setMotion` (0x152448), `isSeqData` (0x2c7f88), `unpackF16`, `unpackF16x4` (0x156508, 0x156550) are names of ours.
- `Gp_draw_polyFT4` is done; what brought it, and the others need too: head and end of the packet are written member by member
  (`pPacket->head.dma = ..`, no method: that keeps an address of its own), the other registers with `set()`; `case TEX_FILE_NONE: return NULL;` last; the new s and t of `CUT_END` are worked out both, then stored.
  In `spriteFT4` and `spriteTim2` a `no` stands that nobody reads. The types of the packets of the sprites and the fan are in `Quaternion_2.cpp` already.
- `cPlCamera` and `motion_math` are complete, but for `unpackF16`, `unpackF16x4`, `RoundFloat` (written in assembly, see `mtx.md`).
- The three `Gp_draw_sprite..` are done: the loop reads `pos[i - 1]`, with no pointer of its own (the compiler makes the same walking pointer, but sets it up behind the shifts of the colour, where a
  `p = &pos[1];` comes in front of them). `Gp_draw_fan` is parked again (95.96% with `-mvu0-use-vf0-vf15`): the form that matched was fitted to the old threshold.
- `MotionGetParam`: `motion` is declared inside `if (pMotion)`.
- `setTransClut` matches as a function with a result of 64 bits (FAKE); `setTransImage` too, but its caller `setTexTim2` then does not: see the head of the parked text. A file border in front of it (0x15e510) would explain both, but `.bss` speaks against it, next entry.
- **Border at 0x15e510: tried 1 January 2027, not made.** In the game `.bss` is `Corner` of `setKageQuad` (0x4a6dc0), its guard (0x4a6e00), `g_GpWork` (0x4a6e10), `g_pGpWork` (0x566e10). Only `Gp_reset` and `Gp_alloc` (0x15b0c0, 0x15b0f0)
  use the last two. With any border between them and `setKageQuad` (0x15ec60) the buffers come in front of `Corner`, because the `.bss` of all 102 files that have one stand in the order of their code. As one file, with
  `u8 g_GpWork[2][GP_WORK_SIZE] __attribute__((aligned(16)))`, all four lie exactly as in the game (wherever the two are defined in the text). Write them so when the file is whole; without the attribute they come 8 bytes too early.
  Left as a way out: the buffers are defined behind the border and not in the file of the only functions that use them. Nothing in the game shows that, so it would be a second guess on top of the first.
  Nothing else tells: cut there, both halves compile and match (26 of 26 in front, where all three functions are `void` for the callers; 6 of 6 behind, with the two results), `.rodata` fits as one or as two, no leftover stands near.
- `setTransImage`, 1 January 2027: the whole unit matches as one file (32 of 32, data too) with the `u64` form and a declaration `void setTransImage(..);` inside `setTexTim2`, none at the top: the compiler accepts
  a later definition with another result without a word. Not in `src/`: nothing in the game shows that line, and the form stays FAKE (result, `goto`, `mode`). Head of the parked text: what the dumps exclude for a void function.
- A local for the value in front of a sum (`f32 dist = sqrtf(..); f32 length = dist; .. length = x * dist + dist;`) turns the operands of `add.s` round (`bendTwoParts`).
- `min()` of `range.h` (arguments by reference) in place of `?:` keeps an address on the stack in a register of its own (`LengthPositionToGivenLine`).
- A value that is loaded again although it was just stored, and a `b` between two constants that would be one conditional: the whole piece stood in both arms of the `if` (`lookSubjective`).
- `x = condition ? f() : 0.0f` for a number of the motion (both arms in `$f0`, one store) and `if / else` for a number of a part; `isFlag(flag, 1 << no)` gives `lbu` of the byte of the bit and `andi 1`.
- A place that is worked out again behind a loop although the loop had it: the exit of the loop was `next = i; goto between;`. A copy in front of the jump keeps the compiler from following it, and it is gone at the end (`getTrackKeyFloat`).
- `Quaternion` has its four numbers also as `v[4]`: `v[i]` gives `addu this, i * 4`, `operator f32 *` the other order.
- An array inside a struct that is aligned to 16 (`MESH::VU_PACKET`): `m_Vu[frame].texMtx[0][0]` adds only `frame * size` to `this`, the rest stands in each store. Aligned to 4, the compiler adds the place to `this` first.
- `Quaternion_2`: `setTexPack` is done (each register copied by itself, its change right behind the copy). A transfer is written with macros (`GP_TRANS_TAG`, `_IMAGE`, `_FLUSH`, `_SET`): a method of `GP_TRANS` gives the palette's
  transfer an address of its own, the game counts from the packet. `setTransImage` is parked.
- A test of `Sys.m_FrameRate` whose two registers are exchanged: an inline function that takes the `f32` and returns it (`getFrameNum`).
- `hermiteTrack`: the factor of the speed at the start is a local; with it all three functions that use it match.
- 31 December, with `-mvu0-use-vf0-vf15`: `Gp_draw_fan` 97.83% (two registers exchanged), `Cloth::calcForce` matches as it is parked (land it when the option is on main). No change by the option: `readMotionCurveKeys` 94.16%,
  `getMotionCurve` 80.45%, `setTransImage`, `setTransClut`, `PathFinding::search` 93.81%, `KageDraw` 73.6%. Worse: `cModel::makePacketScr` 98.73 -> 75.00%, so its form is fitted to 64: take it back to the plain one.
  Not compared, the parked text does not compile as it stands: `drawText` (`s_Color`, `MOJI_MAX`), `selectLight` and `searchNearLine` (`FLT_MAX`), `searchNearPoint` and `MESH::setTexture` (a label twice), `ElectricTask` (`fpuFraction` twice).
- `readMotionCurveKeys`: `F32X4` is a `union` without constructors and the four numbers stand in braces, `F32X4 half = { { a, b, c, d } };` (see `idioms/regs.md`). `getTrackKey8` matches only with four plain statements and a copy, or with an
  inline function that returns the four; no text was found that fits both.
- Data: `.rodata` is "bad_alloc" (`<new>`), "mtb3" (`setMotionInfo`), `Next`, then { FLT_MAX, 0 } of `GetRange`, which stands for a removed function. A bare FLT_MAX would lie 4 bytes further in front:
  the pool of numbers is aligned to 4, only an array or struct to 8.
- **To add to `Quaternion_2.cpp` when `setTransImage` is in** (until then the build takes the data of the whole file from the game, so nothing is missing): in front of `Gp_reset`
  `u8 g_GpWork[2][GP_WORK_SIZE] __attribute__((aligned(16)));` and `u8 *g_pGpWork;` (`include/gp.h` declares both). They are the last two variables of the program without a definition.
