# The source read as a stranger (1 January 2027): kinds of blemishes, counts over all of `src/` and `include/`

Sample: `random.seed(20270101)`, 24 files of `src/`, 16 of `src/modules/`, one function each, and 15 headers. Then every kind was counted by script. Second round the same day: seed 20270102, 24 + 16 functions without `cEm00`, 15 headers.

## Done

| kind | places |
| --- | --- |
| comments about our knowledge ("the game only shows the code", "in the game too", "the game removed this function") | 130 |
| prototypes without names of their parameters, or with other names than the definition | about 105 |
| lines with the wrong indentation, several statements in a line, `case` with a brace of its own line | 1,850 |
| brace of a class on its own line (in all other types on the same) | 178 |
| `if (x) y;` in one line | 231 |
| two empty lines, none between functions, a comma behind the last enumerator | 90 |
| `m_pData[n] + (u32)m_pData` written out: `DATA(n)` of `cObj.h`, which `pl00` and `pl03` had already | 7,427 |
| numbers cast to an enum (`(eEffId)0x57`, `(eEffDataType)200`, `(eSeBlk)0`): enumerators. The types of effects have the names of `getEffTypeString()`; items of `setDropItem` and music of the casino by name | 800 |
| the enumerators of `eEffId` were partly hexadecimal, partly decimal (`eEffId_12` = 0x12, `eEffId_16` = 16): all hexadecimal | 30 |
| `NULL` beside `0`: `0` everywhere | 374 |
| `(cObj *)-1` and `(cObj *)0xFFFFFFFF`: `EFF_OWNER_SAME` | 235 |
| numbers of sounds in `SeCall` hexadecimal or decimal: decimal | 235 |
| `x * (PI / 180.0f)`, `x * 0.017453292f`: `RAD(x)` | 185 |
| `unsigned int` beside `u32`, outside of the libraries and the sound code | 148 |
| `case 0x301:` for an object id: its enumerator | 53 |
| `true` / `false` for numbers and `0` / `1` for `bool`: the value follows the declared type (assignments, `return`, arguments). `int` parameters of the doors in the rooms are really `int`: `bool` gives other code | 335 |
| `m_Rno0` to `m_Rno3` written out: `setRno(this, ..)` | 280 |
| pointers to objects with and without `p` (`obj` / `pObj`): always `p`, outside of the sound code, the C++ library and a loop's `p` | about 1,270 |
| prototypes against definitions, all files (`vec.h`, `motion_math.h`, `cSubScr.h`) | 15 |
| one-letter locals that said nothing | 30 functions |
| angles as decimals (`0.6981317f`): `PI / n` or `RAD(40.0f)` | 394 |
| numbers of events decimal or hexadecimal: hexadecimal, as in their files `ev%02x.dat` | 39 |
| `999999.9f` as the time of `setGoto`: `EM00_GOTO_NO_LIMIT`; the largest `f32`: `FLT_MAX` | 172 |
| `/* 0x308: text` beside `/* 0x308 text`: without the colon | 759 |
| members whose comments did not stand in one column | 1,711 lines |
| `cEm00.cpp`: `setRno` 21, pointers with `p` 4 (and one in `pl00.cpp`), angles 12 (three decimals of a joint stay, they are no round angle) | 37 |
| `f() == true` where `f` returned `int`: the function returns `bool` (`isDead`, `CkActive`, `CkDevilEvent`, `isHit`, `HitCheck`, `isEventStartOk`, `isCamEnd`, `isOmBreak`, `IsRoomSilent`, `ckMotionCam`, `cDataManager::isLoaded`). For `isHit` the game proves it: an inline `bool isInFront()` of the machines takes three casts to `u8` away | 11 functions |
| `== 1`, `== 0` on functions that return `bool`: `== true` where the game compares, else `f()` / `!f()` | about 150 |
| a header included twice in one file | 8 |
| `cEm00.cpp`, `pl00.cpp`, by lists of numbers and comments, not line by line: where a blow of the player hits (`pl00::BLOW_...`), blocks and most sounds of `setAttack`, `setAreaBlow`, buttons, arguments called `a` | about 1,000 |

## Not done

| kind | places | why |
| --- | --- | --- |
| `m_Rno0` to `m_Rno3` written out | 2 | `cOl22::setOpen` and the last of `cEm00::setGotoAwayDanger`: other code |
| `m_Rno1` to `m_Rno3` (239) and other parts of the four | 290 | `setRno` sets all four; no function for three is known |
| flags as bare numbers (`m_Flag & 0x8`, `bitOn(x, 7)`) | 580 | another lane has the masks |
| `(eIdNo)1`: groups of a picture's file without a name | 24 | each needs a look at the picture |
| `unsigned char`, `short`, `float` in the sound code and the libraries | 760 | one style inside of these files |
| `cEm00.cpp`, `pl00.cpp` read from top to bottom | 74,000 lines | too long for one session. Seen as still bare: the numbers of damage 1 to 6, 10 to 18, 25, 45 and the sounds 234, 245, 246, 320 to 322 in `setAttack`, the types of `searchTarget` (0 to 5) and `setVib`, the modes 0 to 2 of several `setMove...` of `cEm00` |
| members `field_0x..` | 800 | their use is not known |
| `dst`, `ang` in the prototypes of `capVu0.h`, `d`, `x` in the definitions | 7 | the definitions are assembly, which is not touched; the prototypes say more |
| `(const char *)0` of `execUpCut`, `(void *)0` | 67 | needed: two functions of that name |
