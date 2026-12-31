# `texture` (0x1506f0 to 0x152448): whole

The class, the packets and the kinds of files stand in `include/texture.h` (names ours).
- What solved the others: `alignUp(const u32 &n, const u32 &align)` with references (`searchTexNo`: the constant 8 in three registers); the free mark in a local in front of the loop (`beginFrame`); `setTex0` with the values as parameters (`loadTim2`, `loadSet`).
- `loadPack`: `__muldi3` comes from a product of `CBP` with a variable or parameter that is 4, not with the number itself.
- `cTex0` has its constructor at 0x2d5070 and probably `getTex0Size` (0x2d5080) as a method; that file has no source yet.
- `TexWork` has 256 entries; the last six begin with the pictures of `initDispTex` (`TEX_WORK_DISP`).
- `loadPack` matches: the 4 is a `const u32 &` parameter, as in `alignUp` (a constant given to a reference is one instruction more in the loop until it is folded: enough to exchange two saved registers).
- `sendImage` matches. Causes: two divisions by `pitch` (see `idioms/code.md`), and the product in LO because it stands again behind them, under a condition that is gone at the end.
  Proven by the code: pitch divides twice before the first store. What was divided and what the results were for is not (many forms give the same bytes); the test around the second product is marked FAKE.
