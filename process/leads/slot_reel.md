# slot_id, slot_reel: the parts that both slot machines share

- `slot_id` (0x1e7118): `SlotId` (numbers, texts, light; file "idslot") and `SlotStick`. `slot_reel` (0x1e7e18): `SlotReel1` of `Slot1`, `SlotReel2` of `Slot2`, both from `SlotReelBase`, the only name of the game.
- `SlotParts` (0x54, set to 0 as a whole) is the start of the stick and of the reels: object, step, timer (`countDown`).
- A reel has 21 pictures; 0x54 on their numbers, 9 = none is asked for. Its angle is `m_Rot.x`; one picture is 360 / 21 degrees.
- Both `Slot1` and `Slot2` make a `SlotId`; `Slot1` starts three `SlotReel1`, `Slot2` moves three `SlotReel2`. `SlotId` ends behind 0x67C (GUESS: 0x680 bytes).
- 180.0f / PI in degrees gives the constant of the game, 57.29578f does not.
- `Slot1` (0x1dfb98): 44 of 47 functions; parked: `mainTask`, `moveStart`, `moveRot`. `Slot2` (0x1e4730 to 0x1e7118, 10 KB) is the same machine with fewer lights and not begun: copy `Slot1.h` and `Slot1.cpp`, take away, compare;
  its step tables lie behind that of `Slot1` (0x3be140 on), its prizes at 0x1e5d08, 0x1e5f30, 0x1e6270, 0x1e6498 are like `movePrize777` and `movePrizeTreasure`.
- The pictures have the names of the test menu of `Slot1` (777, TREASURE_BOX, BAR, BELZE, SHANNON, ELVIS, LITTLE_ZAKO); 6 and 7 start and end the chance.
- A light that blinks: `u16 blink = ~m_X & BLINK_DISP; blink |= BLINK_MOVE; m_X = blink;` (in one expression: another constant).
- `COL` is a union with a `u32` and has no constructor, not even an empty one: otherwise it goes over the stack.
