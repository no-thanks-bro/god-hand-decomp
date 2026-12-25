# classFADE (0x307208 to 0x3078dc)

Compiled with `-O0` (`docs/compiler.md`, column `opt` of `config/units.csv`), alone: the file before it (`espSys`) and the one behind it (`objId`) are `-O2`. Three functions match:

    u8 classFADE::status() { return m_Status; }                                       /* u8 at 0x1c */
    void classFADE::setOt(eOtType type, u32 no) { m_OtType = type; m_OtNo = no; }     /* 0x20, 0x24 */
    void classFADE::...() { }                                                         /* 0x3077b0 */

One `b` + `nop` pair more in the code = one `return` more in the source; a function without any has one pair already.

All functions but `move` are in `src/classFADE.cpp`; `move` matches too and waits for the inline function `bitCkTop` of `include/bit.h`: `process/parked/classFADE/move__9classFADE.cpp`.
The three inline functions behind the file are `stopCk`, `GP_INFO::GP_INFO`, `bitCkTop`, in this order: `Sys.h` is included before `gp.h`.

With `-g`, as the rest of the main program has it, `stopCk` no longer fits: 26 instructions, two `b` + `nop` more than the game (22); without `-g` the same source is equal. `start`, `kill`, `status`,
`setOt`, `init` and `GP_INFO::GP_INFO` fit both ways. So this file was perhaps compiled without `-g`, or the source of `stopCk` differs. Not settled.
