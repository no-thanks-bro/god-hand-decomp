# Objects (`cOl..`, `cOm..`): what they have in common

- One file per class, in this order: constructor, destructor, `Initialize`, `Move`, the own virtual functions in the order of the table, inline functions that were not inlined, the type function.
  Every file begins with `#include <new>` (its `.rodata` starts with "bad_alloc").
- `Initialize()`: `cOmBase::Initialize()` first, then the damage unit, hit points, pieces, effects, `return 1`. `Move()` of a plain object: `if (moveBegin()) { (this->*R0_func[m_Rno0])(); moveEnd(); }`
  with a static table of member functions in `.data` (0x1b76b0, 0x1b76d8; names of ours). `cOm56` is the smallest model.
- `cOmScrfix` (53 classes, `cOl00` to `cOl03` are the model): an object that breaks into pieces. States 0 wait, 1 damage, 2 break, 3 die; slot 21 and 23 = effect and sound of the damage, 22 and 24 = of the breaking.
  The derived class has the array of pieces (`cScrPiece`, 0x60 bytes) at 0x620 and gives its address and number. `cOl00` is 0x860 bytes, exactly 0x620 and its six pieces.
- Statement order that gives the same code in all four `Initialize()`: `initHp(1)`, piece address, piece number, damage effect type, damage effect id, break effect type, break effect id, damage sound, break sound.
- The size of a box stands in two vectors: `cVec size(1.6f, 1.0f, 1.2f); cVec box(size.x, size.y, size.z);`, then `cVec ofs(0.0f, 0.0f, 0.0f);`.
- `cScrPiece::setActive` stands behind the constructor in the class: a constructor in the class body cannot inline what comes after it, so the call stays and its text is in `cOl00`, the first file.
- Address of a part of the data file: `(void *)(m_pData[3] + (u32)m_pData)`; with the pointer first the operands are swapped.
- The constructors of `cOl00` to `cOl03` are empty (`cOl00::cOl00() {}`): the array of pieces and the bases do everything.
- With a break effect that is not 0 or 1 (`eEffId_7`) and a blow of its own (`m_pDamageGive`): `m_BreakEffId` stands directly behind `m_PieceNum`, before the other effect members (`cOl14`, 15, 17, 2f, 32, `cOm81`).
- `cOmGlass` (model `cOl06`), `cOmDoor` (one piece at 0x650; model `cOl20`, with damage `cOl23`), `cOmDoor2` (moves up or down; model `cOl0a`): the headers are there. The offset of the box comes from its size: `cVec ofs(size.x * -0.5f, 0.0f, 0.0f)`.
- `cOmDoor2` 0x610 to 0x770: an object with an inline constructor (flags, numbers, 14 vectors from 0x660 on); its class is not known yet, needed for `cOmDoor2::cOmDoor2()`.
- Open of the small files: `cOl16`, 25, 26, `cOm21`, 55 (all directly from `cOmBase`, with a table of states like `cOm56`).
