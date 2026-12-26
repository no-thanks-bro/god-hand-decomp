# slot_id, slot_reel: the parts that both slot machines share

- `slot_id` (0x1e7118): `SlotId` (numbers, texts, light; file "idslot") and `SlotStick`. `slot_reel` (0x1e7e18): `SlotReel1` of `Slot1`, `SlotReel2` of `Slot2`, both from `SlotReelBase`, the only name of the game.
- `SlotParts` (0x54, set to 0 as a whole) is the start of the stick and of the reels: object, step, timer (`countDown`).
- A reel has 21 pictures; 0x54 on their numbers, 9 = none is asked for. Its angle is `m_Rot.x`; one picture is 360 / 21 degrees.
- Both `Slot1` and `Slot2` make a `SlotId`; `Slot1` starts three `SlotReel1`, `Slot2` moves three `SlotReel2`. `SlotId` ends behind 0x67C (GUESS: 0x680 bytes).
- 180.0f / PI in degrees gives the constant of the game, 57.29578f does not.
- Near-copies at 0x1e2008 (9 functions): not begun.
