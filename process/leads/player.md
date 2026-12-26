# The player files: `cPlBase`, `pl01`, `pl03`, `pl00`

- `pl01` (id 0x101): the hair, `emCloth` with four data sets by the costume (0/1, 2/3, 4/5, 6/7). `Sys.m_pHair`, `pl00` +0x68C. Done.
- `pl03` (id 0x103): the figure he changes into for 300 frames, `g_EmManage.m_pPl03`; hidden it follows him, active he follows it.
- `pl00::changePl03` (0x12c540), `setVib` (0x12c348), `addDamage` (0x12c0f8): declared, not written. 0x11a660 (state 70 of R0_move) is the state in which he changes.
- The state in all of them: `m_Rno0` to `m_Rno3`, set by the inline `setRno(this, a, b, c, d)` of `cPlBase.h`; in `pl03::change` by plain stores, 0, 2 and 3 first, then the members, m_Rno1 among them.
  Tables of member pointers: `static void (pl03::*R0Table[])() = { ... &pl03::R0_scenario }`, called `(this->*R0Table[m_Rno0])()`; index 4 is the virtual `R0_scenario`. In `pl00` the table is 0x3bd0b8.
- Flag words that the game loads with `lw`, not `lwu`, and tests twice: an `int` member with `flagTest(m, NO)`, set by `|= 1 << NO`, `&= ~(1 << NO)` (`li -2`). `pl00::m_PlFlag` (0x15F4) shows the same `lw`: try `int` there.
- Motions: `m_pData[no] + (u32)m_pData`, two after each other (motion, sequence), `SetMotion(this, DATA(3), DATA(4), blend, 0.0f, 0, 0)`.
- States that end: `if (moveMotion(this)) setRno(this, 0, 0, 0, 0); addNullSpeed_Rotation(1.0f); addNullSpeed(1.0f);`.
- A variable that the game sets in front of `switch (m_Rno2)` is declared with its value at the top of the function.

## `pl00`, read from `Move` (0x108ab0) and its neighbours, not written yet

- Input (names in `pl00.h`): 0x604 to 0x620 the two sticks (`Sys.m_Key`, direction by `capVu0Atan2(-x, y)`, power is the square, pushed over 100), 0x621 to 0x626 the buttons (a press counts for 3 frames),
  0x627, 0x628: the left stick pushed forward twice within 10 frames.
- 0x5D8: a number, 4 = another speed (0x15F0 is 0.7f, else 0.88f). 0x5F4 is set to 0 when 0x5F8 has run down. 0x5FC: frames, at the end the effects with 5 are removed (`KillEffect`). 0x600: 1.0f to 2.4f by the stage.
- 0x678: his `cDamageTake`; its shapes are off while 0x1603 is not 0.
- 0x690: the nearest enemy (0x291010 of `g_EmManage`, first in front of him, then all around). 0x694: a `cEm00`.
- 0x6A8 `m_pPaper` (named hair before): `cSaveManager` keeps it as `isPaper`. The hair is 0x68C.
- 0x648, 0x1600 to 0x1603, 0x1616, 0x1618, 0x15D0: counters that run down by one in a frame. 0x15F8, 0x15FC: the game's own words are `CamDir` and `JoyDir`.
- 0x15F4 bits: 0x1000 the other figure is there (no walls), 0x2000 no walls, 0x80 no ground (a jump), 0x40000 one more bit in 0x258; every frame only 0xFE000076 stays.
- 0x1604 is taken from the speed of the fall 0x1608 while that is not 0. 0x630: the place before the last one.
- The constructor and `Initialize` are written: five `cDamageGive` with one shape each (`m_DmgGive`), the meshes of the hands (`m_pMeshGodHand`, `m_pMeshGodArm`, `m_pMeshHandR`, `m_pMeshHandL`).

## `pl00`, the states: how to write one

- `tools/dk.sh python3 process/tools/em_draft.py --class pl00 0x111750 ...` writes `scratch/d/111750.c`, for the small states often the final text (`func_00111010`, `R1_godLevel` matched as they came). The first run takes
  about 5 s for each, then m2c's text is kept in `scratch/d/*.raw`: change the tool, run it again (delete the .raw after a rename). `m_pData[n] + (u32)m_pData` is `DATA(n)`.
  Compile many at once with `try.py src/pl00.cpp -f func_00111750__4pl00 --variants FILE`, six at a time by `xargs -P 6` in one container call.
- By hand after the tool: `m_ComboCnt = 0; m_ComboNo = 0;`, then `setAttack1/2`; `field_0x3ac |= 0x800; field_0x674 = 0.05f;` in this order; `if (checkCommand(1)) { ...; return; }` in front of these two.
- Tables: `m_Rno0` -> `R0Table` (0 move, 1 damage, 2 die, 4 event, 5 sub screen, 6 cannon game); `m_Rno1` -> `R1MoveTable` (71), `R1DamageTable` (38), `R1DieTable` (2). The numbers stand behind the names in `pl00.h`.
- States known by who sets them: 51 `setJump`, 52 `setIgnition`, 53 `lookCliff`, 54 `setPyramidIn`, 69 `setEventWait`, 56 to 67 and the damage states 8 to 37 `setCatched` (an enemy holds him, `m_pCatchEm`).
  26 to 43: the blows of the god reel (`CoreSave.useGodItem()` with the first hit, `setGodHandEffect`, slower time by `g_EmManage.SetSpeedRate(0.1f)`).
- Helpers: `clearTarget`, `turnTarget(speed)`, `setPartsCam`, `clearMotionCam`, `setGodHandEffect` / `endGodHandEffect`, `setAttack1/2(damage, part, type, seBlk, seNo)` with `moveAttack` (0x10a438, `part` is its switch, 40 shapes, as in `cEm00`),
  `isAttackHit(any)`, `checkCommand(a)` (0x123938, 1 = a new action has begun), `setNextCombo`, `setSkill(no, a)` (0x1269e0), `stopAttackSe()`, `clearActionButton`, `dropWeapon`, `dropThrowObj`, `damageWeapon`, `setCatchPos(em, ofs, mode, angY)`.
- Bits that need this form: `and; sltu $zero` = `bool ret = false; if (m_PlFlag & BIT) ret = true; return ret;`; `lbu` of one byte of the word = `if (m_PlFlag & BIT) return 1; return 0;`.
- 0x125048: the roulette of the god reel; it is the biggest one left beside `setSkill`, `moveAttack`, `Move`, `checkCommand`. Written as whole: the constructor to `Initialize` and the small ones; see the `INCLUDE_ASM` lines for the rest.
- `em_draft.py --class pl00` now writes most of a state as it stands: names, `DATA()`, `cVec(..)` for `setCatchPos`, the struggle group (0x1179C8 to 0x119BF0, done but 0x1191A0, 98%, parked), `cEm00 *em = m_pCatchEm;` at the top.
  By hand: in the states with `em` the first statements are `m_ModelFlag |= ..; m_MutekiTime = ..;` in this order when the prologue differs; vectors that the game clears at the top of the function are declared there.
- `keepHp(1)` where the constant 1 stands in front of the test of `m_Hp` and is used by the switch behind it (attacks), the plain `if (m_Hp <= 0) m_Hp = 1;` elsewhere (0x10C930, 0x10CB10).
- The start of an attack: `m_WorkF[0] = 1.0f; m_WorkF[1] = 0.0f; m_WorkI[0] = 1; m_WorkI[1] = 0; m_WorkI[2] = 1; m_WorkVec[0].z = 0.0f; m_StateTimer = 50; (field_0x1603) m_Rno2++;`.
- `lui; lwc1` of 0x3BD468 to 0x3BD4A0: `MoveParam`, members of one constant structure (a plain `const f32` becomes an immediate).
- A chosen sequence with a fixed motion: both are set in both arms.
- 0x1158E8 and `R1_jump` (0x115C00) are parked at 99%: the order of two `addu`; one cause for both.
- The struggle by hand after the draft: the pressed buttons are the first arm of the `if`; `case 0:` with its own body beside `default:` in the switch of `wait`; `default: case 0:` in that of the speed; in the last cases `*m_pPos += field_0x550` is his own.
- A switch that becomes a table although its cases are alike: each case has its own body (0x112CB8).
- Next: 0x10C300, 0x10C5A8, 0x10BE18, 0x10CD38, then 0x114E28 to 0x115310.
  A switch by `getCostumeNo()` has all eight cases: `default: case 0: case 2: case 4: case 6:` and `case 1: case 3: case 5: case 7:`.
- Next: 0x1134C8 (its draft needs `func_0027A128` of a cEm3f, else done), 0x113CF8, 0x112A48, 0x114120, 0x114CB8 (45% as drafted: the draft lacks something at the head), then the group 0x118b68 (0x119750 is its best draft: `setCatchPos`, `m_pCatchEm->GetPlMotion`,
  `*m_pPos += ...` where the draft has M2C_ERROR). A switch by `getCostumeNo()` has all eight cases: `default: case 0: case 2: case 4: case 6:` and `case 1: case 3: case 5: case 7:`.

## `pl00`, the second half (0x11a060 to the end)

- All states of damage and death and the moves 67 to 70 are written (44 functions). `process/tools/em_draft.py` has `player()`: `setCatchPos`, `GetPlMotion`, `em->field_0x550`, `addDamage`, the end of the game,
  the order of the cases behind `irand()`. What is left by hand after it: a vector product, `goto`, `case 0:` beside `default:` in a switch over a member.
- `addDamage` returns an `int` (what is behind it uses `$v1`, not `$v0`).
- The head of a state: when only the order at the top differs, try `m_ModelFlag |= 0x10000; m_MutekiTime = 5.0f; m_PlFlag |= ...;` in the other orders, all in one `--variants` run (`R1_catched13`, 0x11a2c0).
- `cVec pos; pos.x = ; pos.y = ; pos.z = ;` one by one, not `set()`. `*m_pPos = mtx * ofs + pos;` has two places of 16 bytes more than `ofs *= mtx; *m_pPos = pos + ofs;`.
- `if (m_pThrowObj) { ... m_Rno3 = 3; }`: `motion` and `seq` first, then `m_Rno3`.
- Left: 0x123160 (his transparency by the camera), 0x123460 (heat gage, the light of the god hand), then `checkCommand` to the end. Their drafts come from `em_draft.py --class pl00`; these need more by hand.
