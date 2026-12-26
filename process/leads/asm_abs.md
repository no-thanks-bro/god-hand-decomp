# `abs.s` as a wall for the order of the others: a helper of the programmers, beside `fabsf`

**State: evidence for the helper, five functions in five files match with it and with nothing else. To be refuted by a second agent; the main session decides.** Not in `include/`, not landed.

The helper, built like `fpuSqrt` of `fpu.h`, which stands beside `sqrtf` in the same way:
`inline f32 fpuAbs(f32 x) { f32 r; __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x)); return r; }`

| function | `fabsf` | loop that runs once | the helper without `volatile` | the helper |
| --- | --- | --- | --- | --- |
| `cEmad::checkEnter` (0x28e580), 145 instructions | 97.24% | MATCH | 97.24% | MATCH |
| `cSceAtManager::hitCheckUnit` (0x2c1ae0), 121 | 97.52% | 99.18%, one `nop` too many | 97.52% | MATCH |
| `cOm5d::R1_hide`, 256 | 96.88% | 97.28%, one `nop` too many | 96.88% | MATCH (`m_IsUp`, `m_Timer`, `m_ModelFlag`, `m_OmFlag` in this order) |
| `esp22::drawOne` (0x2f34b0), 577 | 99.48% | MATCH | 97.24% | MATCH |
| `esp35::setup`, 74 | 93.24% | 96.00%, one `nop` too many | 93.24% | MATCH |
| `searchNearPoint`, 217 (open for other reasons) | 90.32% | not tried | not tried | 94.93%: `abs.s` stands where the game has it |
| `esp35::Trans`, 79 | MATCH | 98.75% | not tried | MATCH |
| `cBgm::MoveTrack`, 275 | MATCH | 91.52% | not tried | 99.27% |

- **The loop that runs once is refuted as the explanation.** A loop note aligns the next label to 8, however far away it is; three of the five have that label at an address that is not a multiple of 8. In the two others
  the label is aligned by chance. All its forms do the same: `do { } while (0)` around a `return`, around an assignment in an inline function, in a macro, as a statement in the function.
- `fabsf` was tried in the test, in a local, in an inline function, with the constant on the left, nested, `x < 0 ? -x : x`, `if (x < 0)`, `__builtin_fabsf`, and with `tools/permute.py` (`esp35::setup`).
- The compiler keeps the order only at a loop note, a call, a branch, a label or a volatile `asm`. In `esp35::setup` two loads of members that have nothing to do with the number stay behind it: it is a border for everything, not a matter of the number's own cost.
- Against it: `cBgm::MoveTrack` matches only with `fabsf`. So both were used, as for the square root.
- The files in `asm/` hold 39 `abs.s` in 21 files. Not written yet: `DogRace` (2), `IK`, `cArea` (2), `cCamera` (2), `cCockRader` (3), `cIDBase` (6), `cOl21` (2), `cOm4f`, `cOmThrow` (2), `esp08`, `esp18`, `espWork`, `file_1038e0` (2).
- Two more functions with the same `nop` too many behind the loop, both still open for other reasons: `esp08::draw` (0x2eaf70) and `esp18::Trans` (0x2f02b8); with the helper that place is right.
- Until it is decided: `fpuAbs` of `fpu.h` is the loop, marked FAKE. If the helper comes, it takes the place of the loop, the mark goes, and the three parked functions above land.
