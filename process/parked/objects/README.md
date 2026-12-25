# `cOl00` to `cOl03`, `cOm56`: finished, waiting for shared headers

All 28 functions that are written compare as MATCH with the headers in `standins/`; the four constructors of `cOl..` wait for `cVec()`. To land:

1. Needed from the owners: `cOmBase.h`, `cDamageUnit.h`, `cSnd.h`, the changes to `cGameObj.h` and `espSys.h` below (`process/leads/cGameObj.md`). The stand-ins are only for trying, they never land.
2. Move `*.cpp` to `src/`, `*.h` to `include/`; `tools/try.py src/cOl00.cpp --all --data`; the virtual tables are equal once `cGameObj` has its own `setSuspend`.
3. Names of the functions stand in `config/symbols/` already.

`espSys.h`: `extern espSys EspSys;`, `eEffDataType_1`, `eEffDataType_Ol00 = 0x258`, `eEffDataType_Ol01 = 0x259`, `eEffDataType_Ol02 = 0x25A`, `eEffId_1`, `eEffId_3 = 3`.
