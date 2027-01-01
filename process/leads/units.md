# File borders of main

- `config/units.csv`: `init` and `block` are proven, `names` is a guess; its column `between` has the first and last function that could be the start. Test a guess before opening the file.
- A leftover between two files counts for the file before it. A leftover `27bd....` there can be the first function of the next file.
- Type functions stand behind the ordinary functions of a file, then the initialiser. An ordinary function behind a type function is a new file (`cCamManager`, `esp05` to `esp35`).
- No proof of two files: several classes in turn "table, name, table, name" in `.rodata`; `cObjSimple` and `cObjTestSet` do that in one file. So `cCockBossBar` + `cCockEmBar` and the like stay one file.
- `esp30`, `esp33`, `esp35` are divided by analogy with the other `esp` files only (`names`).
- `literals_...`: a file with no function left, only the text of `<new>` (two with more texts: `debugOption`, `literals_44d3e8`); each has its source. Which side its neighbours' functions are on is open.
- `.data`, `.bss`: start = first variable used by this file only, rounded down to 8. Variables that several files use can be on the wrong side.
- Libraries: `.data` 0x3c4080 and 0x3f3d18 are guesses.
- `file_...` and names like `ev_hand1`, `DogRaceId` are placeholders by address or subject.
- `dbObj` (0x30f228 to 0x3184e0) is one file: MoveEffect, the random numbers of Matsumoto and Nishimura, operator new and delete, the lists of the objects, and one
  template function per class (`newObj<T>`, `newEm<T>`), in the order in which the `switch` of `newObjData` first uses them; then its inline functions and its initialiser.
- `pl01() {}` and the like in the six classes with `PEN_INFO` and `CLOTH_INFO` are not of the game: the constructor that the compiler makes is taken inline as soon as `cVec()` holds its instruction itself (`cVec_constructor.md`; waits for a decision).
- `include/stl_vector.h`: `vector` of the C++ library with its own allocator (`cHeapAllocator`); the lists of the objects are pointers to one.
