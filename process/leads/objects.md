# Objects (`cOl..`, `cOm..`): what they have in common

- One file per class, in this order: constructor, destructor, `Initialize`, `Move`, the own virtual functions in the order of the table, inline functions that were not inlined, the type function.
  Every file begins with `#include <new>` (its `.rodata` starts with "bad_alloc").
- `Initialize()`: `cOmBase::Initialize()` first, then the damage unit, hit points, pieces, effects, `return 1`. `Move()` of a plain object: `if (moveBegin()) { (this->*R0_func[m_Rno0])(); moveEnd(); }`
  with a static table of member functions in `.data` (0x1b76b0, 0x1b76d8; names of ours). `cOm56` is the smallest model.
- `cOmScrfix` (53 classes, `cOl00` to `cOl03` are the model): an object that breaks into pieces. States 0 wait, 1 damage, 2 break, 3 die; slot 21 and 23 = effect and sound of the damage, 22 and 24 = of the breaking.
  The derived class has the array of pieces (`cScrPiece`, 0x60 bytes) at 0x620 and gives its address and number. `cOl00` is 0x860 bytes, exactly 0x620 and its six pieces.
- Statement order that gives the same code in all four `Initialize()`: `initHp(this, 1)`, piece address, piece number, damage effect type, damage effect id, break effect type, break effect id, damage sound, break sound.
- The size of a box stands in two vectors: `cVec size(1.6f, 1.0f, 1.2f); cVec box(size.x, size.y, size.z);`, then `cVec ofs(0.0f, 0.0f, 0.0f);`.
- `cScrPiece::setActive` stands behind the constructor in the class: a constructor in the class body cannot inline what comes after it, so the call stays and its text is in `cOl00`, the first file.
- Address of a part of the data file: `(void *)(m_pData[3] + (u32)m_pData)`; with the pointer first the operands are swapped.
- The constructors of `cOl00` to `cOl03` are empty (`cOl00::cOl00() {}`): the array of pieces and the bases do everything.

## The family of `cOm01` (objects that can be lifted and thrown, `cOmThrow`)

- `cOm01` is the model; it and its 16 siblings are complete. Collision by class: cylinder (`cOm01` and most), box (`cOl11`, `cOm04`, 0a, 25, 3f; 0a and 25 are 0.2 higher), sphere (`cOl19`).
- A table of member functions that is a local array crashes the compiler (varasm.c) with `void (cOm01::*f[])() = {&cOm01::R0_wait}`; with the type of a base class and a cast it works: `OM_FUNC f[] = {(OM_FUNC)&cOm01::R0_wait}`.
- `cScrPiece` (`include/cScrPiece.h`): `start` and `move` stand in the class before the setters, so their calls stay calls; the text of `isActive` to `setMat` is in `cOl0e`, the first file that needs it.
- Inline functions with a constant that is loaded early or kept over a loop: the constant is a parameter (`start(.., -0.02f)`). Not so `cScrPiece::move()`: its -1000.0f stands inside; all its users match, and `cOme9`, `cOmb3` need it.
- `m_Rno0` to `m_Rno3` are set first, the bits of `m_OmStat` after them.
- Differences to `cOm01` (effect, sound of `R0_break`; other): `cOm0b` 0xCB, 15; `cOm0c` none; `cOm32` 0xCC, 16; `cOl10` 0xCB, 15; `cOl1f` 0xCB, 0x2E;
  `cOl2e` 0xCB, 6, size (1.0, 1.3, 1.0); `cOl19` 0xCC, 1, a cylinder with constants, `R0_damage` calls `SeCall(SE_BLK_2, 2, ..)`; `cOl1a` 7, 0, 9 pieces.
- `cOl11`, `cOm3f` (13 pieces), `cOm09`, `cOm0a`, `cOm25` (9 pieces): effect 7, sound 0, `spd.y` with 0.4f, `getMeshPtr(0)` and `(1)` with `m_Flag` in place of the layers; `cOl11`, `cOm3f`, `cOm0a`, `cOm25`
  have another size of the collision. `cOl1a` has the 0.4f too. `cOm08` is not a `cOmThrow` (11 functions).
- With a break effect that is not 0 or 1 (`eEffId_7`) and a blow of its own (`m_pDamageGive`): `m_BreakEffId` stands directly behind `m_PieceNum`, before the other effect members (`cOl14`, 15, 17, 2f, 32, `cOm81`).
- `cOmGlass` (model `cOl06`), `cOmDoor` (one piece at 0x650; model `cOl20`, with damage `cOl23`), `cOmDoor2` (moves up or down; model `cOl0a`): the headers are there. The offset of the box comes from its size: `cVec ofs(size.x * -0.5f, 0.0f, 0.0f)`.
- `cOmDoor2` 0x610 to 0x770: an object with an inline constructor (flags, numbers, 14 vectors from 0x660 on): it is `cOmSub m_Sub`, proven by the constructor.
- Order of the statements at the end of `Initialize()` of the breakable objects, by the numbers: break effect 7 and sound 0: `initHp`, `m_pPiece`, `m_PieceNum`, `m_BreakEffId`, `m_DamageEffType`, `m_DamageEffId`,
  `m_BreakEffType`, `m_DamageSe`, `m_BreakSe`. Effect 17 (or 7) and a sound that is not 0: `initHp`, damage type, id, sound, `m_pPiece`, `m_PieceNum`, `m_BreakEffId`, `m_BreakSe`, `m_BreakEffType` (`cOm02`, 06, 20, 40 to 45).
- The collision of a door (`cOmDoor::m_pObjColl`, 0x644) has at 0x34 eight objects that touch it and at 0x54 their number (0x1bd430): it is not a `cCollisionUnit`, whose shape is at 0x34. 0x630 and 0x634 of `cOmDoor`: how often in a row, and who.
- `OM_SET_DATA::m_SizeNo` (0x2C) chooses one of three sizes of `cOm24`; the model is scaled by the quotient.
- Seven pieces and break effect 7 share one register in the game: with `int num = PIECE_NUM; m_PieceNum = num;` in place of the direct constant it is the same code (`cOm27` to 29, 2b, 2c). Perhaps an inline function with an `int` parameter; none is in the game.
- `cOmDoor::m_pObjColl` (0x644): a `cCollisionScrollBox`, made by 0x12ead8 of `cCollisionScroll` and removed by 0x12ec58 (`g_CollScr`).
- `g_CollScr.createBox(this, mtx, ofs, rot, size, attr[0], ... attr[5])` (0x12ead8; `cOm55`, `cOmDoor::setObjCollision`, `cOmDoor2` 0x1bda00 and six others): the matrix comes from a local, `const cMatrix *mtx = &m_Mtx;`,
  the six `AK_HIT_INFO` are a local array with initialisers. The result is a `cCollisionScrollBox` (from `cCollisionScrollSolid`): this is what `m_pObjColl` of `cOmDoor` and `cOmDoor2` points to.
- A table of states in the function: `OM_FUNC R0_func[] = { (OM_FUNC)&cX::R0_wait, ... };`. With the type of the own class the compiler stops with an internal error (varasm.c). `cOmDoor` has one for `m_Rno0` in `Move()` and one for `m_Rno1` in 0x1bc1c8.
- `tagEFF_PARAM` has a constructor (all members in its list, in order). `cOmGlass::R0_break` is the model for an effect with a direction: `m_Rot.y`, `m_Trans`, `field_0x40`.
- `cOm04` and `cOm08` have `cOmBase` as base and run over the pieces from 0
  in `R0_break` and in the second loop of `setAllPiece`. Meshes 0 and 1 (`MESH_BROKEN`, `MESH_WHOLE`, written with `|=` and `&= ~`, not `bitOn`) with `MESH::NO_DISP` and `NO_TRANS` in 0a, 09, 25, 3f, 08, 04, `cOl11`; the others use the layers.
- `cOm10` rocks after a blow. Its hit points are 50, `Initialize` has a blow of its own (sphere 2.5, power 80 * a value of the player at 0x600).
- `cOmSub` (`include/cOmSub.h`, 0x160 bytes): the movement of one joint. `cOl2c` has it at 0x610. `cOmDoor2` has an object of the same size and with 14 vectors at the same place: try `cOmSub m_Sub;` there for `cOmDoor2::cOmDoor2()`.
- A rate that is changed in place (`rate = (1.0f - rate) / 0.3f;`) and a difference in two steps (`int hp = m_Hp; hp -= damage;`) gave the registers in `cOl2c`.
- A temporary number of `getParts` lies on the stack where a vector was: the vectors stand in a block `{ }`; `size` in front of it, `box` and `ofs` inside (`cOm01::Initialize`). A loop over the pieces ends with `m_PartsNum != i`, the member first.
- `cOmDoor2` is complete, `cOmDoor` but for `R0_break` (`process/parked/cOmDoor/`).
- `include/turn.h`: `Turn_dest`, `Turn_dest_dir`, `Dest_ck`. `cCollisionScrollSolid` (`cCollisionScroll.h`): the objects that touch it at 0x34, their number at 0x54.
- Cloth (`include/Cloth.h`): `cOl0c`, `cOl1c`, `cOl30`, `cOm57` are one source with other constants (points, steps, springs) and tables; a new find in one goes into all four.
  Only `R0_wait` is open, in all four: `process/parked/cOl0c/R0_wait__5cOl0c.cpp`; it waits for the inline functions of `Quaternion` (inverse, product).
  In a loop that is empty after folding, helpers with `const int &` parameters decide whether it counts up or down (`getPrev`, `getNext`).
- Part O5, not begun: `cOl21`. `cOm50` is complete (pieces as in `cOm04`, from 1 on; a `cParts *` in a local before `SeCall` gave the order in `R0_break`).
- `cOm49`: the numbers of the effects stand before their types (`m_DamageEffId`, `m_BreakEffId`, `m_DamageEffType`, `m_BreakEffType`, then the sounds).
- `cObjBase::addNullSpeedDir(angY, rate)`: moves the object by `field_0x330`, turned to a direction.
- Part O5, files made, no function written yet: `cOl29`, 22, 0c, 30, 1c, 21, `cOm57`, 50. The constructors show a `cOmSub`: `cOl22` at 0x610 (then a `cVec` at 0x770), `cOl29` at 0x600 (then a `u8` at 0x764, read by five functions).
  `cOl22` has two `u8` at 0x600 and 0x601 (the second is read, the first only written). Both have `setOpen`, `setOpenFix`, `setCloseFix`, `isOpen`, `cOl29` also `setClose`; the names are the game's.
- `cOm15`, `cOmb2`, `cOmb6`, `cOmbd`, `cOmeb` are complete. `cOmb6` (shot that flies straight on) and `cOmbd` (arc) are the models for `ChkLine` with a hit: `if (ChkLine(..)) { isHit = 1; } else { isHit = 0; }`.
- `cOmbb` (a thing with a fuse that enemies light; `ckBomb` is asked by r204) and `cOm71` (the small dog of r305 and `DogRace`) are complete. `cOmbb::Move` ends without `moveEnd()`: `calcParts()`, `m_PosOld`, `m_RotOld`.
- `ChkCollScrGround(obj, height, &pos, 0, 0)` (0x1329c0, name of ours) and `ChkCollScrWall`: declared in `cCollisionScroll.h`.
- `cOm15` has the texts `_00m` to `_09m` in front of its table and nothing that reads them: a removed function (an unused static table leaves no texts). `setPiecesDisp(bool)` with `if` / `else` around both lists fits. Behind `R0_die` the game has another leftover with the frame 0x50.
- Several vectors for spheres of one blow are a local array with constructors (`cVec ofs[] = { cVec(..), .. }`): the address of each stands twice in the code.
- `cOm2d` (two parts that break one after the other; the source of `cOl12` without posts) and `cOmb5` (shoots two `cOmb6`) are complete. `cOme9`: only `R0_break` is open (`process/parked/cOme9/`).
- A member set through an inline function that takes a `cVec` by value (`setStartPos(cVec pos)`, `cScrPiece::changeScale(cVec scale)`): the vector is copied with `lqc2` / `sqc2` first, then member by member with a test for the same address.
- `m_Rno0` to `m_Rno3` first and `bitOn(m_OmStat, ..)` behind them: also where the asm loads `m_OmStat` early.
- `cOmb3` is complete but for `R0_break` (parked, 98.9%, three instructions in front of the loop). What decided: `m_Flag(0)` in the initialiser list (stored before the pieces are made);
  the vector of the place of a collision is a local in its own block, the one of the angle a temporary; `m_HitTime % 2 != 0` for `bnel`; `bitTest` (`lwu; dsra`) for the bits of `m_Flag`.
- `cOm1f`, `cOl0e`, `cOm5d` are complete but for `cOm5d::R1_hide` (`process/parked/cOm5d/`). Models: `cOm1f` press that follows the player (range, `cOmSub`), `cOl0e` pillar that falls (`cOl12` with a fade by distance), `cOm5d` comes out of the ground.
  `cOl40`, `cOm5a`: source files with their `INCLUDE_ASM` lines only, no header for `cOl40` yet. Way that worked for `cEma2` and `cOmb3`: `process/tools/draft.py --unit X` once without members,
  read it, write header and whole file by hand from it and from the sister, `tools/try.py --all`: 32 of 44 and 19 of 26 matched at once.
- `cOm59` (an arm of `cOm5c`, header complete): open are `Initialize`, `moveParent`, `R1_strike` (see the end of this file).
- Drafts for an object: `process/tools/em_draft.py --class cOm59 0x1aa478 ...` works for `cOm..` and `cOl..` too; write a header with the members first, then run it. `python3 tools/funcasm.py` prints one function whole into `build/last/funcasm.txt` only when it is cut.
- `Move`: `m_MotionSpeed = g_EmManage.GetSpeedRate() * Sys.m_SpeedRate;`. A part that is given to `SeCall` stands in a local before it (`cParts *pParts = getParts(5);`).
- A table of states of its own class as `static void (cX::*R0_func[])()` at the top of the file is in `.data`; a local `OM_FUNC` table is copied from `.rodata`: the code tells which.
- Blocks: a stack slot that is used again means `{ }` around the vectors before. A vector with `w` stored again is a new object in a new block, not `set()`.
- `clamp()` of `range.h` (references, `? :`): `x < min ? min : (max < x ? max : x)`; with values the branches are others.
- `cOmbe` (the shot of the enemies, 48 kinds) is complete. `SetEffectPos` returns `int`: with `void` the blocks `SetEffectPos(..); m_Rno0 = ..; return;` are not merged. In a block with a matrix and a vector the matrix is declared first.
  `if (level == 5) { speed *= a; } else { speed *= b; }`, not `speed *= level == 5 ? a : b`. Two `case`s with the same body written twice (`OMBE_TYPE_46`, `47`) decide where the others are merged to.
- `cOl40` (a carriage beaten to pieces, seven parts with a look each) and `cOm5a` (door with a face that bites, sister of `cOl2c` and `cOmDoor2`) are complete but for the parked functions. What decided:
  a vector whose `w` is stored again: a block of its own for each damage unit; `box += 0.1f;` before the box of the scenery; an object's part of a tail behind `if (all) {..} else {..}`: the first branch is the negated one; `m_HpMax = hp; setHp(hp);`;
  `int hp = m_Hp; hp -= damage;`; a conversion that calls `fptoui` is `(u32)`; `Sys.m_Stage` (0x5B1) chooses the hit points; a list of `case 26: .. case 39:` for `slti; slti` with the upper limit first.
- `cOmItem` and `cOmSetParam` are complete. What decided in `cOmItem::R0_wait`: `hp`, `add` as variables of the whole `case 4`, `hpMax` in the block of each `case`; inline getters for the player's `m_Hp`, `m_HpMax`;
  `CreateObj` written in both arms (the pointer is loaded again behind the join); `bitOnTop(&Sys.m_Flag584, 36)` for `Sys.m_Unknown588 |= 0x8000000`; angles as `RAD(x)`.
- `cOl1b` (a bridge), `cOl2b` (three joints) are complete, `cOl21` (a floating platform) but for `R0_move`, `cOmScrfix` but for `R0_break` (both parked), `cObjBase` but for `KageDraw`
  (parked at 73.8%, `process/parked/cObjBase/`).
  What decided: a loop over `m_Sub[i]` and a table of angles takes no pointer to the `cOmSub`, but a `cVec` for the difference; `quarter = PI / 2.0f` and `size` as locals in front of two loops;
  `bool isReverse = (Rnd() & 1) == 0;` for `xori; andi`; `RAD(x)` as `x * (PI / 180.0f)`; `m_SeqEff[i].` written each time in place of a pointer.
- `cOmThrow` is done; `cOmSub` and `cOmSetParam` are files of their own (`cOmSub.md`). Next: `objCock`, `objScroll`.
- `cOm4f` (a lever), `cOmb0` (the ball of r505), `cOmea` (treasure box of the casino) are complete, `cOm60` (a thrown bomb) but for `R0_move` (parked, 97.3%, two registers). What decided:
  temporaries that keep their places on the stack in `ChkLine`: the two vectors are written as arguments of the call (`ChkLine(*m_pPos + cVec(..), *m_pPos - cVec(..), ..)`), not as locals;
  a member that is loaded again right after its store: it is assigned in each branch (`if (..) { m_pObj = CreateObj(a); } else { m_pObj = CreateObj(b); }`), not once behind them;
  a matrix written column by column with the shared products in locals first; `Cockpit->` in place of `getCockpit()->` when the pointer is loaded behind the call for the argument.
- `cEma6` (a figure that looks like an enemy and plays one motion) and `cOm51` (a sign that falls down and can be read) are complete. `cEma6` came from `cEm00` and its parked files by a script, 15 of 19 functions at once. What decided:
  a `switch` that is a table in the game and comparisons here lacks empty cases: count them until range <= 10 * number (the last entry of the table is the highest one);
  `li 1; movz` where the flag forms (`if`, `?:`, inline functions) give `sltu`: the 1 is a local variable in the block (`dispHands`, marked FAKE); in the sister `dispHands` of `cEm00` the same does not help (98.55%);
  a comparison of a member that is returned by value: `m_Piece.getPos().y <= getPos()->y` written directly, no inline function around it. `cScrPiece::setPosRot` (new) lays a piece down.
- `cOm5c` (a machine with two arms `cOm59`), `cOm53` (a lift), `cOm52` (a band between two posts), `cOm5e` (a statue that slides) are complete. What decided:
  an angle without its sign as `mov.s; neg.s` with two registers: the number is one variable of the whole function, set again in several places (`ang`, `len`, `rightWidth`), not a local of the block;
  a `static const f32` that is loaded from memory: it goes through an inline function with `const f32 &` (`addAng(m_Rot.y, SweepSpeed)`); without that its value is put into the code;
  an index that goes back to 0 (`sltiu; mult`, `sltiu; movz`): `if (no >= MAX) { no = 0; }`; `* (no < MAX)` and `? :` give `sltu; movn`.
- `getPos()` is virtual: where the code has `lw 0xF0`, write `m_pPos`. The order of `m_pPos` and `Getplayer()->m_pPos` in a call: `m_pPos->v` loads late, `*m_pPos` (a conversion) loads first.
- `cOm59`: open are `Initialize`, `moveParent` (parked) and `getLockOnPos`. In `R1_strike` the limit of the level stands behind the tables of the function.
- `cOl40::moveShake` matches. `cOm60::R0_move` and `cOl21::R0_move` too.
- Not begun after `cOmSub`: `cOm59::getLockOnPos`; `cOm59::moveParent`, `Initialize`, `cOl40::Initialize`, `checkPartDamage`, `cObjBase::KageDraw` with the new inline functions (`vecAdd(a, b, dst)`, `cOmSub.md`).
