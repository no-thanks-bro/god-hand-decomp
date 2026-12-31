# cOtTag (0x1f6ee0): the action button

- `src/cOtTag.cpp`, class in `include/cActionButton.h`: whole. `cActionButton::move` asks for `g_Sce` as a member of a structure (FAKE); with the compiler of `late_loads.md` the plain variable matches.
- 0x1f6ed8 (empty, called by the C library) belongs to `tty`; the `.bss` of this file begins with `g_ActBtn` at 0x568288.
- `COMMAND_LIST` = one blow on the wheel (texture, blow, used); its user is 0x125048 of `pl00`, `setOk` and `setExit` are called by 0x1267f8 and 0x126770.
