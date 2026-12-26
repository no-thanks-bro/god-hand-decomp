# cCoreSave (0x1f9848 to 0x1fc7c8), and what is next in part B5

- 137 of 142 functions match. Open: the five of the items that lie in a room (process/parked/cCoreSave). Three of them have `cvt.w.s` in one register.
- Getters: `if (!m_pSave) { return 0; }` first, then one early `return 0;` for each failed test, the value last. The good case first gives another flow.
- A test that ends in `movz $v0, $zero` is `if (x & (1 << no)) { return 1; } return 0;`; `!= 0` gives `sltu`.
- `ITEM_FLAG` (one byte, its constructor sets it to 0): `ITEM_SAVE` has one, `cOmItem` two (0x676, 0x677, both set in its constructor 0x1c0068).
- `.data`: `GameLevelPoint` (0x3bf160), `GameLevelStartPoint` (0x3bf178). `CORE_SAVE` (0x5686d0) is a static object with constructors.
- Not known: `field_0x88` (128 at the start), `m_KeyItemNum` (four numbers beside the keys), `m_ShopItem` (0x16b1f8 counts it up).
- `cMc`: its unit begins with the functions of `Cloth` (0x2ad238 to 0x2ae3d0, lane 7 has names for them), its own are 0x2ae3d0 to 0x2ae990: `DllLoad`, `DllRelease`, `Move`, `Trans` and seven without a name. Not begun.
- `cSaveManager`: not begun. `setCheckPoint` calls `cCoreSave::saveState`, `getCheckPoint` calls `loadState`.
