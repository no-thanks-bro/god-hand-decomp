# The sound code (`Sde...`, 0x372c80 to 0x3874c0)

**Style.** C++, not C. The library part (`0x386d48` on, `Sde_iss_hed`, ...) is plain functions with `short` arguments and structs; the test menu uses classes, `std::string` and `std::vector`.
Unused `this` in several functions shows that they are methods. No names in the game; ours are marked `GUESS` in the headers.

**`cAdxTest`** (`include/cAdxTest.h`, 0x4F8 bytes, made in 0x378610 by `new`, constructor 0x37da28, `D_003F21B8` points to it) is one class over the files `sde_adx`, `sde_adxt`, `sde_aix`, `sde_afs`, `sde_acx`.
- 0x000 page (0 list, 1 files, 2 ADX, 3 AIX, 4 AFS, 5 ACX), 0x010 pointer to the directory object, 0x014 ten strings (ADX), 0x03C AIX, 0x040 AFS, 0x044 ACX name (`std::string`), 0x048 ten ADX blocks of 0x48,
  0x318 and 0x348 AIX, 0x370 AFS (0x100 bytes, its file at 0xFC), 0x470 ACX.
- Pages in `sde_aix` and `sde_afs` are built like `sde_acx`: `...Move`, `...Edit...`, `...Disp`, `...Release`. Start from `src/sde_acx.cpp`.
- A page takes `ACX_WRK *acx = &m_Acx` and `ADXT_WRK *play = &m_Acx.m_Play`: both pointers exist in the code.
- `sdeTestMenu` (`include/sde_testmenu.h`): keys held 0x2C, pressed 0x34, repeated 0x38. Text: `DebugPrintf(x, y, colour, format, ...)`; `func_0031C890` / `func_0031C900` get and free memory.
- Texts keep the original spelling (`PARAMATER`, `SMPL LATE`). `\x01` to `\x04` in a text are the button pictures.

**Borders.** `sde_acx` begins at 0x384ca0: 0x384c60 frees the AFS block (0x370, 0xFC) and belongs to `sde_afs`. `sde_dir` begins at 0x385a68: 0x385a20 frees the ACX block and ends `sde_acx`.
`sde_str` begins at 0x386d48: no literals, no directory class, plain functions of the driver (see below).
The C++ library begins at 0x3874c0: the table of exception frames, which only libraries have (the game is built without exceptions), has its first entry of this part for this function; it sets the
virtual tables 0x45d168 and 0x45d340 that `func_00389090`, `func_0038A298`, ... of the stream library share, next to the type names `3ios`, `7istream`, `7ostream`. Its literals begin at 0x45d0e8 (`%lg`), its data at 0x3f28d8 (that table).

**Driver** (`Sde...`, plain functions with C names, `SdeIssTblGet` and seven more are named by the game). The test menu names three kinds of sound: ISS (one shot), STR (stream), SSQ (sequence); each has a table of headers of 0x20 bytes
(0x76df10, 0x76e510, 0x76ea50), `...TblGet`, play, stop and requests. STR: 4 headers, 8 requests of 0x70 bytes at 0x76e590, 2 channels of 0xA0 bytes at 0x76e910. The driver's work is `Sde_system` (0x76a790).
`src/sde_str.cpp` is complete, `include/sde_str.h` has the names of the test menu for the table entry. ISS and SSQ have the same functions, not written yet: `SdeIssTblGet` (0x374cb8) and 0x375ab0 are sisters of `SdeStrTblGet`
(its `src += req;` in a line of its own is needed), 0x374d98 / 0x375b90 clear, 0x374df8 plays, 0x375050 stops, 0x376e00 is the frame function of STR, 0x376e38 and 0x375fa0 of the volume; 0x376ea0 works on the STR requests.
The descriptors of the menu (0x3f21e8 on, 0x14 bytes each) give the offset and the range of every member.

**Page of the files** (`sde_adx`, 0x37e128 on): all functions without `std::string` match. Left: the constructor, the destructor, `fileOpen`, `fileOpenAdx/Aix/Afs/Acx`, `fileDispDirError`, `fileDisp`. `include/sde_dir.h` is the directory class with plain members in the place of its strings and vectors; `getNum` must return an `int` around an unsigned `size()`.
`DebugPrintf` takes `short` places.

**`std::string`.** The compiler comes without the headers of its C++ library. `sde_dir`, `acxDisp` and most of `sde_adx` need `basic_string`, `basic_string_ref` (a header of 16 bytes in front of the text: length, size,
reference count, "selfish" flag), the allocator with free lists (`D_003C4030`, blocks up to 128 bytes, `free` above) and `vector`. Known addresses: empty string 0x3bb168, `clone` 0x3bb058, `replace(pos, n, s, len)` 0x3bb178, `find(char, pos)` 0x3bbec0.
`c_str()` returns a literal "" for length 0, else it sets the end mark. Each such file begins its literals with `bad_alloc` and ends them with `out of memory`. The directory class: 0x24 bytes, two strings, vectors at 0x08 and 0x14 (8 bytes per entry), error flag 0x20.

**Library.** `ADXT_...` (`include/adxt.h`): the outer function locks (`func_0033E6A8`), calls the inner one, `adxt_...` in its texts, and unlocks. A few inner ones are named in no text: `adxt_` is ours there.

**AFS and AIX pages.** `AFS_WRK`, `AIX_WRK`, `AIXP_WRK` in `include/cAdxTest.h`: lists of five, entry 0 stands for all tracks, 1 to 4 for one. `m_Type` of the AFS page: bit 0 the file that plays is an AIX file, bit 1 the selected one.
Every arm that ends in a call has the call written out; pointers to the four players are set behind the first `return`. The original called the AFS block `pTafs_Info` and its buffer `adxf_ptr` (text of an error).

**AIXP and ADXF** (`include/aixp.h`, `include/adxf.h`): the outer function locks and has the name `AIXP_...` / `ADXF_...`, the inner one the same with small letters. `_StartAfs`, `_GetStat`, `_Pause`, `_SetOutVol`, `_Destroy`, `_Stop` of AIXP are named by use only (`ours`). Unknown: 0x32def8 sets the byte 0x1B1 of the handle, 0x32df70 a start and an end (0x1C4, 0x1C8); no text names them.

**Voices** (`include/sde_iss.h`, first part of `sde_adx`): requests at 0x76b9c0 (48), channels at 0x76c8c0 (51 of 0x20 bytes), voices at 0x76cf20 (51 of 0x50 bytes: 48 of the hardware, 3 players for long sounds, bit 8 of the kind, objects of 0x84 bytes at 0x76a600), state and orders of the sound processor at 0x76b1c0 and 0x76a9c0.
All functions up to the class (0x37da28) are written but `SdeChannelGetPrio` (97.73%, parked) and `SdeVoiceLongPan` (matches without `-g`, parked complete). What solved them: loops over requests, channels and voices are
`for (int i = 0; i < MAX; i++)` with `&Sde_voice[i]` inside, not a pointer that is counted up (the compiler makes the pointer and its signed `slt` itself); the store the game shows first (`m_pVoice`, `m_pChannel`) is the last in the source;
`if (kind & 1) return;` instead of `!(kind & 1)`, which gives an `xori`; the four stores of an error written out at each exit.

**Players** (`include/cAdx.h`, `Sde_player`, 3 of 0x84 bytes; the class `cAdx` has a virtual table at 0x80 without type information): ADX or AIX files inside of the AFS file 0x82 + block. Their methods are 0x373118 to 0x373b68, in `sde_system`; `Sde_long_hed` (0x773250) has a header for each block.
The members of the player are not in the header yet: 0x48 open, 0x4C flags (0x1, 0x10 surround), 0x54 kind of output, 0x58 tracks, 0x6C table, 0x70 its entry, 0x74 AFS number, 0x78 number of the sound.

**Without `-g`.** The sound code was compiled without it, other than the rest of main. `SdeVoiceLongPan` (0x37c720) matches with `-O2 -G0 -fno-exceptions`; with `-g` it has one `nop` more in front of the first `div.s`. No other of the 43 functions of `sde_adx` that match changes. All 15 `div.s` between 0x372c80 and 0x3874c0 stand
without the `nop; nop`, six of them right behind other calculations (0x372cb0, 0x373ff0, 0x3745c0, 0x378180): so it holds for `sde_system` and `sde_ssq` too, as far as the assembly shows. `sde_adxt`, `sde_aix`, `sde_afs`, `sde_acx`, `sde_dir` and `sde_str` have no division that tells.

**Open.** `afsDisp`, `aixMove`, `aixPlay` and `aixDisp` need `std::string`; the names `[ADX]` / `[AIX]` (0x3f28c8) are defined in front of `afsDisp`, `aixPlay` joins `HST:host0:` and the name in a buffer at 0x77bf80. `aixpCheckEnd` compares with 5, the end of an ADX sound, which an AIX sound (3) never reaches. The `goto vol` in the four `...EditVol` (`adxEditVol` is the shortest to try on) stays. Why: the shared call stands directly behind the second arm and the first arm jumps to it; when the first arm has a call of its own, the compiler joins the two stores in front of that call first (94%). So the call must stand once in the source, between the arms for the stick and those for the keys.
Excluded, besides the forms above: inline test of a key, for both pairs or the first one, with `int` or `bool` or on a local copy of the keys (78 to 88%, the common test stays); an inline function per pair that returns whether it changed something (63%); an inline setter for the volume (94%); the pairs nested under one condition (88%). Left: only a macro with a jump in it. The meaning of `SDE_RESET_PAN`, `BE_END` and `BE_ERROR` is a guess: the code of the voices (0x37bf10 on) and 0x3774a8 decide it.

**`sde_testmenu`** (written; 46 of 52 match; open and parked: `SdeTestEfxDisp`, `SdeTestTblSet`, `SdeTestVolDisp`, `SdeTestInfoDisp`, `SdeTestBlkSearch`, `SdeTestItemDisp`). `include/sde_testmenu.h` has all members of `sdeTestMenu` (`Sde_test_menu`) and the names of the 52 functions. A list of `SDE_TEST_ITEM` gives the value, line, type and range of every line of a page.
What solved the rest: a local that is passed as a `short` place is an `int` in the source (`int x = 27;`: the compiler then shifts it at each call behind a branch);
the effect values in `SDE_EFX` are signed, their test is `x < 0 || x > MAX`. For the end of the file: its literals begin with `bad_alloc` (`<string>`) and have `out of memory`, `%02d` behind those of `SdeTestMenuDisp`: nothing here uses them.

**`sde_system`** (written; open: `AIX_WORK::create`, `AIX_WORK::setFade`, `SdeIssDistSet`, `SdeSystemSend`, all parked with the reason). The methods of `ADX_WORK` and `AIX_WORK` (`include/cAdx.h`) do the work of `cAdx`.
`sde_ssq` (0x375860, should be called `sde_ssq`: the entry in `config/compiler.json` has to change with it; `include/sde_ssq.h`): calls of the IOP, the sequences, the inner half of the streams, the start of all work, the curves of the distance and the table of the pan. The rest is parked as first
versions in `process/parked/sde_ssq/`, most with one or two forms tried. A sequence is a list of commands of 0x10 bytes (`SDE_SSQ_CMD`, functions in `Sde_ssq_cmd`); `m_OwnerId`, `m_OwnerNo`, `m_OwnerTrk` of a request or voice
name the sequence or stream it belongs to. `func_00378540` is `SdeTestMenuInit`.
