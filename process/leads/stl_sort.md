# `sort()` for `NEAR_POINT` (0x2A8A08 to 0x2A9300, `src/cGameObj.cpp`): all eleven functions match, seven only with the changed compiler

- **Done 1 January 2027.** All C++ files are compiled with the copy E below (`tools/compiler_copy.py`; `docs/compiler.md`, "Two changed bytes"). The lines named below are out of `src/cGameObj.cpp`. Measured with this source: E 6,329 of 6,329 functions, build 1.36 without the change 6,322, the seven are the
  only difference (`process/tools/late_loads_test.py unchanged`: 8,784 comparisons in 526 files, 7 differ). What follows is the way there, as it was written before.
- The file was the last one that was not whole, so two literals showed only then: "bad_alloc" (`#include <new>`) and "PATHCALC" (0x44ae00, no user) between the name of the class and the numbers of `searchNearPoint`: a `markTime()` as in `Move`, put at the top of `searchRoute` (GUESS: the place).

- `searchNearPoint` and four of the eleven functions match since `__value_type()`, `__distance_type()` and `__iterator_category()` take `const Iter &` and go through `iterator_traits` (`stl_iterator.h`): the copy in the
  callers of `sort()` stands in memory then. `copy()` must not call them (`stl_copy.h` takes the types itself), else `sdeDir::read` does not match.
- The other seven (`__adjust_heap`, `__make_heap`, `sort_heap`, `__partial_sort`, `__introsort_loop`, `__insertion_sort`, `__unguarded_insertion_sort_aux`, 1,728 bytes) are written in `stl_algo.h` and differ in one thing only, once each:
  a structure of 8 bytes, aligned to 4, that is passed by value from a copy on the stack. Game: `lwu a3,4(sp); lwu v0,0(sp); dsll32 a3; or a3,v0`; ours: `ld a3,0(sp)`.
  They are declared as specialisations and stay `INCLUDE_INLINE`; the three `template ...;` lines behind them make the functions that only these seven call. All of these lines go when the seven match.
- The compiler: our `.rtl` has one `unspec 4` (load of 8 bytes that need not be aligned) for the argument, which becomes `ld` on the stack. The game has the general way in two parts, as if that instruction were not there for it.
- No other place of the game decides it: over main and all modules no function passes such a structure with `ld` from a copy on the stack, and only these seven pass it in two halves.
- Tried on a small function (`f(1, P(*i), 2)`, `P t = *i; f(1, t, 2)`, through an inline function): 31 forms of the type (constructor, copy constructor, base class and private member: goes by address; operators, template, nested,
  packed, union, bit field, array, const, volatile members: `ld`); a `volatile` object: `memcpy`; every word of the compiler's program as `-f`, `-fno-`, `-m`, `-mno-` alone (9,004): none gives the halves; the eight builds at hand: all `ld`.
- **The way the halves are made is found; no structure passed by value can give them with build 1.36** (31 December 2026, read from the program of the compiler itself, addresses of `cc1plus.exe`).
  - The argument goes through `store_unaligned_arguments_into_pseudos()`: `operand_subword_force()` always gives a memory reference with a valid address and 8 bytes, whatever the source looked like. `extract_bit_field()` (0x4b4e82 on) then
    takes the pattern `extzv` unless (a) bit 0x1000000 of `target_flags` is set (`-mips16`), (b) more than 64 bits are wanted, (c) the operand is no valid memory reference, (d) `gen_extzv` (0x50ed20) refuses; and that refuses only when the bits do not begin
    at a byte, for a size that is not 32 or 64, or for something that is no memory. None of these can hold for a structure of 8 bytes in memory. The halves are `extract_split_bit_field()`, the way behind all of them.
  - The test: a copy of the compiler in `build/`, in which `gen_extzv` always refuses (two bytes at 0x50ed43: `74 0b` -> `90 90`), gives the halves in **all seven functions from the source as it stands**, with `lwu` or `lw` for the upper half at the same
    places as in the game (`lw` where the copy lies at `0(sp)`, `lwu` where it is a copy of a copy at `0x10(sp)`), which nothing in the source says.
  - So the compiler of the game did not use this pattern: a third difference from build 1.36 beside the two of `tools/late_loads.py`. In all C++ code of the main program there is no `ldl; ldr` or `lwl; lwr` that ends in a register for use,
    and no `sdl; sdr` / `swl; swr` of a value from one: nothing shows the pattern at work (the only three `lwl` of that kind are in a library, 0x3220bc on).
  - `process/tools/no_extzv.py` makes the copies (this change alone, with rule 2, with both rules) and their settings; `CC_CONFIG=/work/build/exp/E.json` for `tools/try.py`.
  - **All files with this one change: all 8,626 finished functions still match, 8,626 of 8,626** (main and modules, no text of `src/` changed). So no finished function needs the pattern either; that alone proves little, because none was found that would use it.
    Together with both rules of `tools/late_loads.py` 8,625; the one is `R021Init`, as before. The seven match when the lines marked "not written in C++ yet" and the `INCLUDE_INLINE` lines of `src/cGameObj.cpp` are taken out.
  - Limits: seven functions, but one source file and one cause; no original build at hand behaves so (the eight all give `ld`). For the main session: rule 4 of the project on a changed compiler asks for many functions of different files.
- **Second reader, 31 December 2026: not refuted** (`compiler_differences.md`: 80 types in 44 ways of passing, 7,285 combinations of options, the program read again). Two additions to the above:
  - Build 1.36 can make halves of a number: a `volatile double` (or `long` by a `typedef` aligned to 4) in memory aligned to 4 goes through `extv`, whose test for the operand refuses volatile memory; `extzv`, the way of a structure passed by value, allows it.
    It is no way out: the value is a number and not `NEAR_POINT`, and the lower half is `lw; dsll; dsrl`, where the game has `lwu`.
  - An inline function that returns the structure by value joins two halves too, but for its result, with masks and shifts around it; the argument itself is still `ld`.
