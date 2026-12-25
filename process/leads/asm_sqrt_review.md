# Review of `asm_sqrt.md`: is the assembly for the square root certain?

**Verdict: not refuted.** A second count and own tests, made to refute the note. The main session decides. Nothing in `include/`, `src/` or the checks was changed.

## Count, with an own script over every word of the code of all images
| | main | modules | all |
| --- | --- | --- | --- |
| `sqrt.s` | 155 | 11 | 166 |
| with the test (`c.eq.s` of the result with itself) | 55 | 10 | 65 |
| without | 100 | 1 (`r206`, 0x15e0) | 101, in 67 functions |

- "101 of 155" in the queue mixes two counts: it is 100 of 155 in main, 101 of 166 in all. The list of places in the note is right, also 0x33e6b8 (its test stands 12 instructions further down).
- It is one instruction, nothing constant stands around it. Registers: 31 different pairs, as an operand of the compiler gives them.
- Looked for as a refutation, not found: one in a delay slot, one away from the start of its line. **All 100 in main have two or more `nop` in front**, so each is the first instruction behind a label.
  Of the 55 with the test 5 have none. The place in `r206` (no `-g`) has none either.
- `rsqrt.s` does not occur in any function. The compiler has patterns for it, for a reciprocal root under `-ffast-math`; 0x1a7284 divides by a bare root and uses `div.s`.
- Both kinds stand in 0x1067b8, 0x1cd1a0, 0x2e2e00 and 0x2e7098. An option for a file cannot do that.

## Can the unchanged compiler leave the test out? (read in the code of `cc1plus` 1.36)
The place that writes the root and the test is 0x4c6698 to 0x4c6738. Two variables are asked there, the note has only one:
1. 0x5ffc44, 1 from the start: 0 would take the test away. It is read once and nowhere written, no table of options names it, and `-fno-math-errno` is refused as an invalid option. **Dead.**
2. 0x617b84, `-ffast-math`: 30 places read it, none writes it, only the table of options names it.

**A pragma the note does not know:** `#pragma mathwarn on|off`. It exists, is accepted in a source file and looked like the refutation. It only sets two switches for warnings (0x61a9e4 "software math library call", 0x61aa28 "constant promoted to
double"). Compiled: the test stays.

The compiler makes a root in one more place without a test: the absolute value of a complex number (0x547740). The front end offers no way there (`fabsf` of a complex value is an error), and it has two squares only; many places
have three, or no square at all (0x26a838: the root of a member).

About 30 C++ forms were compiled with the seven samples. All keep the test or become a call: `sqrtf` with `throw()`, `const`, `noreturn`; `mathwarn off`; a template, a macro, `({ })`, a static member, a pointer to the function, `__extension__`; the
double forms; guards `x < 0`, `x >= 0`; the result compared with itself before use. An own inline function named `sqrtf` replaces the builtin: no root at all.

## Twelve more functions, compiled with each form
`process/leads/asm_sqrt/samples2.cpp` (main, 11) and `samples_r206.cpp` (the only one of the modules).

| function | `asm volatile` | `asm` | `sqrtf` | `sqrtf`, `-ffast-math` |
| --- | --- | --- | --- | --- |
| `r206` 0x1570 (36) | **match** | 78% | 47% | 78% |
| 0x2db008 (47) | **match** | 96% | 30% | 96% |
| 0x26a838 (64) | **match** | 92% | 80% | 89% |
| `calcParabolaVector` (103, 3 roots) | **match** | 89% | 39% | 87% |
| 0x134cb0 (90) | 91% | 91% | 66% | 88% |
| 0x2abc30 (46) | 83% | 71% | 32% | 71% |
| 0x135040 (102) | 79% | 74% | 72% | 74% |
| 0x2ac878 (80) | 78% | 66% | 13% | 66% |
| 0x1c8930 (95) | 75% | 74% | 66% | 75% |
| 0x2ac6e0 (101) | 74% | 63% | 27% | 63% |
| 0x274d18 (95) | 54% | 54% | 49% | 54% |
| 0x15af30 (81) | 51% | 51% | 43% | 51% |

- **4 of 12 match, all with `asm volatile`, none with another form.** With the seven of the note: 11 of 19.
- The other eight are drafts (about five rounds for all together). They prove nothing for or against the helper; that their misses have nothing to do with the root was not shown.
- The sources were fitted with the helper in place, which favours it. Counter-check for `r206`: the same 60 spellings were compiled with each form. Helper: match. `asm`: at best 78%. `-ffast-math`: at best 78%.

## The form of the helper
| form | of the seven samples |
| --- | --- |
| `f32 r; asm volatile("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r;` | 7 |
| the same with `x` as result too, or with a `"memory"` clobber | 7 |
| one operand for both (`"+f"`, `"0"`) | 6 |
| parameter `const f32 &` | 3 |
| a macro with `({ })` | 1 |
| `asm` without `volatile`, with a `"memory"` clobber | 1 |
| `asm` without `volatile` | 0 |
| result through a reference | 0 |

So: `volatile`, an inline function, the argument by value, two operands. This decides the open point of the note about `"+f"`. Whether the result has a variable of its own cannot be told.
**Name:** none found. The texts of the main program with "sqrt" in them are only `sqrtf`; the modules were not searched. A name we give is a guess and has to be marked so.

## Reasons on both sides
- For the assembly: no switch of the compiler reaches the test for part of a file; both kinds stand in one function; the instruction is a wall for the order of the others, which only `volatile` gives; 11 functions of different files match.
- Against: a single instruction is weak evidence by itself, unlike a block; 48 of the 67 functions were never compiled; the compiler can write this instruction, only not without the test; the public headers of the console's
  SDK are not here, so whether one of them has such a function is unknown. If one had, it would be assembly there too.
- Not excluded by a proof: a later pass that removes the test. No form was found that causes it.
