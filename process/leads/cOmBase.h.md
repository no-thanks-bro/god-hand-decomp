# cOmBase.h

- What the linker left of removed functions in `cOmBase.cpp`: behind `setBreak` two that end with `sw a1, 0x5E8(a0)` and `sw a1, 0x5F0(a0)` (`setDamageEff`, `setBreakEff`: the type is the first argument),
  behind `isClip` one that ends with `sw v0, 0x5B8(a0)` (`setHard`: a fixed bit; with the number as an argument the result is in `$v1`). No function there ends with a store to `m_DamageSe` or `m_BreakSe`: a setter for the sounds in this header is refuted, as a function and as a method.
- `cOl18::Initialize` matches with such a setter of its own only (`initSe`, a GUESS). Without it one pair stays: `sh` to 0x5F4 and 0x5F6 change places. 14,000 orders of its statements, with the two setters
  or plain, and 1,440 forms with setters that take type, effect and sound did not give the pair.
