# frame: "only stack offsets differ" (class regs), or another frame size

## Size of the frame

- 16 bytes more in the game with an unused place in front, all instructions right -> an object that is alive in the same statement and has only an
  inline constructor and destructor: `cAllocator<T> a; new T(a)`. Objects without a destructor leave no place.
- An empty function with a frame, and texts in `.rodata` that nothing uses -> switched off prints: `return;` with the calls behind it.
- A varargs function saves one register too many -> give the last fixed parameter a name: `log(char *format, ...)`.
- A local begins at 0x10 though only 2 bytes lie in front of it -> the one in front is an array or union larger than what is used of it.
- Two vectors in one stack slot -> one of them is in an inner block; locals of sibling blocks share places.
- A vector whose value is known only at run time is built at one place and copied by `lq; sq` to the next -> it is `const`, or has an initialiser:
  `const cVec move = { 0.0f, height, 0.0f };`.
- A group of local arrays is copied with the same registers each time and a later local lies behind them -> they stand in one common block.
- Two pointers walk over a local `f32 pos[4][4]` (`sp`, `sp + 4`), the game has one -> an array of the vector type, `VEC pos[4]`.
- `sw zero, 0x10(sp); lw; or; sw` for a value then copied byte by byte -> `union { f32 f; u8 b[4]; } value = { now };`.

## Order of kept values (`gcse.py`)

At `-O2` addresses and sums kept over a loop get their stack places in the order of the hash table of the pass `gcse`:
place = (13258 + register number + constant) mod size, size = (instructions in front of the pass + 2) / 2, made odd. So calculate, do not guess:

1. `gcse.py SRC FUNC` prints instructions, size and order. Work out which size or which register number gives the game's order.
2. Turn the size: small inline getters (+1 instruction each), a getter returning `(flag & x) != 0` (+1) against `flag & x` (+0), a local for a value
   used twice (-1), a value read and never used (a few); measure each with the tool. `gcse.py SRC FUNC --variants v.cpp` lists many harmless forms at once.
   `isFlag(p->m_Flag, BIT)` of `bit.h` in place of `p->m_Flag & BIT` at only two of the tests was enough in `cCockPlBar::move` (try one member at a time, all 32 combinations in one run).
3. Turn the numbers: locals of loops declared at the top of the function instead of in their block (each one shifts the numbers behind it),
   the order of the declarations, an unused variable. A value read through a chain of getters takes about 10 numbers.
4. Compile only the forms whose calculated order is right.

- An address (`obj->m_Mat`) that is set first in the loop but has the last place -> it is no variable but an expression that `gcse` keeps: write it out at each use.
- A spilled address has the number of the one behind it -> places go by the age of the variable: reuse the older variable (`work = pWork;` early and again
  in front of each loop) instead of a second one.
- Variables that find no register lie in the order of their first use of `&`, or of their declaration: let `variants.py` permute declarations with first values.
- A big function has some variables on the stack that the game has in registers -> the order of the declarations with their first values decides (life length).
- The packet pointer lies on two stack places and ours exchanges them -> the first asm helper that is called inside another inline function gets a place of its own,
  later ones share one: packets.md.
- Addresses kept over a loop lie on the stack or in `$s7` / `$fp` in a rotated order (the last one first) -> `gcse` numbers them by hash modulo (instructions / 2) | 1: calculate the size that gives the
  game's order, then look for that many more instructions that vanish later, such as a body of its own for each equal `case` of a `switch` (+3 each).
- Three pointers from calls lie at 0, 4, 8($sp) and are loaded again at each use -> no register is missing: they are a local array (`cIDWork *pWork[3]`), and with it all other registers fall into place (`cCockMiddleBoss::move`, 49 to 99%).
- Four places in a wrong order, everything else right -> `gcse.py` gives the size of the table; members read through small getters (`CoreSave.getOption()`, `pPl->isPaper()` with two `return`s, +1 to +2 each) brought 135 instructions to 140 and the order was right (`endKurohukuBattle`).
- Only stack places of kept values are exchanged, the game's order needs another size of the gcse table (`tools/gcse.py`) -> `!getX()` of a function call behind a small `bool` inline (`isGameClear() { return getClearNum() != 0; }`)
  adds 4 instructions per use that vanish; `== 1` and `>=` behind one change the code. The same for two addresses in exchanged saved registers (`BossControlTask` of r501): `gcse.py --sizes` lists the order for each size. Print count and score of 20 such changes side by side, then take the one with the count needed (`moveSkill`, 98.5% to a match).
- Two values kept over a function have the same priority in `lreg.py`: one instruction fewer between them decides. Look for a load that the game does once for both arms: `bitSet(flag, no, isOn)` in place of `if (isOn) bitOn(..); else bitOff(..);` (`continueGame`, 81.6% to a match).
