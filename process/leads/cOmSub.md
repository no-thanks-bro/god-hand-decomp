# cOmSub (0x1c3f38 to 0x1c7d98, `src/cOmSub.cpp`)

- A file of its own between `cOmSetParam` and `cOmThrow`: its table of ways to move is at 0x429d80, the `.rodata` of `cOmThrow` begins at 0x429dc0 with "bad_alloc".
- `m_Type` chooses `move1` (faster, evenly, slower), `move2` (does nothing), `move3` (falls and jumps up again); they return 1 while it moves. Names and members are in the header.
- All functions match (`setVibration` with `itof`). One FAKE in `addPos` (`int yes = 1;`): the game takes the 1 out of the loop over the children.
- What decided: `vecAdd(a, b, dst)`, `vecSub`, `vecScale` (inline functions of three references, now at the top of `cOmSub.h`) in place of `dst = a + b`: the address of the target is in a register
  before the calculation, and the test for the same address stays for two local vectors. `(m_Flag & x) == 0` for `bnez`, `!(m_Flag & x)` gives `xori`. `getMovePart()` with `? :` in an inline function of its own.
- `cOmSetParam` is complete.
