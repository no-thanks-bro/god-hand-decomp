# cEvent (0x2962a8 to 0x298060)

- 9 functions are open, with their reasons: `process/parked/cEvent/cEvent.cpp`.
- `Event` stands at 0x586af0 (0x40 bytes) and belongs to this file; `EventConfig` (0x586b30) to the file of `cEventConfig` (0x299320).
- States of a scene: fade out, release of the enemies, load (`dll/Release/Event.rel` and `event/evNN.dat`), play, quit. The parts (`cEventEnv` ... `cEventMotion`) have headers now, made from the module `Event`;
  their `field_...` are not understood yet. `cEventSeqPlayer<T>` as base class of 12 parts: GUESS (it could be the first member).
- `cEventEnv::flagCk` is called, not inlined: it stands behind another inline function of the class (`isSkip`, returns `u8`).
- Order of plain stores of 0: the last statement of the source comes first in the code (`setState`, `initWork`).
- `cScenario` begins at 0x2c3280 (`systemInit`), not at `move`; 9 functions are open: `process/parked/cScenario/cScenario.cpp`. `SceRoomTable` holds three functions for each room (load, `RxxxInit`, `RxxxMove`), 0 on the disc.
- `m_UpCutNoWait` is tested as a bit (`(x & 1) == 0`), not compared. A mask loop over tasks: `cTaskManager::offStopMask(no, bit)` with a `u32` counter.
- The 9 open functions of `cEvent` were not tried again with the one-byte `bool`.
- `static cScenario Scenario; cScenario *g_Sce = &Scenario;` stand at the top of the file (0x5feb00). With them the compiler also writes `_GLOBAL_$D$`, which the game does not have: the object has no destructor there, so look at `~cTaskManager()` in `cTaskManager.h` again. Until then 0x2c5338 and 0x2c5388 (its constructor) stay `INCLUDE_ASM`.
