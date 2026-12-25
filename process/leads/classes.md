# Class layouts: state and what is open

- `classes.py`, `headers.py` and `card.py` know the class of 1,741 functions without a symbol (`tools/typeinfo.py`, `methods()`), and by the callers the class of more arguments (a guess, `card.py` says so).
- 109 sizes are proven (mostly `operator new`); no method of a class goes beyond one, no class is smaller than its base.
- Open, `include/`: no header of the 40 most used classes is written. Take the borders of the files (part F1) first, `headers.py` puts a class into the header of its file. Then `cParts`, `cModel`, `cObj`,
  `cObjBase`, `cGameObj`, then `cOmBase`, `cPlBase`, `cEmBase`, then `cNode`, `espWork`, `espBase`, then the rest of `classes.py --top`. `types.h` and `vec.h` (`VEC`, `MTX`), which every header includes, do not exist yet.
- Open, sizes: `cOl00` is made at 0x3168c0 by `_MemoryAlloc(0x860, 16, heap)`, `memset`, constructor; the index had 0x860 as proven and has 0x6d0 "at least" since the names of `config/symbols.csv` are in it.
  Not found why: start at `K.news` and the fact `alloc` (`classflow.py`, `call()`). Other classes made in this way may miss their size too.
- Open, members: an array of `cParts` behind an object, or an object seen only through its base, puts members of the derived class into the base (`cParts` 0x380 to 0x414). `cParts` ends at 0x218 or 0x220.
- Names in `config/symbols/<unit>.csv` are not in the index, only those of `config/symbols.csv`: else each new name would make every lane build it again.
- The index gives what `_MemoryAlloc` returns the class `cObjBase *` (`espStrip` 0x2BC to 0x2D0 are plain buffers). An allocator must never get a class by its return value (`ret` origins in `classflow.py`); likely also why
  the size of `cOl00` is lost: the memory has a class already when the constructor is reached, so `K.news` and the constructor do not meet. Not tested.
- `check_headers.py` knows the names of `config/symbols.csv`; a method `vfunc_NN` in a header counts as right when its entry has that number.
- Part H2: `cNode.h`, `espWork.h`, `espSys.h`, `espEmitter.h`, `espStrip.h` are written, `cSubScrBase.h` came with its source file. They include `types.h` and `vec.h`. Open: `cCockBase`, `cUnit`, `cManager<...>`,
  `cCollision...`, `cDamageUnit`, `cCamera`, `cHeap`, the rest of `classes.py --top`. `cIDBase.h`, `cDvd.h`, `cIDManager.h`, `Sys.h`, `cSubScr.h`, `new.h` are small beginnings: extend them, no second version.
