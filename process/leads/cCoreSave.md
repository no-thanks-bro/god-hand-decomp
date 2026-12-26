# cCoreSave (0x1f9848 to 0x1fc7c8), and what is next in part B5

- 137 of 142 functions match. Open: the five of the items that lie in a room (process/parked/cCoreSave). Three of them have `cvt.w.s` in one register.
- Getters: `if (!m_pSave) { return 0; }` first, then one early `return 0;` for each failed test, the value last. The good case first gives another flow.
- A test that ends in `movz $v0, $zero` is `if (x & (1 << no)) { return 1; } return 0;`; `!= 0` gives `sltu`.
- `ITEM_FLAG` (one byte, its constructor sets it to 0): `ITEM_SAVE` has one, `cOmItem` two (0x676, 0x677, both set in its constructor 0x1c0068).
- `.data`: `GameLevelPoint` (0x3bf160), `GameLevelStartPoint` (0x3bf178). `CORE_SAVE` (0x5686d0) is a static object with constructors.
- Not known: `field_0x88` (128 at the start), `m_KeyItemNum` (four numbers beside the keys), `m_ShopItem` (0x16b1f8 counts it up).
- `cSaveManager` (0x2bf878 to 0x2c0a98): 12 of 14 functions, `cMc` (0x2ae3d0 to 0x2ae990): all 13. The file before it is `Cloth` (0x2ad238 to 0x2ae3d0, not begun): its `.data` is 0x3c238c to 0x3c23a4, its `.rodata` begins at 0x44b040.
- `ITEM_FLAG` has an empty destructor: a local `CORE_SAVE` ends with an empty loop over its 128 items; for the static objects the compiler writes none.
- Copies between `CORE_SAVE` and a local are `memcpy`: an assignment of the whole `CORE_SAVE` becomes a call of its `operator=` (it holds a `cVec`).
- `cScenario` + 0x1a: `endExtraGame` reads it (1: gold, vital and gauge are kept). `loadWait` with `flagTest`: 95.45%, two registers.
- `classPAD_WORK` 0x2be240 loads a driver (path, length and text of the arguments); part of `cPadVib`, no name yet.
