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
- 0x2c5338 and 0x2c5388 wait for `-fno-static-dtors` in `config/compiler.json`: with it both match with `static cScenario Scenario; cScenario *g_Sce = &Scenario;` at the top of `src/cScenario.cpp` (0x5feb00). `~cTaskManager()` is proven (0x2d5c38, entry 1 of the table 0x44d1c8).
- **The sound code is compiled without that option**: its initializer 0x3757a0 has the arm that destroys the objects, and `src/sde_system.cpp` fails with the option for all of main. Its units need `-g0 -fstatic-dtors`; with both settings `tools/verify.sh` passed, 82 of 82 files.
