# All parked drafts compiled again with `-mvu0-use-vf0-vf15` (31 December 2026)

The text stands in `process/parked/<unit>/`. MATCH = put it in as it is, then remove the text there.

| file | function | old | new |
| --- | --- | --- | --- |
| cIDBase | `restartWorkAnim` | 79.9 | MATCH |
| cMcSave | `fileLoad` | 86.0 | MATCH |
| cMovie | `cMovie::Move` | 51.1 | MATCH |
| cSceAtManager | `getJumpUpPoint` | 61.4 | MATCH |
| cSubScrShopMain | `move` | - | MATCH |
| espWork | `TransEsp` | 59.3 | MATCH |
| espWork | `calcCorner` | 93.0 | MATCH |
| main | `drawScaledPicture` | 99.2 | MATCH |
| r501 | `EmControlTask` | 94.6 | MATCH |
| r501 | `EnemyShipTask` | 56.5 | 57.7 |
| sde_system | `SdeIssDistSet` | - | MATCH, waits for the literals of the file |
| cCoreSave | `translateSaveItem`, `createSaveItem` | 88.6 | MATCH, waits for the decision on `itof()` |
| Quaternion_2 | `Gp_draw_fan` | 90.7 | 97.8 |
| espSys | `createEmitters` | 68.9 | 86.7 |
| r601 | `taskBattle` | 84.2 | MATCH since `bitCkTop()` returns `bool`, in the source |

Do not compile as they stand (a missing include or an old name; `tools/retry_parked.py PATH` gives the first error): checkLineSolid, SearchTarget, the three of cEmSetParam, cGame::roomInit, searchNearLine, searchNearPoint
Do not compile as they stand (a missing include or an old name; `tools/retry_parked.py PATH` gives the first error): checkLineSolid, searchNearTarget, the three of cEmSetParam, cGame::roomInit, searchNearLine, searchNearPoint
(`FLT_MAX`), selectLight (`FLT_MAX`), cOmTrump::Initialize, both drawDepthBlur (`ftoi`), esp03, esp07 (`Gp_alloc`), esp31, esp36 (`MtxCopy`), espStrip, SetEffectParts, addSlot, MESH::setTexture, drawText, createScroll (`MODEL_NO_SCREEN`), TexPackLoad (`VIF_FLUSH`).
