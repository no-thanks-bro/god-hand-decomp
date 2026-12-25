# Names: what is known and what is open

- `process/notes/class_tree.csv`: the 326 classes of the type information with base, virtual table, number of slots, constructor and what its code takes. Every
  class has one base at most. `process/notes/virtuals.csv`: every virtual function with the class that defines it, its slot, the class that brings the slot in (`slot_from`), its name.
  A method has the name of its slot: the defining class was right for all 31 the game names, and no slot has two names.
- `4cObj` slot 9 is `void Move()` (187 functions): `MoveObj()` calls it once a frame for each object; `Initialize` and `Release` beside it.
- Open: 429 virtual functions, the slots without a name in the game. `5cNode` 1 names 32, `7espWork` 2 30 and 4 23, `7cOmBase` 19 21,
  `9cCockBase` 1, 3 and 4 20 each, `8cOmThrow` 20 15, `11cSubScrBase` 1 to 5 10 each. Name a slot once for all its classes; it is a name of ours.
- Constructors that take more than `this` have no name yet, their types are not known: `cCollisionScrollBoard` 0x12cf70, `cCollisionScrollBox` 0x12d970, `cCollisionSolidSphere` 0x1339f0,
  `cNode` 0x2b5c20, `cManager<cCollisionUnit>` 0x2ba178, `cCollisionShape` 0x2bb160.
- `cUnit` (0x42c320, 0x44bf30) and `cCollisionShape` (0x44bed0, 0x44bf80) have two equal virtual tables, each of another file. They get their name as `static` in the tables of
  their files when the borders are known.
- Same code is no proof of a name: of the nameless functions of main with a named copy in a module nearly all are 8 to 36 bytes long and have several names. Only the runtime library was
  taken over from there (order, texts and calls agree). `process/notes/library_names.csv` holds the 123 library names that are only likely.
- `tools/typeinfo.py` reads bases, tables and constructors from the disc itself (tools do not read `process/`). Compared with `class_tree.csv`: the same for all classes of
  the game. Different only in libstdc++, 7 bases (`istream` : `ios`, ... virtual bases) and the constructors of `filebuf` and `stdiobuf`: the tree leaves them empty.
  Its entry number is the slot here + 1 (entry 0 is the type function): `vfunc_10` of `cObj` is slot 9. `vfunc_NN` is only shown by the tools, it is no name in `config/`.
