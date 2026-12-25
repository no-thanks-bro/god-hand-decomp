# Class layouts: state and what is open

- `classes.py`, `headers.py` and `card.py` know the class of 1,741 functions without a symbol (`tools/typeinfo.py`, `methods()`), and by the callers the class of more arguments (a guess, `card.py` says so).
- 109 sizes are proven (mostly `operator new`); no method of a class goes beyond one, no class is smaller than its base.
- `include/`: `types.h`, `vec.h` and the chain `cParts` to `cGameObj` stand: sizes, the offsets of all 155 members and the inline virtual functions of `cGameObj` are tested. Not understood members are `field_0x..`; the types marked `?` are guesses.
  `cOmBase`, `cPlBase`, `cEmBase` too, `cEmBase` with most members `field_0x..`. Open: the rest of `classes.py --top`. A `cVec` member shows as `sqc2 $vf0` in the constructor of its class; the generated headers have four floats there.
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
- Part H2d: `check_headers.py` compares every class with virtual functions or says `NOT COMPARED`. What it still names, for the owners of the headers:
  `cGameObj::initHp`, `cGameObj::setPosAng`, `cPlBase::setHp`: the compiler writes a copy of every inline function of these classes, the game has none known: either a nameless function in the game is it, or they are no members.
  `cDvd`: `config/classes.csv` says 0x88 as proven, the class of the matched file has 0x1114: the rule `cleared as a whole` takes a `memset` of the first 0x88 bytes for the size; it proves only "at least".
  `cOl00`: `classes.py` line 163 takes a function for an allocator (`K.news`) only when it feeds the constructors of three classes or more: look there first.
  `cOmItem`: entry 8 of its table is `Initialize` of its own, not of `cOmBase`; its destructor calls `cDamageManage::ReleaseDamageGive`. `cMc` and `classPAD_WORK` are smaller than the game uses them.
  Not begun: `classflow.py` (allocators, `cOl00` 0x860), `cCollisionScroll`, `cCollisionSolidManage`, `espBase`, the operators at 0x30f550.
- Six rooms had their `Init` function cut in two (r043, r402, r405, r407, r409, r503): `image.py` took bytes of the relocation table for the address of a function. Corrected, with the function 0x293120 of `cEmManage` (12 bytes, was cut in the slot of its `jr`).
- `check_headers.py` on the main of 50e296d had 13 contradictions. None has been looked into; for the owners of the headers, with a guess where there is one:
  `cCockMiddleBoss` (F6c): 0x390 bytes, the game uses it up to 0x73C: members are missing.
  `cCollision...` (H2b): two `getSize()` call `operator+` where the game has none at that place; the type function of `cCollisionManager` wants a base `cManager<...>`;
  the destructors stand behind the type functions. Three inline constructors and the table of `cCollisionShape` are not in the game: perhaps removed by the linker, but no source file shows that yet
  (`taken_out()` of `check_headers.py` needs one).
- Part H2c: `cCollisionUnit.h` (state: `cCollisionUnit.md`), `cCockBase.h`, `cCamera.h` stand. Open: `cCollisionScroll`, `cCollisionSolidManage`, the allocators in `classflow.py`.
  `cCockBase`: no base class (`__rtti_user`), a `cIDBase` as its first member: the derived classes call `m_ID.initialize()`, `getIDWork()`, `trans()`. 0x90 bytes. The 19 derived classes and `cCockMiddleBoss.h` can now be written as derived ones.
  0x78 is set by `cCockSkipIcon::move` when nobody asked for the icon in this frame (hidden?), nobody was found who reads it. 0x68 and 0x6C: the type is a guess (only cleared).
  `cCamera`: no virtual destructor, the first one is in `cMotCamera`. Offsets proven by the constructor, the vibration ones by the matching `moveVib`. Read, not compared: `m_Target`, `m_Pos`, `m_Up` (arguments of 0x30a8c8 in `updateView`),
  `m_ProjMtx`, `m_ViewMtx`, `m_ScreenMtx` (`update`), the return type `cVec` of `calcRotation` and `getScreenPos`. 0x27A to 0x340 are used by `cMotCamera` (0x1390b8, 0x139180). `setMode`: no value of `eMode` is known.
  Open in the camera: `reset`, `getScreenPos`, `updateView`, the constructor wait for `cVec` and `cMatrix` (part A1). The unit `cCamera` starts at 0x135348 with functions of other classes (`SphereTriangle`, `cAreaCamManager`): probably several files.
  `CamWork()` is the form of `docs/compiler.md`, not tried on a function that uses `pCamWork` yet.
