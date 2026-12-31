# The player files: `cPlBase`, `pl01`, `pl03`, `pl00`

- `pl01` (id 0x101): the hair, `emCloth` with four data sets by the costume (0/1, 2/3, 4/5, 6/7). `Sys.m_pHair`, `pl00` +0x68C. Done.
- `pl03` (id 0x103): the figure he changes into for 300 frames, `g_EmManage.m_pPl03`; hidden it follows him, active he follows it.
- `pl00::changePl03` (0x12c540), `setVib` (0x12c348), `addDamage` (0x12c0f8): declared, not written. 0x11a660 (state 70 of R0_move) is the state in which he changes.
- The state in all of them: `m_Rno0` to `m_Rno3`, set by the inline `setRno(this, a, b, c, d)` of `cObj.h`; in `pl03::change` by plain stores, 0, 2 and 3 first, then the members, m_Rno1 among them.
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

- `tools/dk.sh python3 process/tools/em_draft.py --class pl00 0x111750 ...` writes `scratch/d/111750.c`, for the small states often the final text (`R1_backAttack`, `R1_godLevel` matched as they came). The first run takes
  about 5 s for each, then m2c's text is kept in `scratch/d/*.raw`: change the tool, run it again (delete the .raw after a rename). `m_pData[n] + (u32)m_pData` is `DATA(n)`.
  Compile many at once with `try.py src/pl00.cpp -f R1_god04__4pl00 --variants FILE`, six at a time by `xargs -P 6` in one container call.
  Compile many at once with `try.py src/pl00.cpp -f R1_godHand28__4pl00 --variants FILE`, six at a time by `xargs -P 6` in one container call.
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
- 0x3BD468 to 0x3BD4A0 are plain `static f32` (`WalkRate`, `MoveTurnMax`, ...), not one structure and not `const`; `Move` writes 0x3BD470.
- A chosen sequence with a fixed motion: both are set in both arms.
- The struggle by hand after the draft: the pressed buttons are the first arm of the `if`; `case 0:` with its own body beside `default:` in the switch of `wait`; `default: case 0:` in that of the speed; in the last cases `*m_pPos += m_FramePosDiff` is his own.
- A switch that becomes a table although its cases are alike: each case has its own body (0x112CB8).
- A switch by `getCostumeNo()` has all eight cases: `default: case 0: case 2: case 4: case 6:` and `case 1: case 3: case 5: case 7:`.
- `return false` three times in front of the work in place of nested `if` (`ckSucked`); `default: break;` as the first case where the game has `beqz`, `b` for our `bnez`, `b` (`R1_combo`);
  an empty case more (`case 3: break;` in `R1_wait`, `case OBJ_ID_OM61:` beside `default:` in `R1_weaponAttack`) changes the tree or the table of a switch.
- `field_0x5dc = m_MotionSpeed = 1.0f;` stores 0x5DC first. `dist = capVu0LengthSq(v); dist = sqrtf(dist);` as two statements gives the `nop; nop` in front of `sqrt.s`.
- 0x580 and 0x590 (`m_StateVec`, `m_StateVec2` of `cGameObj`) are used by the states beside `m_WorkVec` (0x1580): look at the offset.
- Left of the first half: only 0x1158e8 and `R1_jump` (one cause, the order of two `addu`; adding `m_pData` to `seq` first in statements of their own does not change it; `permute.py` on 0x1158e8, 7,533 versions, found nothing better).
- `pos *= mtx` and not `sceVu0ApplyMatrix(pos, mtx, pos)`: the second keeps the address of `pos` in a saved register. `ang = Turn_dest(..); ang = absF(ang);` as two statements gives one `mov.s` more than one.
- A `switch` over the kind of a blow is one over an `enum` (`getNo46()` returns `eDamageNo`): with an `int` the compiler weighs the cases like letters and puts another one first.

## `pl00`, the second half (0x11a060 to the end)

- All states of damage and death and the moves 67 to 70 are written (44 functions). `process/tools/em_draft.py` has `player()`: `setCatchPos`, `GetPlMotion`, `em->m_FramePosDiff`, `addDamage`, the end of the game,
  the order of the cases behind `irand()`. What is left by hand after it: a vector product, `goto`, `case 0:` beside `default:` in a switch over a member.
- `addDamage` returns an `int` (what is behind it uses `$v1`, not `$v0`).
- The head of a state: when only the order at the top differs, try `m_ModelFlag |= 0x10000; m_MutekiTime = 5.0f; m_PlFlag |= ...;` in the other orders, all in one `--variants` run (`R1_catched13`, 0x11a2c0).
- `cVec pos; pos.x = ; pos.y = ; pos.z = ;` one by one, not `set()`. `*m_pPos = mtx * ofs + pos;` has two places of 16 bytes more than `ofs *= mtx; *m_pPos = pos + ofs;`.
- `if (m_pThrowObj) { ... m_Rno3 = 3; }`: `motion` and `seq` first, then `m_Rno3`.
- The small functions behind `checkCommand` (weapons, bombs, throwing, damage, vibration, the other figure) are written. `setSkill` is done. Left: 0x125F38 (called by `cEmManage::Main`);
  parked with a cause: `checkClearFire` (78%), `checkPlCamera`.
- `isComboEnd(no)`, `checkSceAt13` and the `SetAction...()` of `setScrollFlagScrollLayer.h` are what `checkCommand` asks. `diff = absF(diff)` with the same variable; a flag of `Sys` by its number: `bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_VIB)`;
  vectors by single members, not `set()`; the place of an enemy: `const cVec *lock = m_pTarget->getLockOnPos(); to.x = lock->x; ...`.
- `checkCommand` and `searchTarget` (0x124540, by a type 0 to 5) are done. Forms that held there: `m_MutekiTime` and `field_0x1603` in front of `setRno`; angles as `70.0f * (PI / 180.0f)`;
  `bool x = true; if (flag & A) x = false; if (flag & B) x = false;` for `sltiu; movn`; `if (!stick) { ...return } else { ... }` with one `return 0;` per failed test;
  `if (m_Rno0 == R0_MOVE && m_Rno1 == N) return 0;` is one `ld` with a mask; a chain of searches is `m_pTarget = ..; if (m_pTarget) break;`.
- The numbers in the wheel of the god reel (`eCommandNo`): cost 1: 1, 26, 2, 27, 3, 7, 18 to 22, 14, 29, 13, 16, 11, 0, 25, 4; cost 2: 12, 5, 23, 28, 10, 8, 17, 30; cost 3: 6, 9. 0 and 30 need room in the gauge, 8 and 9 lost
  vital; 11 is only in the Japanese version, 24 stands for 6 in the odd costumes, 15 only when the level is 2 or more and the game is not hard. The pictures are the parts 1 to 31 of `Sys.m_pSysData`.
- The other functions of this kind read `Sys` in two ways: by its member (`Sys` + offset) or through an address (`lw %lo(Sys+0x58C)`): the second is `bitCk` / `flagTest(Sys.m_Flag58c, no)`.
- `startSkill` (0x125F38), done: it starts the blow that was chosen in the wheel (`m_pActionButton->m_Skill`, an `eCommandNo` up to 0x1F). A first `switch` asks for a target (49 m squared, 81 for
  the kinds 0x260, 0x264, 0x265, 144 for 0x26A); a second one, 31 cases, sets the state `m_Rno1`, `m_Rno3` for number 18 to 22, the distance `ofs.z` and `turn`; most stop `m_AttackSe`. Then `m_StateTimer`, both turn
  to each other, and he is put at `ofs` from the enemy.
- The end of `src/pl00.cpp`: the linker has left the ends of three inline functions of the class there: `m_PlFlag &= ~x` (ac8215f4), `return m_PlFlag & x` (00451024) and one with a frame of 0x70, in this order.
- 31 December, names: `process/notes/pl00_names.txt` is the list of the members (`tools/members.py --rename -f ... --done` brings an older text up). Without a name, because not understood: `R1_backAttack` (23, two blows by `SetActionBackAttack` and `Back`), `R1_catchWeak` (68),
  `R1_damageDrop` and `R1_damageTurn` (states 2 and 5 of the damage, by the blows 0x49 and 0x4E); also 0x5DC (written like `m_MotionSpeed`, never read) and 0x1618.
  Not begun: the members `field_`/`unk` of `worldLight.h`, `classCFILTER_TAG.h`, `cRoomSave.h`, `messScript.h`, `cCamera.h`.
- **`pl00.cpp` is whole (31 December 2026)**, code and data. The texts of the removed menu are in `selectSize` (GUESS), with the 16 zero bytes at the end of `.data` (0x3bd520); `pl_skill_power_tbl` stands in front of the tables of the states.
  Leftovers without a source, from removed functions: `27bd0070` behind `moveAlpha`, `27bd0010` behind `endGodHandEffect` (a frame of 0x10: the menu, if its six lines share no register), `a08002f6` behind `setEventWait` and `changePl03` (each a `setRno(..)` of its own),
  a `nop` behind `setPyramidIn`; behind the type function three inline ones of the class: `ac8215f4` (`m_PlFlag &= ~flag`), `00451024` (`return m_PlFlag & flag`: such a getter may be the cause where `m_PlFlag` is loaded late), `27bd0070`.
  `isPaper()` was not in the class: its leftover is not in the game.
- `kickBomb`, the FAKE (31 December 2026): what decides is that `pBomb` is mentioned behind the last use of `pObj`, in the block of `setThrow`; `pBomb = 0;` as the last statement of the loop matches too and is no better. Excluded: `pObj` at `setThrow` alone, each place of
  the cast, `pBomb` or `pObj` for the whole function, the type of `pObj`, inline functions that cast, test the kind or test the place, a choice between `pObj` and 0. Open: which call or test there named the bomb once more.
