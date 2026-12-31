# `itof`: a second function that is decided by it, `esp31::setup` (0x2F5788), 31 December 2026

`m_SwingSize = m_ParamB[3] * 0.03f; m_SwingSpeed = m_ParamB[4] * 0.01f;` (0x2F58E0 and 0x2F590C). Behind each of the two conversions the game loads its constant only then, and loads `m_pEst` again.
The four conversions behind them (`m_AngY`, `m_AngZ`) are ordinary: `m_pEst` loaded once for two numbers. So both kinds stand in one function, as in `keepEm` and `initEm`.

| the two conversions | score |
| --- | --- |
| `itof()` as proposed (`volatile`, clobber `"memory"`) | **MATCH**, 283 of 283 |
| the same without `"memory"` | 99.29 (`m_pEst` not loaded again) |
| the same, not `volatile` | 92.93 |
| neither | 91.87 |
| conversion in C++, behind it an empty `volatile` block with `"memory"` | **MATCH** |
| C++ only, 20 forms: inline by value, reference, `u8`, `s64`, `double`, `volatile`, union, template; both arms of a test; loops that run once | 91.87 at best |

It proves that `itof` has the clobber and is `volatile` (open in `asm_conv_review.md`). Against it: the empty block does the same, so the words of the conversion are not proved to be inside.
The text of the function is ready in `process/parked/esp31/`.
