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
