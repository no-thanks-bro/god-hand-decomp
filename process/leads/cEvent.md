# cEvent (0x2962a8 to 0x298060)

- 9 functions are open, with their reasons: `process/parked/cEvent/cEvent.cpp`.
- `Event` stands at 0x586af0 (0x40 bytes) and belongs to this file; `EventConfig` (0x586b30) to the file of `cEventConfig` (0x299320).
- States of a scene: fade out, release of the enemies, load (`dll/Release/Event.rel` and `event/evNN.dat`), play, quit. The parts (`cEventEnv` ... `cEventMotion`) have headers now, made from the module `Event`;
  their `field_...` are not understood yet. `cEventSeqPlayer<T>` as base class of 12 parts: GUESS (it could be the first member).
- `cEventEnv::flagCk` is called, not inlined: it stands behind another inline function of the class (`isSkip`, returns `u8`).
- Order of plain stores of 0: the last statement of the source comes first in the code (`setState`, `initWork`).
- Not begun: `cScenario`.
