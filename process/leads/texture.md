# `texture` (0x1506f0 to 0x152448): one function of `cVram` is open

The class, the packets and the kinds of files stand in `include/texture.h` (names ours). One is left in `process/parked/texture/`: `sendImage` (79.2%).
- What solved the others: `alignUp(const u32 &n, const u32 &align)` with references (`searchTexNo`: the constant 8 in three registers); the free mark in a local in front of the loop (`beginFrame`); `setTex0` with the values as parameters (`loadTim2`, `loadSet`).
- `loadPack`: `__muldi3` comes from a product of `CBP` with a variable or parameter that is 4, not with the number itself.
- `cTex0` has its constructor at 0x2d5070 and probably `getTex0Size` (0x2d5080) as a method; that file has no source yet.
- `TexWork` has 256 entries; the last six begin with the pictures of `initDispTex` (`TEX_WORK_DISP`).
- `loadPack` matches: the 4 is a `const u32 &` parameter, as in `alignUp` (a constant given to a reference is one instruction more in the loop until it is folded: enough to exchange two saved registers).
- `sendImage`: the product lies in LO because no other register was free (`mflo $a2` is a value fetched back), so `size` must live longer or be dealt out after `pImage`.
  Tried too: 432 forms with helpers for product, quotient and count (value or reference, `int`, `u32`, `u64`), 220 with other widths, the product in each `case`. `size / 16` through a helper with `const u32 &` for the 16 gives 128 instructions and no saved register
  (68.75%), but not LO. In the game `pitch` lives past the test for 0, late in the block.
  Read from the registers (31 December): `pImage` ($t4) is dealt out before `this` ($t6, shared with `p`), ours the other way round; so `pImage` counts more uses than one sees (code that stood twice and is joined, as in `TexPackLoad` of `tim2`) or lives shorter.
  The product in LO is found: `size = pitch * h;` in both arms of an `if` that is joined later (79.2%, the parked text). Open is only the register of `pImage`. What is divided by `pitch` does not matter (600 forms: 0x80000, `h`, `w`, `qwc`, `size`, at three places).
  The register of `pImage` is explained in the head of the parked text: it prefers the register of its own masked value, which local allocation must place in `$t4`.
