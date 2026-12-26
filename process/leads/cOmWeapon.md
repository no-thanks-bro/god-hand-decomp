# cOmWeapon

- The names are ours but for `setParent`, `setFall`, `setThrow`, `setThrowPL`, `setWing`, `ckGetEnable`, `SetDamage`, `SetBreak`.
- `m_Rot.set(0.0f, 0.0f, 0.0f)` gives one `addiu` too many: the game sets x, y, z one by one, also for `m_Speed`.
- Angles are `N * (PI / 180.0f)`: often one bit beside `PI / (180 / N)`. Fall speed 0.013f; the start 0.091 is `0.013f * 7.0f`.
- `m_Id == A || m_Id == B` with neighbours A and B becomes one range test; the game has two branches: `getId()` (`cObj.h`).
- `fpuSqrt()` with two registers: the result is one variable for the whole function, set in two blocks.
- `m_pDamageGive2` gets its radius with `m_DamageCollNo`, the number of the other blow: so in the game.
