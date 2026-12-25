# Class layouts: state and what is open

- `classes.py`, `headers.py` and `card.py` know the class of 1,741 functions without a symbol (`tools/typeinfo.py`, `methods()`), and by the callers the class of more arguments (a guess, `card.py` says so).
- 109 sizes are proven (mostly `operator new`); no method of a class goes beyond one, no class is smaller than its base.
- `include/`: `types.h`, `vec.h` and the chain `cParts` to `cGameObj` stand: sizes, the offsets of all 155 members and the inline virtual functions of `cGameObj` are tested. Not understood members are `field_0x..`; the types marked `?` are guesses.
  Open: `cOmBase`, `cPlBase`, `cEmBase`, then the rest of `classes.py --top`. A `cVec` member shows as `sqc2 $vf0` in the constructor of its class; the generated headers have four floats there.
  `cParts` 0x154, `cModel` 0x250: flags; some uses (`dsrl`, `andi 1`) look like bit fields, not settled. `cModel::m_ppParts` (0x278) with `m_PartsNum` is read through a small inline that tests the number (0x100530 puts the number on the stack: a class around it).
  `field_0x340` of `cObjBase` is a `Quaternion`, a class without a header yet.
- Open, sizes: `cOl00` is made at 0x3168c0 by `_MemoryAlloc(0x860, 16, heap)`, `memset`, constructor; the index had 0x860 as proven and has 0x6d0 "at least" since the names of `config/symbols.csv` are in it.
  Not found why: start at `K.news` and the fact `alloc` (`classflow.py`, `call()`). Other classes made in this way may miss their size too.
- Open, members: an array of `cParts` behind an object, or an object seen only through its base, puts members of the derived class into the base (`cParts` 0x380 to 0x414). `cParts` ends at 0x220.
- Names in `config/symbols/<unit>.csv` are not in the index, only those of `config/symbols.csv`: else each new name would make every lane build it again.
- The index gives what `_MemoryAlloc` returns the class `cObjBase *` (`espStrip` 0x2BC to 0x2D0 are plain buffers). An allocator must never get a class by its return value (`ret` origins in `classflow.py`); likely also why
  the size of `cOl00` is lost: the memory has a class already when the constructor is reached, so `K.news` and the constructor do not meet. Not tested.
- `check_headers.py` knows the names of `config/symbols.csv`; a method `vfunc_NN` in a header counts as right when its entry has that number.
- Part H2: `cNode.h`, `espWork.h`, `espSys.h`, `espEmitter.h`, `espStrip.h` are written, `cSubScrBase.h` came with its source file. They include `types.h` and `vec.h`. Open: `cCockBase`, `cUnit`, `cManager<...>`,
  `cCollision...`, `cDamageUnit`, `cCamera`, `cHeap`, the rest of `classes.py --top`. `cIDBase.h`, `cDvd.h`, `cIDManager.h`, `Sys.h`, `cSubScr.h` are small beginnings: extend them, no second version.
- Part H2b: `cManager.h` (with `cUnit`), `cCollisionUnit.h`, `cDamageUnit.h` are written (`cCollisionUnit.md`). Open: `cCockBase`, `cCamera`, `cCollisionScroll`, `cCollisionSolidManage`, the rest of `classes.py --top`, `classflow.py` (allocators). `cHeap` belongs to lane 1.
- `check_headers.py` on the main of 50e296d has 13 contradictions. None has been looked into; for the owners of the headers, with a guess where there is one:
  `cGameObj` (H1): `isClip` is `const` in `cModel` and in the table of `cGameObj`, so entry 6 has to be declared again in `cGameObj` with `const`.
  `cCockMiddleBoss` (F6c): 0x390 bytes, the game uses it up to 0x73C: members are missing.
  `cCollision...` (H2b): two `getSize()` call `operator+` where the game has none at that place; the type function of `cCollisionManager` wants a base `cManager<...>`;
  the destructors stand behind the type functions. Three inline constructors and the table of `cCollisionShape` are not in the game: perhaps removed by the linker, but no source file shows that yet
  (`taken_out()` of `check_headers.py` needs one).
