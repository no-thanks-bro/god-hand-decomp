# The source read as a stranger (1 January 2027): kinds of blemishes, counts over all of `src/` and `include/`

Sample: `random.seed(20270101)`, 24 files of `src/`, 16 of `src/modules/`, one function each, and 15 headers. Then every kind was counted by script.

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

## Not done

| kind | places | why |
| --- | --- | --- |
| `m_Rno0 = .. m_Rno1 = ..` written out beside `setRno(this, ..)` | 306 | not tried; `setRno` is an inline function, so each place needs a comparison |
| flags as bare numbers (`m_Flag & 0x8`, `bitOn(x, 7)`) | 580 | another lane has the masks |
| `m_IsX = 1` beside `= true`, `m_IsX == 1` | 815 | needs the type of each member |
| `(eIdNo)1`: groups of a picture's file without a name | 24 | each needs a look at the picture |
| `obj` beside `pObj` for local pointers | 410 / 583 | by hand |
| locals of one letter | 220 | most are `x`, `w`, `r g b a`, `t`; about 40 say nothing (`obb`, `espStrip`, `cScrSpriteDraw`) |
| `unsigned char`, `short`, `float` in the sound code and the libraries | 760 | one style inside of these files |
| members `field_0x..` | 800 | their use is not known |
| `dst`, `a`, `b` in the prototypes, `d`, `a`, `b` in the definitions of `vec.h`, `capVu0.h`, `trans.cpp` | 25 | by hand |
| comments in a column whose width does not fit any more | ? | not counted |
