# The family of `cOl12` (`cOl13`, `cOm07`, `cOm22`, `cOm23`, `cOm11`, `cOm46`, `cOm47`)

- A board on two posts; both posts have hit points, the falling board gives a blow, the pieces are `cScrPiece` (`include/cScrPiece.h`).
- One file: constructor, destructor, `Initialize`, `Move`, `R0_wait`, `R0_damage`, `R0_break`, `R0_die`, `startPiece`, `breakPost`, `breakGroup`, type function. Then the table of the groups of joints: pairs {first, number}, behind the class name in `.rodata`.
- The numbers that differ: the pieces (`PIECE_NUM`), the table, the sizes of the boxes, the timers.
- A table of member functions on the stack: the compiler stops with an internal error (varasm.c:2449) for `void (cOl12::*f[])()`. The game has pointers to members of a base class: `OM_FUNC` with a cast. It also gives the test of the index.
- `cScrPiece::start` and `move` stand in front of the small setters in the class: the setters stay calls.
- `cOm22`, `cOm23`: 10 pieces, but only one damage unit that takes blows (0x600), the one that gives them is at 0x604; it breaks at `<= 0`, not `< 0`. Members behind the pieces: flags 0x9D0, timer 0x9D4, then the hit points of one, the number of the post at 0x9DA.
  `cOl13` is `cOl12` with other addresses: when a draft matches there, `tools/sisters.py` writes it.
- The range check is `isInRange` (`include/range.h`), used by `getParts`. `cScrPiece::start` makes the scale of 1 itself, it has no parameter for it. `SetEffect` of the breaking takes 0, not `this`.
- `cOl12` and `cOl13`: open is `Initialize` only, 99.65%, one instruction (`process/parked/cOl12/`). The six other classes of the family can be written from `cOl12.cpp` now (`tools/sisters.py`).
- A loop that starts with a jump to its test at the bottom: the end of the group comes from an inline function that takes the group as `const int &` (`getGroupEnd`).
- `cOm07` (0xCE0, not written yet): 18 pieces; timer 0xCD0, hit points of the posts 0xCD2, the post that breaks 0xCD6; no flags of broken posts: `breakPost` only turns the damage unit off, `breakGroup` is that of `cOl12` without `bitOnTop`.
  Groups (0x4236c0): {0,1} {1,1} {2,1} {3,3} {6,3} {9,9}. The table of `Move` is that of `cOl12`; the pieces are moved at the end of `R0_break`. Timers: fall 18, stay 30, fade 15; the last step frees the blow.
  `Initialize` (0x1890b0): board (2.5, 0.5, 7.5), offset 0; posts (0.3, 3.0, 0.3) at (-1.8026, 0.14, -3.7497) and (-1.8126, 0.14, 3.3203), on `m_Mtx` of the object, not of a joint; no `calcParts`.
  At its end the matrices of the board's pieces are moved by the place of the board: `MtxGetTrans(board, ..)`, then in a loop `MtxGetTrans(pos, mtx); pos = pos - board; MtxSetTrans(mtx, pos)`.
  The inner loop over the joints has a plain first test (`cOl12`: a flag); the test against `m_PartsNum` and that of the range check stand there twice as in `cOl12`, the open point of `cOl12::Initialize`.
