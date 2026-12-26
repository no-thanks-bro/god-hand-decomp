# Conversions of numbers: `mtc1; nop; cvt.s.w` and `cvt.w.s $fN, $fN; mfc1`

**Reviewed: `asm_conv_review.md`** has the forms that match, more places and what was wrong here.

Decision open; related: `asm_trunc.md`. Two helpers explain all places seen so far (drafts only, nothing of it is in `src/`):

```
f32 itof(int v): __asm__ __volatile__("mtc1 %1, %0\nnop\ncvt.s.w %0, %0" : "=f"(r) : "r"(v));
int ftoi(f32 v): __asm__ __volatile__("cvt.w.s %1, %1\nmfc1 %0, %1" : "=r"(r), "=f"(v) : "1"(v));
```

What the game shows:
- `cvt.w.s` with the same register as source and result: 41 places in 18 functions of 11 files (`cCoreSave` 0x1faff0, 0x1fb1c0, `translateSaveItem`; `cScrSpriteDraw` 0x2c5ea8; `cEmSetParam` `updateSetDataPos`, `keepEm`;
  `CustomIDWork` 0x2d8070, 0x2d81a0; `cRoomSave::initEm`; `effEvent` 0x2fa350, 0x2fa3e0; `cPadVib` 0x2bc0f8, 0x2bc950; `classCFILTER_TAG` 0x29e8e0, 0x2a39a8; `cOtManager` 0x31a6b0; `Adjust_theta`; `Trans__6cModel`).
  The other 437 have two different registers. None of the 18 functions is matched.
- `getSetDataPos`, 0x2951b0, `setEmAll`: x, y, z are loaded and converted strictly one after the other; the compiler always takes the three loads together.

Tried in C++ with the compiler of the game:
- `(int)` and `(s16)` of a product, 9 forms (one variable for all, one each, inline functions with s16 or int, a loop, a member) and 11 small samples: the result never has the register of the source.
- the other way 11 forms (int, s16, reference, value, one variable, constructor, members): best 68%.

With the helpers: `updateSetDataPos` 32 of 32 instructions and `getSetDataPos` 47 of 47 equal; 0x2951b0 and `setEmAll` differ in stack places only. `getSetDataPos` needs `__volatile__` (without it 61.7%); `updateSetDataPos` matches with and without.
Against it: in one function both kinds stand side by side (`keepEm`, `initEm`: x, y, z with one register, the angle with two); so the helper belongs to the positions, not to every conversion.
0x2fa350 is not tried. A second agent has not looked at it yet.
