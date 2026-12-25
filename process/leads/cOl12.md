# The family of `cOl12` (`cOl13`, `cOm07`, `cOm22`, `cOm23`, `cOm11`, `cOm46`, `cOm47`)

- A board on two posts; both posts have hit points, the falling board gives a blow, the pieces are `cScrPiece` (`include/cScrPiece.h`).
- One file: constructor, destructor, `Initialize`, `Move`, `R0_wait`, `R0_damage`, `R0_break`, `R0_die`, `startPiece`, `breakPost`, `breakGroup`, type function. Then the table of the groups of joints: pairs {first, number}, behind the class name in `.rodata`.
- The numbers that differ: the pieces (`PIECE_NUM`), the table, the sizes of the boxes, the timers.
- A table of member functions on the stack: the compiler stops with an internal error (varasm.c:2449) for `void (cOl12::*f[])()`. The game has pointers to members of a base class: `OM_FUNC` with a cast. It also gives the test of the index.
- `cScrPiece::start` and `move` stand in front of the small setters in the class: the setters stay calls.
- `cOm22`, `cOm23` are complete: one post, 10 pieces, `Initialize` like `cOm07`, the flags of what is broken like `cOl12`. They differ only in three sizes.
  Where a temporary vector of a later call lies at the place of `speed` in the frame, `speed` and `rotSpeed` have a block of their own (`R0_break`).
- `cOl13` is `cOl12` with other addresses: when a draft matches there, `tools/sisters.py` writes it.
- The range check is `isInRange` (`include/range.h`), used by `getParts`. `cScrPiece::start` makes the scale of 1 itself, it has no parameter for it. `SetEffect` of the breaking takes 0, not `this`.
- `cOl12` and `cOl13` are complete.
- A loop that starts with a jump to its test at the bottom: the end of the group comes from an inline function that takes the group as `const int &` (`getGroupEnd`).
- `cOm07` is complete; it is the model for the objects whose post stands on the matrix of the object (`cOm22`, `cOm23`). Its groups: {0,1} {1,1} {2,1} {3,3} {6,3} {9,9}.
- **The pair of `slt` in the inner loop of `Initialize`**: the number of joints comes from a getter that returns `u8` (`cModel::getPartsNum()`): `j < PartsGroup[i][0] + PartsGroup[i][1] && j < getPartsNum()`.
  With the member itself, or a getter that returns `int`, the compiler copies the test in front of the loop or uses its result again for the range check of `getParts`.
  The same form gives `cOl12` and `cOl13`.
- `cOm11` (four posts), `cOm46`, `cOm47` (no blow of the falling board) are complete. In `R0_break` the posts that still stand are not taken from the table: the first joints of the pieces of the board are, `PartsGroup[GROUP_BOARD_PIECES][0] + i`.
- `cOm47::breakGroup`: the end of the loop is a `bool` function of two `int` values (`isInGroup`), so `group * 2` is kept over the loop; with `getGroupEnd(const int &)` it is made again.
