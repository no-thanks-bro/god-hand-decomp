# classFADE (0x307208 to 0x3078dc)

Compiled with `-O0` (`docs/compiler.md`, column `opt` of `config/units.csv`), alone: the file before it (`espSys`) and the one behind it (`objId`) are `-O2`. Three functions match:

    u8 classFADE::status() { return m_Status; }                                       /* u8 at 0x1c */
    void classFADE::setOt(eOtType type, u32 no) { m_OtType = type; m_OtNo = no; }     /* 0x20, 0x24 */
    void classFADE::...() { }                                                         /* 0x3077b0 */

One `b` + `nop` pair more in the code = one `return` more in the source; a function without any has one pair already.

Complete. `bitCkTop` and `stopCk` return `bool`: with `u8` the first lacked `andi; daddu`, the second had two jumps too many.
The three inline functions behind the file are `stopCk`, `GP_INFO::GP_INFO`, `bitCkTop`, in this order: `Sys.h` is included before `gp.h`.
