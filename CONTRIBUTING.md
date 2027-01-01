# Contributing

Every function of the game is decompiled and matches, so the work left is making the code easier to read, closer to
what the programmers wrote, and better proven.

Good ways to help:

- confirm or correct one of the 1,424 places marked `GUESS`: a name or a comment that the game does not prove. Somebody
  who knows the game well can settle many of them by playing
- find a natural form for one of the 41 places marked `FAKE`: the code matches, but the programmers probably wrote it
  differently
- give a real name to a class member that is still called after its offset (`field_0x624`), or to one of the
  functions that are still only an address (`func_00273230`)
- add or correct a comment that says what the code does
- fix a mistake in the build or the guides

Two bigger questions are open. Whoever answers one of them removes an exception that the 100% needs
([README](README.md#what-the-100-covers)):

- **The compiler.** Is there a build of the compiler that gives the seven functions of `sort()` in `src/cGameObj.cpp`
  without changed bytes, or a way to write the source that does it with build 1.36?
  [docs/compiler.md](docs/compiler.md#two-changed-bytes) says what was tried.
- **`fpuRemainder`.** Is there C++ that gives the code of `cR501::Move` in `src/modules/r501.cpp` with less assembly, or
  proof that the whole piece was written by hand? See [docs/assembly.md](docs/assembly.md#the-one-in-doubt).

You don't need to send code. If you only know what something does,
[open an issue](../../issues/new/choose).

## The two rules

**The build must still match.** After every change, `tools/verify.sh` has to end with this line:

```
VERIFY PASS - files: 82 of 82 identical
```

Fixes for bugs of the original game and new features change the game's files, so they belong in a fork.

**No game data.** Never commit or attach the disc image, files extracted from it (`disc/`), generated
assembly (`asm/`), the compiler or a BIOS. Work only from the game itself: no leaked source code or
confidential documents, and no code or names copied from another decompilation.

## Setup

Follow [Building](README.md#building) in the README and build once before changing anything. The first
build takes a few minutes, later ones only compile what changed.

## Finding something to do

```sh
tools/dk.sh python3 tools/check_rules.py --list              # every FAKE and GUESS with its place
tools/dk.sh python3 tools/members.py --top                   # the classes with the most uses of unnamed members
tools/dk.sh python3 tools/members.py cSnd                    # the unnamed members of one class
tools/dk.sh python3 tools/card.py BlackJack::GetDealerPoint  # everything known about one function
```

`tools/dk.sh python3 tools/members.py CLASS.MEMBER` shows every use of one member and what it is compared with.

## Renaming something

Choose a name that says what the code does, and only when the code or the running game shows it. A plain offset is
better than a wrong name. If you are not sure, write your guess in a comment with the word `GUESS`.

About one function in six has its name from the game. Those names stay as they are, even when they are misspelled;
the column `from` in `config/symbols.csv` and the tables in `config/symbols/` says where the others come from.

| What | How |
| --- | --- |
| Class member | `tools/dk.sh python3 tools/members.py --rename CLASS.OLD=NEW` changes the declaration and every use, of this class only |
| Function | `tools/dk.sh python3 tools/rename_func.py OLD NEW` changes the tables, the source and `docs/`. Both names in the compiler's form, with the parameter types (`setSpeed__4cFoof`). It refuses to change a name of the game |
| Constant, macro, local variable, parameter | everywhere in `src/` and `include/` |

Both tools show with `--dry` what they would do. They print the places that they leave alone; look at those yourself.

## Changing code

Small changes that look harmless, such as another order of the declarations, can change the machine
code. To check one function and see where it differs (its name in the form of the compiler; `card.py` shows it):

```sh
tools/dk.sh python3 tools/try.py src/BlackJack.cpp -f GetDealerPoint__9BlackJack
```

[docs/compiler.md](docs/compiler.md) describes the compiler, and [docs/tools.md](docs/tools.md) lists the
other tools. Remove a `FAKE` comment only when the new form is one a programmer would have written.
`tools/check_rules.py` accepts no assembly besides the pieces that [docs/assembly.md](docs/assembly.md) names.

## Sending a pull request

Keep each pull request to one topic, and say how you know what a name or comment claims. By
sending it you agree that your work is released under [CC0 1.0](LICENSE), like the rest of the
repository.
