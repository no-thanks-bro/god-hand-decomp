# `texture` (0x1506f0 to 0x152448): two functions of `cVram` are open

The class, the packets and the kinds of files stand in `include/texture.h` (names ours). Two are left in `process/parked/texture/`, each with what is excluded and the next idea:
`loadPack` (94.8%, two saved registers exchanged; helpers for the addresses, for the number and for the product change nothing), `sendImage` (75.2%; 40 forms of product and division, also through helpers with references, change nothing).
- What solved the others: `alignUp(const u32 &n, const u32 &align)` with references (`searchTexNo`: the constant 8 in three registers); the free mark in a local in front of the loop (`beginFrame`); `setTex0` with the values as parameters (`loadTim2`, `loadSet`).
- `loadPack`: `__muldi3` comes from a product of `CBP` with a variable or parameter that is 4, not with the number itself.
- `cTex0` has its constructor at 0x2d5070 and probably `getTex0Size` (0x2d5080) as a method; that file has no source yet.
- `findPack` searches 256 places in `TexWork`, which has 250.
