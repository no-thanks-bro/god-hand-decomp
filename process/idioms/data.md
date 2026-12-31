# data: `.data`, `.rodata`, `.bss`, tables, leftovers

`try.py --data` compares contents; only the build (`verify.sh`: `deadstrip.py`, `check_files.py`) sees places, sizes, order and leftovers.

## Order inside an object

- `.text`: ordinary functions in source order, then in the main program the inline and template functions that this file is the first to have, then `_GLOBAL_$I$..`. In a module the inline
  ones stand behind the runtime.
- `.data`: variables with values in the order of their definition; `= 0` or `= { 0 }` also puts one there. `.bss`: `static` ones by definition; a global by its **first declaration**,
  the `extern` line of a header included. So the order of `extern` lines and of `#include` can move a variable.
- `.rodata`: literals of each function in front of the function's tables, in source order; then the virtual tables and type names (open: which section holds the tables here). `static const` inside a function lies with its literals,
  at file scope behind them. The same table inside a function is written even if nobody uses it, at file scope it is not.
- A `static const` vector lies on 8 bytes only (`const` drops the alignment of the typedef); on 16 in the game = a struct around it, or not `const`. A table `f32 tbl[][4]` lies on 8, an array of an aligned vector type on 16.
- An equal compound literal `&(cVec){ 0.0f, 0.0f, 0.0f }` in two functions is stored once, where the first of them has its literals.
- A gap before the next file's `.bss` can come from `aligned(64)` in this one. A gap between two globals = unused statics.
- `ld: defined in discarded section .bss` in a module = the static lies in `.data`: give it zeros as value.
- A small global without a value in a C file is a common variable; it lies behind all files.
- A static of a template or a table with an `extern` above it is defined behind the function that uses it.

## Texts at the start of a file come from its headers

- "bad_alloc" as first text = the C++ library's `<new>`; "vector" = an inline function of that container (`at`, `reserve`). Their inline functions leave their texts even when the functions are gone.
- A white colour (`ff ff ff ff 0 0 0 0`), `""`, `"%d"`, path strings with `.h` = constants or assertions of inline functions in a header. So each set of first literals names a set of `#include`s, in the order
  of the includes. A header whose literals are not in the game must not be included, not even through another one: split it.
- The spelling of a path string (`cObj.h`, `cobj.h`) comes from the `#include` line that was first.
- `.rodata has 0x20 bytes, 0x30 in the game` = an include is missing; all addresses 0x10 too low = the same. `.rodata` 8 bytes too early = the border in the table is wrong, or an include in front.
- A constant without a user in front of the first function = of a header too; in the middle, between the literals of two functions = of a function that the linker removed and that stood there.

## Leftovers of removed functions (main program only)

The linker removed unused functions, and second copies of inline ones, in units of 8 bytes. A function with an even number of instructions left nothing, one with an odd number its last word and a zero word.
Its literals, tables and statics stay. So, with a function in the source that the linker removes:

- Its last word must be the game's: usually `27bdNNNN` = `addiu sp,sp,NN`, the size of its frame; for a leaf the instruction in the slot of `jr ra` (`a0800417` = `sb zero`, `e5000000` = `swc1`, `ac850010` = a setter of the word at 0x10).
  `deadstrip.py OBJ --unit U -v` prints source against game; "WRONG after F" = one leftover too many, too few or another one behind F.
- **Classes and headers explain most leftovers.** The file that defines the first ordinary virtual function of a class writes all inline functions of that class, used or not. A file whose first use is a template
  writes its instances. So the same group of leftovers in many files (for example `27bd0040 27bd0010`) = one header with small inline functions that pass on to a base; a single `27bd0080` = a container's `reserve`.
  Find one file that proves the header, then include it wherever the group stands, and nowhere else.
- Write classes complete, unused inline functions included. A guessed one with an odd length where the game has nothing: shorten or lengthen it by one instruction (`bool` with `!= 0`, a `u16` parameter gives an `andi`), or it is
  a free inline function (leaves nothing) and not a member.
- An inline method of an open class that leaves a word the game does not have, all callers in one file: a `static inline` function with the object as parameter leaves nothing (cModel `addOtPacket`, cEm00 `scaleTurnTime`).
  The right word at another place in the row: the method stands in the class at another place, often the destructor is written in the class (objScroll).
- Files without `-g` (sound): their inline functions leave nothing in `.text`.
- A removed function with no text left: do not make it up, the build takes the leftover from the disc. One that is needed for its literals: write the simplest function that uses them, with the game's frame and an odd or even length
  as the leftover says; mark it `/* GUESS: ... */`. A gap in the middle of `.rodata` and a leftover with a large frame = a table in a local array: size of the table + saved registers = the frame.
- A row of texts without a table of pointers = a row of `strcmp` or prints. 4 bytes not aligned to 8 = `static const u32 x` inside a function.
- A static pointer that only a removed function used holds the plain offset of its text.
- Leftovers behind the last function that no header explains, or missing ones that should come from an include: the border of the file is wrong. A file of which only texts or leftovers remain is a file of its own.
- The order of leftovers is that of the class definitions and of the `#include`s.

## Virtual tables, type functions, inline functions

- Entries are 8 bytes {delta, index, function}; entry 0 is the type function `__tf..`. A table comes out in the file of the class's first ordinary virtual function; in the order of the class definitions.
- In main every file kept its copy of a table, the name leads to the first one: `config/symbols/` gives that address, and `tools/deadstrip.py` makes a reference of the later copies by itself.
- Inline functions of a unit in another order -> the order of the class definitions: the unit's class before its manager. An empty destructor of a derived class written out (`virtual ~cFoo() {}`) stands behind `__tf`.
- An inline or a table that the game does not have: a class with virtual functions writes everything defined in it. Your own helper is a free `static inline` beside the class.
- An implicit constructor or destructor comes from the class: write none that has no name in the game. One that calls `_$_4cBar` comes from a member or base with a destructor.
- A static object (`cFoo Foo;`) makes `__static_initialization_and_destruction_0$<unit>`, `_GLOBAL_$I$..`, `_GLOBAL_$D$..`.
- A wrong leftover behind the last function of a file: the last two `func_` of the file are often its `__static_initialization..` and `_GLOBAL_$I$..`; write the global objects (names in `config/symbols/<unit>.csv`, `static`).
  In them `sw $zero` for each 0.0f and not `swc1`: `static cVec Pos = cVec(0.0f, 0.0f, 0.0f);`.
- The game only constructs a static object of main whose class has a destructor, ours also calls `_$_4cFoo` -> `-fno-static-dtors` (`process/leads/cCollisionUnit.md`).
- An inline function counts for the first file that has it: if it stands in the text of another unit than expected, that unit includes the header too.
- `mkrel.py: symbols that the module does not have` = those functions are `static`.
- **A number at 0x460d00 to 0x460dff** (between the `__ti...`) = a static member of a class (`T X::s_n;` without a value goes into COMMON; `static` and plain globals go into the file's `.bss`).
- Two constants stand in `.rodata` although the code only has their values, and the virtual table lies behind the file's tables: they are static members of the class (`const f32 cOl0c::ClothMass = 5.0f;`), not `static const` of the file.
- Static constructor: `memset(element, 0, 8)` and the members of a table element for each entry, the addresses made *behind* the call -> no class with a constructor: a plain `struct` table
  `static T Tbl[] = {{(u32)a, b - a}, {0, 0}}`; the compiler clears each element itself. The same address made twice (end of one piece, start of the next) = two names in the source (`process/leads/IK.md`).
- Plain numbers stand in front of a class object in `.bss`, ours has the object first (no order of the lines changes it) -> the numbers are `static` inside the function that uses them (`cSubScr::moveMovie`). An object with a constructor comes first of all file-wide ones. A plain object in front of it in the game: either its class has an empty constructor too (`cEspModel() {}`, all in one file by the type function), or the two lie in **two files**:
  look for a gap that the alignment of one section cannot give and for a second "bad_alloc" (`cRoomSave`, `cSaveLoad`).
