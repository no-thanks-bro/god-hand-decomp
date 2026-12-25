# Names: what is known and what is open

- `process/notes/class_tree.csv`: the 326 classes of the type information with base, virtual table, number of slots, constructor and what its code takes. Every
  class has one base at most. `process/notes/virtuals.csv`: every virtual function with the class that defines it, its slot, the class that brings the slot in (`slot_from`), its name.
  A method has the name of its slot: the defining class was right for all 31 the game names, and no slot has two names.
- Slots with a name of ours (`from` = `ours`), all `void f()`:

  | class, slot: name | virtual table at | called by, and why this word |
  |---|---|---|
  | `cObj` 9 `Move` | 0x214 | `MoveObj()`, once a frame for each object; the game has `Initialize`, `Release` beside it |
  | `cCockBase` 1 `systemInit`, 3 `move`, 4 `trans` | 0x80 | loops at 0x140c88 (from the start of the system, 0x2a5bb8), 0x140e58, 0x1410a8; slot 2 is the game's `roomInit`; `move`, `trans` call those of `cIDBase` |
  | `cSubScrBase` 0 `init`, 1 `open`, 2 `close`, 3 `move`, 4 `control`, 5 `trans` | 0x70 | 0x15fd98, 0x1601d8, 0x160b90. 3 was `update` and 4 `move` before: 3 calls `cIDBase::move`, 4 reads the pad, plays the sounds, sets the next screen |
  | `espWork` 3 `Move`, 4 `Trans` | 0xF0 | `MoveEsp()`, `TransEsp()`. In the headers they are still `vfunc_04` and `vfunc_05`: for the owner of `include/espWork.h`, `espStrip.h` |

- Open: 283 virtual functions, the slots without a name in the game. Name a slot once for all its classes (`rename_func.py --slot CLASS ENTRY NAME`, entry = slot + 1). What was read so far:
  - `cNode` 1 (32): `espBase::Move` calls it unless `m_Flag` has 0x10000; the frame of the single effect (a `switch` over its state). `espWork` 2 (30): takes the values out of
    `m_pEst`, returns 0 when they are bad; caller and second argument (`esp29` reads it as a pointer) not read.
  - `espEmitter` 3 is called by `MoveEmitter()`, so nearly sure `Move`; its functions are not read yet.
  - `cOmThrow` 20 (15): `SetParent` calls it, so when the object is picked up: switches damage and its collision off. `cOmBase` 19 (21): unless bit 1 of 0x5B0 is set, sets bit 0 and
    routine 2 (0x2F4), some keep position minus 0x490 in 0x5C0; its caller is not read.
  - Not begun: `cEmBase` 18 to 27, `cOmScrfix` 20 to 23, `cOmGlass` 20, `cCollision...`, `cCamera` 1, `espBase` 7 to 15, `cManager`, `cTaskManager` 1, `cDamageUnit` 1. `streambuf` 1 to 16 are
    the virtual functions of the public libio header, in its order.
- Constructors that take more than `this` have no name yet, their types are not known: `cCollisionScrollBoard` 0x12cf70, `cCollisionScrollBox` 0x12d970, `cCollisionSolidSphere` 0x1339f0,
  `cNode` 0x2b5c20, `cManager<cCollisionUnit>` 0x2ba178, `cCollisionShape` 0x2bb160.
- `cUnit` (0x42c320, 0x44bf30) and `cCollisionShape` (0x44bed0, 0x44bf80) have two equal virtual tables, each of another file. They get their name as `static` in the tables of
  their files when the borders are known.
- Same code is no proof of a name: of the nameless functions of main with a named copy in a module nearly all are 8 to 36 bytes long and have several names. Only the runtime library was
  taken over from there (order, texts and calls agree). `process/notes/library_names.csv` holds the 123 library names that are only likely.
- `tools/typeinfo.py` reads bases, tables and constructors from the disc itself (tools do not read `process/`). Compared with `class_tree.csv`: the same for all classes of
  the game. Different only in libstdc++, 7 bases (`istream` : `ios`, ... virtual bases) and the constructors of `filebuf` and `stdiobuf`: the tree leaves them empty.
  Its entry number is the slot here + 1 (entry 0 is the type function): `vfunc_10` of `cObj` is slot 9. `vfunc_NN` is only shown by the tools, it is no name in `config/`.
