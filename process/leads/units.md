# File borders of main

- `config/units.csv`: `init` and `block` are proven, `names` is a guess; its column `between` has the first and last function that could be the start. Test a guess before opening the file.
- A leftover between two files counts for the file before it. A leftover `27bd....` there can be the first function of the next file.
- Type functions stand behind the ordinary functions of a file, then the initialiser. An ordinary function behind a type function is a new file (`cCamManager`, `esp05` to `esp35`).
- No proof of two files: several classes in turn "table, name, table, name" in `.rodata`; `cObjSimple` and `cObjTestSet` do that in one file. So `cCockBossBar` + `cCockEmBar` and the like stay one file.
- `esp30`, `esp33`, `esp35` are divided by analogy with the other `esp` files only (`names`).
- `literals_...`: a block of literals whose file has no function left. Which side its neighbours' functions are on is open.
- `.data`, `.bss`: start = first variable used by this file only, rounded down to 8. Variables that several files use can be on the wrong side.
- Libraries: `.data` 0x3c4080 and 0x3f3d18 are guesses.
- `file_...` and names like `ev_hand1`, `dogRaceDraw` are placeholders by address or subject.
