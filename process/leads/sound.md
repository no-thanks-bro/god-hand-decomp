# The sound code (`Sde...`, 0x372c80 to 0x3874c0)

**Style.** C++, not C. The library part (`0x386d48` on, `Sde_iss_hed`, ...) is plain functions with `short` arguments and structs; the test menu uses classes, `std::string` and `std::vector`.
Unused `this` in several functions shows that they are methods. No names in the game; ours are marked `GUESS` in the headers.

**`cAdxTest`** (`include/cAdxTest.h`, 0x4F8 bytes, made in 0x378610 by `new`, constructor 0x37da28, `D_003F21B8` points to it) is one class over the files `sde_adx`, `sde_adxt`, `sde_aix`, `sde_afs`, `sde_acx`.
- 0x000 page (0 list, 1 files, 2 ADX, 3 AIX, 4 AFS, 5 ACX), 0x010 pointer to the directory object, 0x014 ten strings (ADX), 0x03C AIX, 0x040 AFS, 0x044 ACX name (`std::string`), 0x048 ten ADX blocks of 0x48,
  0x318 and 0x348 AIX, 0x370 AFS (0x100 bytes, its file at 0xFC), 0x470 ACX.
- Pages in `sde_aix` and `sde_afs` are built like `sde_acx`: `...Move`, `...Edit...`, `...Disp`, `...Release`. Start from `src/sde_acx.cpp`.
- A page takes `ACX_WRK *acx = &m_Acx` and `ADXT_WRK *play = &m_Acx.m_Play`: both pointers exist in the code.
- `sdeTestMenu` (`include/sde_testmenu.h`): keys held 0x2C, pressed 0x34, repeated 0x38. Text: `func_002E0DE8(x, y, colour, format, ...)`; `func_0031C890` / `func_0031C900` get and free memory.
- Texts keep the original spelling (`PARAMATER`, `SMPL LATE`). `\x01` to `\x04` in a text are the button pictures.

**Borders.** `sde_acx` begins at 0x384ca0: 0x384c60 frees the AFS block (0x370, 0xFC) and belongs to `sde_afs`. `sde_dir` begins at 0x385a68: 0x385a20 frees the ACX block and ends `sde_acx`.
From 0x386d48 on no function has literals or the directory class: most likely a file of its own (one-shot sounds). `func_003874C0` is no sound code but the first function of the iostream library: the library
begins there. As long as `config/functions.csv` counts it as game, a file that begins at 0x386d48 gives a contradiction in `units.py` (literal 0x45d168).

**`std::string`.** The compiler comes without the headers of its C++ library. `sde_dir`, `acxDisp` and most of `sde_adx` need `basic_string`, `basic_string_ref` (a header of 16 bytes in front of the text: length, size,
reference count, "selfish" flag), the allocator with free lists (`D_003C4030`, blocks up to 128 bytes, `free` above) and `vector`. Known addresses: empty string 0x3bb168, `clone` 0x3bb058, `replace(pos, n, s, len)` 0x3bb178, `find(char, pos)` 0x3bbec0.
`c_str()` returns a literal "" for length 0, else it sets the end mark. Each such file begins its literals with `bad_alloc` and ends them with `out of memory`. The directory class: 0x24 bytes, two strings, vectors at 0x08 and 0x14 (8 bytes per entry), error flag 0x20.

**Library.** `ADXT_...` (`include/adxt.h`): the outer functions lock and call the inner one. The table of names gives four outer names to the inner functions (0x32ae50, 0x32b0e8, 0x32b340, 0x32d0f8; their texts say `adxt_...`).
