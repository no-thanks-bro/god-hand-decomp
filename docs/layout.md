# What is where

The game's code is in 82 files: the main executable `SLUS_215.03` (`main` in the tables and tools) and 81 modules, which the game loads when it needs them:
`Event`, `McPort` and 79 rooms, `r000` to `r806`. The original consists of source files ("units" in the tables). The source here is divided in the same way.
The borders of the files inside of the main executable are read from its code and literals; `config/units.csv` says for each one how it is known, and which are guesses.

## The main executable

| address | what stands there |
| --- | --- |
| `0x100000` | start-up |
| `0x100280` - `0x30a2b0` | the game; its own small vector library is at `0x1f7d48` - `0x1f83e8` |
| `0x30a2b0` - `0x30ac40` | Sony's vector library |
| `0x30ac40` - `0x31da48` | the game |
| `0x31da48` - `0x372c80` | the runtime library of the compiler, CRI's libraries |
| `0x372c80` - `0x3874c0` | the game's sound code (`Sde...`) |
| `0x3874c0` - end of the code | libstdc++, Sony's libraries, newlib |

## Two ways of linking

- The linker took the unused functions out of the main executable, in units of 8 bytes. Of some the last instruction and an empty word are left. Its inline functions stand
  in `.text` among the others. `tools/deadstrip.py` does the same with the compiled files.
- From the modules nothing was removed. Their inline functions stand behind the runtime library, each one once.

The table at `0x3fc880` lists the functions that prepare the global objects of a source file, in the order of the files; each is the last function of its file.

A module also has a list of relocations. Its order follows from the code alone; `tools/mkrel.py` has the rule.

## Folders

| folder | what is in it |
| --- | --- |
| `src/` | the source files of the main executable |
| `src/modules/` | the source files of the modules: `Event`, `McPort` and the rooms `r000` to `r806`. A file can be part of several modules |
| `include/` | the headers; a class stands in the header of the file that owns it. The headers for the libraries of the PS2 and for the C library declare only what the game uses |
| `config/` | the tables below |
| `tools/` | the build, the check and the tools for the work on a function: [tools.md](tools.md) |
| `docker/` | the image with all programs that the build needs |
| `docs/` | this page; [building.md](building.md): how to build; [tools.md](tools.md): the tools; [compiler.md](compiler.md): the compiler, its options and how they were found |

These are made on your computer and are not in Git: `iso/`, `disc/` (the game's files), `tools/compilers/`, `asm/` (the game taken apart) and `build/`
(both only inside the container, see [building.md](building.md)), `scratch/` (for your own trials).

A file `src/literals_<address>.cpp` stands for one of the game of which the linker left only a text; its name is not known.

The libraries of Sony and CRI and the runtime library of the compiler are not part of the project. They are taken from your copy of the game as assembly.

## Marks in the source

- `/* FAKE: why */`: a form that a programmer would hardly have written. It stands there because only this form gives the game's code.
- `/* GUESS: ... */`: something the game does not prove, for example a member that nothing uses, or a function that the linker removed and
  of which only a text is left.
- `INCLUDE_ASM(name);`: a function that is not written yet; the build puts the game's own code there.
- `INCLUDE_INLINE(name, size);`: the same in main for an inline function that the compiler wrote out behind the ordinary ones; its place and size are those of the game.
- `INCLUDE_DATA`: stands once in a file whose functions are all written, but whose variables, tables or literals are not yet all the game's.

`python3 tools/check_rules.py --list` shows every `FAKE` and `GUESS`.

## Tables in `config/`

| file | what it says |
| --- | --- |
| `checksums.sha1` | the SHA-1 of the 82 files |
| `compiler.json` | the compilers and their options; `default` is the one of the C++ files |
| `units.csv`, `sections.csv` | the source files of the main executable and where each one starts in every section |
| `module_units.csv`, `module_sections.csv` | the same for the modules |
| `modules.csv` | the modules: size, number of symbols and relocations, name in the archive on the disc |
| `functions.csv` | every function of the game once, with its address, size, name and source file; `kind` is `game` or `lib` (a library) |
| `module_funcs.csv` | the functions of each module, by reference to `functions.csv` |
| `classes.csv` | the classes, their base and size (written by `tools/classes.py --write`) |
| `symbols.csv`, `symbols/<unit>.csv`, `symbols/modules/<unit>.csv` | names for functions and variables that have none in the game's symbol tables, one table per source file (`tools/given.py`). The column `from` says where a name comes from: `types`, `module` and `library` are names of the game or of a public library, found again in its type information, its modules or the library; `ours` and `static` (or nothing) are names that this project gave |
| `vector_functions.csv` | functions that are vector unit assembly from beginning to end |

The columns are explained at the top of the tool that reads the table: `tools/units.py`, `tools/modunits.py`, `tools/inventory.py`, `tools/classes.py`.
