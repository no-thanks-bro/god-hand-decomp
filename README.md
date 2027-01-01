# God Hand (PS2) decompilation

<p align="center">
  <img src="docs/images/title.jpg" alt="God Hand title screen" width="100%">
</p>

A complete matching decompilation of *God Hand* for the PlayStation 2 (USA, `SLUS-215.03`). The C++ code in this
repository compiles to the game's main executable and its 81 code modules, which hold the rooms, the events and the
memory card screens. All 82 files come out byte for byte. Two things behind that result are not proven to be as they
were in the original ([more](#what-the-100-covers)).

<p align="center">
  <img src="docs/images/numbers.webp" alt="100% matching C++ code, 6,329 functions, 2,538,808 bytes of machine code, 82 of 82 game files identical" width="100%">
</p>

## What you can do with it

With the game in C++, you can make it do things nobody planned. Here Gene, the man with the God Hand, grows a
hundred extra arms, bowls with his own fist, and knocks his enemies into the night sky, where they burst as
fireworks. On other days he runs a disco, a circus and a very small planet.

It took about 4,000 lines of new C++ on top of this code, and only five functions of the game were changed: `Move` and
`cVram::beginFrame`, which run once for every frame, `cCamera::update`, `Trans`, which draws the scene, and
`cIDBase::trans`, which draws the life bar and the other displays. The fighters are the game's own models, and its own
engine draws everything. The bowling alley, the disco and the other stages are new.

<p align="center">
  <img src="docs/images/mod-clip.webp" alt="Modified game: a giant fist bowls over masked heroes, fists fall from the sky, a crowd dances like Gene in a disco, a halo of a hundred arms opens, Gene runs around a tiny planet, and masked heroes burst as fireworks" width="100%">
</p>

<p align="center">
  <img src="docs/images/mod-1.jpg" alt="Modified game: Gene stands with folded arms while about a hundred extra arms spread behind him in a golden halo" width="32%">
  <img src="docs/images/mod-2.jpg" alt="Modified game: bowling with masked heroes as pins, a giant fist as the ball, and a neon sign that says STRIKE" width="32%">
  <img src="docs/images/mod-3.jpg" alt="Modified game: a disco where a crowd of masked heroes copies the dance of Gene under a mirror ball" width="32%">
  <img src="docs/images/mod-4.jpg" alt="Modified game: fists as big as houses fall burning from a red sky into a crowd, while Gene stands by with folded arms" width="32%">
  <img src="docs/images/mod-5.jpg" alt="Modified game: Gene runs around a tiny green planet in front of a huge moon, chased by a ring of masked heroes" width="32%">
  <img src="docs/images/mod-6.jpg" alt="Modified game: Gene in a jump kick, with every moment of his combo left behind him in another colour, like a rainbow" width="32%">
  <img src="docs/images/mod-7.jpg" alt="Modified game: masked heroes burst as fireworks over a harbour at night, behind Gene on a pier" width="32%">
  <img src="docs/images/mod-8.jpg" alt="Modified game: Gene stands on a ball in a circus tent and juggles seven masked heroes" width="32%">
  <img src="docs/images/mod-9.jpg" alt="Modified game: Gene balances a pyramid of fifteen men, standing on its tip, on one raised finger" width="32%">
  <img src="docs/images/game-1.jpg" alt="Unmodified game: a punched man sails through the air in the village" width="32%">
  <img src="docs/images/game-2.jpg" alt="Unmodified game: a duel with an old swordsman at sunset" width="32%">
  <img src="docs/images/game-3.jpg" alt="Unmodified game: a fight in a burning street" width="32%">
</p>

The last row shows the unmodified game. The modified version is not part of the repository. Everything was
captured in the PCSX2 emulator, at a higher resolution than on the console. The modified game also uses more memory
than a real PlayStation 2 has, and its scenes were recorded slowly and are shown at normal speed.

## The code

The game has a casino, and its black jack dealer plays by the book: he draws until he has 17 points
or five cards. This function counts his points. Of several aces only the last one may count as 11, and only if that
does not take him over 21:

```cpp
int BlackJack::GetDealerPoint() {
    int point = 0;
    for (int i = 0; i < m_DealerCardNum; i++) {
        cOmTrump::eNumberId no = m_pDealerCard[i]->m_pObj->m_NumberId;
        if (no != cOmTrump::NUMBER_ACE) {
            if (no >= cOmTrump::NUMBER_2 && no <= cOmTrump::NUMBER_10) {
                point += no + 1;
            } else {
                point += POINT_PICTURE;
            }
        }
    }
    u16 aceNum = 0;
    for (int i = 0; i < m_DealerCardNum; i++) {
        if (m_pDealerCard[i]->m_pObj->m_NumberId == cOmTrump::NUMBER_ACE) {
            aceNum++;
        }
    }
    while (aceNum != 0) {
        aceNum--;
        if (aceNum != 0) {
            point += POINT_ACE_LOW;
        } else if (point + POINT_ACE < POINT_BUST) {
            point += POINT_ACE;
        } else {
            point += POINT_ACE_LOW;
        }
    }
    return point;
}
```

`POINT_BUST` is 22, the first number that is too much. The cards are numbered from 0, the ace, which is why a card
from two to ten is worth its number plus one.

The function is in [src/BlackJack.cpp](src/BlackJack.cpp). Only about one function in six carries its own name on the
disc. The other names were chosen here, by what the code does, and so were those of most members, constants and local
variables. All comments were written here.

### What the 100% covers

It covers the game's own code: 6,329 functions, 2,538,808 bytes. Each one compiles to exactly the bytes of the game.
Two exceptions were needed to get there, and neither is proven to be what the original programmers had:

1. **The compiler is changed.** All C++ files are compiled with a copy of SN Systems' GCC 2.95.3, build 1.36, in which
   [tools/compiler_copy.py](tools/compiler_copy.py) changes two bytes. Only seven functions need it, the parts of the
   library's `sort()` in [src/cGameObj.cpp](src/cGameObj.cpp); all the others match with the unchanged build too. No
   original build that behaves like the copy is known, so the change is a reconstruction.
   [docs/compiler.md](docs/compiler.md#two-changed-bytes) has the details.
2. **One small piece of assembly is in doubt.** `fpuRemainder`, five instructions in [include/fpu.h](include/fpu.h), is
   used by two functions of one room, `cR501::Move` and `cR501::MoveScroll`. Two of the five never come from the
   compiler, so they were written by hand. For the other three that is not proven.
   [docs/assembly.md](docs/assembly.md#the-one-in-doubt) says more.

What else to know about the number:

- 18 more functions are assembly from beginning to end, as in the original. They match, but are counted apart. A few
  more small operations inside the C++ code are assembly too; [docs/assembly.md](docs/assembly.md) names them all.
- The libraries of Sony and CRI and the runtime library of the compiler are not decompiled. The build takes them from
  your copy of the game.
- `FAKE` marks 41 places where the code matches, but the programmers probably wrote it differently.
- `GUESS` marks 1,424 places where a name or a comment says something that the game does not prove.

This is not the original source: different texts can compile to the same bytes.

## Building

This repository contains no game data. You need your own disc image of the USA version, an x86-64 PC
with Docker, Git, Python 3 and a bash shell (Git Bash on Windows, where Python may be `python`).

```sh
tools/dk.sh --build                                # once: the build tools, as a Docker image
tools/get_compilers.sh                             # once: the compiler
python3 tools/extract.py "God Hand (USA).iso"      # once: the 82 code files, to disc/
tools/verify.sh
```

`tools/verify.sh` builds everything, compares it with the original and ends with this line:

```
VERIFY PASS - files: 82 of 82 identical
```

The first run takes a few minutes, later ones only build what changed. The built files are inside the
container: `tools/dk.sh ls build/out`. [docs/building.md](docs/building.md) explains each step,
[docs/compiler.md](docs/compiler.md) how the game was compiled and how that was found out, and
[docs/tools.md](docs/tools.md) lists all tools.

## Layout

| Path | Contents |
| --- | --- |
| `src/` | the decompiled code of the main executable, divided into files like the original |
| `src/modules/` | the code of the 81 modules |
| `include/` | classes, structs and declarations |
| `config/` | the map of the game: files, functions, symbols and expected hashes |
| `tools/` | build, compare and lookup scripts |
| `docker/` | the image with the build tools |
| `docs/` | notes on the build, the compiler, the assembly, the layout and the tools, screenshots |

[docs/layout.md](docs/layout.md) describes the folders and tables in more detail, and
[CONTRIBUTING.md](CONTRIBUTING.md) says what is left to do.

## How it was made

The whole process is in the [commit history](../../commits/main), from the first commit to the last
matching function.

## Credits

Decompiled by Claude (Anthropic), an AI, under human direction. Built with
[splat](https://github.com/ethteck/splat), [m2c](https://github.com/matt-kempster/m2c),
[rabbitizer](https://github.com/Decompollaborate/rabbitizer), [wibo](https://github.com/decompals/wibo),
the [PS2 binutils](https://github.com/decompals/binutils-mips-ps2-decompals) of decompals and the
compiler collection of [decomp.me](https://decomp.me).

## License

[CC0 1.0](LICENSE): anyone may use, change and share this work for any purpose, without asking
and without giving credit. It covers the work in this repository only, not the original game
or the screenshots of it, whose rights belong to their owners.

This is an unofficial project, not affiliated with or endorsed by Capcom or Sony.
