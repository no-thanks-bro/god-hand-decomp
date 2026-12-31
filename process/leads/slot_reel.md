# slot_id, slot_reel: the parts that both slot machines share

- `slot_id` (0x1e7118): `SlotId` (numbers, texts, light; file "idslot") and `SlotStick`. `slot_reel` (0x1e7e18): `SlotReel1` of `Slot1`, `SlotReel2` of `Slot2`, both from `SlotReelBase`, the only name of the game.
- `SlotParts` (0x54, set to 0 as a whole) is the start of the stick and of the reels: object, step, timer (`countDown`).
- A reel has 21 pictures; 0x54 on their numbers, 9 = none is asked for. Its angle is `m_Rot.x`; one picture is 360 / 21 degrees.
- Both `Slot1` and `Slot2` make a `SlotId`; `Slot1` starts three `SlotReel1`, `Slot2` moves three `SlotReel2`. `SlotId` ends behind 0x67C (GUESS: 0x680 bytes).
- 180.0f / PI in degrees gives the constant of the game, 57.29578f does not.
- `Slot1` (0x1dfb98): 46 of 47 functions. `Slot2` (0x1e4730) is whole.
- `Slot2` draws the picture and the line itself; its `m_Line` counts the middle row first, `Slot1` the upper one. Its texts depend on `m_Language` and on the room (r005, r006).
- The pictures have the names of the test menu of `Slot1` (777, TREASURE_BOX, BAR, BELZE, SHANNON, ELVIS, LITTLE_ZAKO); 6 and 7 start and end the chance.
- A light that blinks: `u16 blink = ~m_X & BLINK_DISP; blink |= BLINK_MOVE; m_X = blink;` (in one expression: another constant).
- `COL` is a union with a `u32` and has no constructor, not even an empty one: otherwise it goes over the stack.
- `SlotReelBase *reel = &m_Reel[1]; if (bitTest(m_Reel[1].m_Flag, ...)) { reel->setStep(...); }`: the address is made in front of the test, the flag is read through `this`.
- A `while` whose test is not doubled in front of the loop and whose addresses are made anew in it: the condition had two parts (`while (!a && !a)`, 0x1dfde0 and 0x1e4970).
- `slot_reel` is whole, `Slot1` but for `moveStart` (matches as parked with `-mvu0-use-vf0-vf15`).
- Not touched on 31 December 2026: `offSunglass` of `cEm00`, `esp03::setup` and `esp03::Trans`, whose drafts need `cVram.h` and `EspHeap` again.
- Measured with `-mvu0-use-vf0-vf15`, no other text: `esp03::setup` 99.02% (without its FAKE), `esp03::Trans` 94.09%, `pl00::kickBomb` 97.37%, 0x249960 94.05%: the option does not solve these four. 0x268dc8 does not compile with today's headers (`isRightHandFree`).
- 31 December 2026, second look, all with `-mvu0-use-vf0-vf15`, texts unchanged: `dispHands` compiles again, 98.55% (one `movz` missing at 0xA50, the 1 sits in `$a3`, needs `$a2`); `pl00::kickBomb` 97.37%; `clearVram` 95.31%;
  `loadModule` 95.49%; `InitPacket` 95.01%: the option changes none of them. `main`, `drawScaledPicture`, `Trans` and `createScroll` did not compile as variants (an `enum` of the file twice, headers missing): no number.
  Not begun: 0x30e660 (`bg_mode`), new forms for `kickBomb`, 0x268dc8, `esp03::Trans` and the four of `main`.
- `cEm00::R1_arenaStand` and `pl00::checkPlCamera` match with a store without effect (FAKE, `process/idioms/referent.md`).
