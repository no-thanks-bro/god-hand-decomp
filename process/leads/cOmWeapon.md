# cOmWeapon

- The header is complete (all members, states, functions); the names are ours but for `setParent`, `setFall`, `setThrow`, `setThrowPL`, `setWing`, `ckGetEnable`, `SetDamage`, `SetBreak`.
- `process/parked/cOmWeapon/cOmWeapon.cpp` is the draft of the whole file; its head comment says what is open. The draft of an open function can be tried alone: put its body in place of the `INCLUDE_ASM` line.
- The kinds of weapon in the switches come from the game's tables: checked for `Initialize`, `R1_fall`, `R1_throwPL`, `R1_break` and `SetBreak`.
- `pRoot->m_Rot.x = 0.0f;` and so on, one by one: `m_Rot.set(0.0f, 0.0f, 0.0f)` gives one `addiu` too many.
- 50 degrees are `50.0f * PI / 180.0f` (0x3F5F66F3); 0.8726646f and `PI / 3.6f` are one bit beside it.
- `m_pDamageGive2` gets its radius with `m_DamageCollNo`, the number of the other blow: so in the game.
