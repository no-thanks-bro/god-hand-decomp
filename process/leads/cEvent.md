# cEvent (0x2962a8 to 0x298060)
- `Event` stands at 0x586af0 (0x40 bytes) and belongs to this file; `EventConfig` (0x586b30) and `cFilter_tag` (0x586c00) belong to `classCFILTER_TAG`, whose `.bss` begins there.
- States of a scene: fade out, release of the enemies, load (`dll/Release/Event.rel` and `event/evNN.dat`), play, quit. The parts (`cEventEnv` ... `cEventMotion`) have headers now, made from the module `Event`;
  their `field_...` are not understood yet. `cEventSeqPlayer<T>` as base class of 12 parts: GUESS (it could be the first member).
- `cEventEnv::flagCk` is called, not inlined: it stands behind another inline function of the class (`isSkip`, returns `u8`).
- Order of plain stores of 0: the last statement of the source comes first in the code (`setState`, `initWork`).
- `cScenario` begins at 0x2c3280 (`systemInit`), not at `move`; 6 functions are open: `process/parked/cScenario/cScenario.cpp`. `SceRoomTable` holds three functions for each room (load, `RxxxInit`, `RxxxMove`), 0 on the disc.
- `m_UpCutNoWait` is tested as a bit (`(x & 1) == 0`), not compared. A mask loop over tasks: `cTaskManager::offStopMask(no, bit)` with a `u32` counter.
- All functions of `cEvent` match. All its flags are asked for with `flagCk(eFlag)`, a mask and never a number (the name is in the module `Event`); `cEventConfig` has the same. One byte is loaded (`lbu; dsrl 7`) when a mask is tested once.
- A store in front of a call with the heap: `*DefalutHeap()` (`memory.h`), not `*MemDefalutHeapPtr`.
- The 6 drafts of `cScenario` that are left were not tried yet with what `cEvent` showed: flags by mask against number, a test written the other way round (`if (a) { .. } else { quit; }`), the order of `bitOn` / `bitOff`.

## The parts of a scene (module `Event`)
- `cEventActor`: 51 of 61 functions, the whole draft with the reasons in `process/parked/cEventActor/`. A range of numbers is `bool isMin = id >= min; return isMin && id < max;` there (`xori` in front of the branch); a pointer to the figure and the cut written out (`pWork->m_pCut[cut].x`) gives the small functions.
- Left in the others: `cEventMessage::initPlay`, `cEventSeqPlayer<cEventSeqScrLayer>::getInitSeqPtr`, `cEventEnv::calcObjSync`, `ClutColorSetWorkInterpolate` (`process/parked/`); `checkNotMotion` still has its `goto`.
- What gave the last matches: an inline function that returns `u16` (`getMainLength`) gives `beql; move; lhu`; `u32 length = getCutLength()` (the function returns `int`) gives the two ways to `f32`; one `return 1;` for each `case` stops the compiler from joining cases that stand side by side;
  an `if` whose two arms are the same leaves its test in the code (`setQuitFadeOut`); a flag that is written as `lui symbol+offset`, not through the object: `bitOn(s_Light.m_Flag, n)`.
- `cWorldLight` has room for ten lights of rooms (0x15D00, 0x80 each), the scenes allow numbers up to 32: a mistake of the game.
- The rows of all parts begin with `cEventSeq` (object, cut, main or loop motion, actor, frame); the members of `cEventSeqPlayer<T>` are templates in `include/cEventSeqPlayer.h`: a new part gets its `getPrevSeqPtr`, `getNextSeqPtr`, `mappingSeq` for nothing.
  `getInterRate()` there is the block of three `getCutMainPassing` calls in every `movePlayInter`; with `EventInterpolateFloat()` it matches.
- `EventEnv.isMove()`, `isQuit()`, `isSkip()` give the call of `flagCk` that the game has (they stand in front of it in the class).
- A result of a call that nobody uses still counts: `getStrFromObjId` returns `int`; with `void` the next number sits in $v0 in place of $v1.
