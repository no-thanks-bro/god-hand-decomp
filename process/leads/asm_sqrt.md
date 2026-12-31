# `sqrt.s` without a test: evidence for a helper of the original programmers

**State: proposed, not decided, not in `include/`.** A second agent could not refute it: `asm_sqrt_review.md`. Samples: `process/leads/asm_sqrt/samples.cpp`, seven functions, 219 instructions, all match.

    inline f32 Sq(f32 x) {
        f32 r;
        asm volatile("sqrt.s %0, %1" : "=f"(r) : "f"(x));
        return r;
    }

101 places in 67 functions have a `sqrt.s` with no test behind it (list below). A script that looks only at the next four instructions counts one more: 0x33e6b8, where the test of `sqrtf(2.0f)` stands further down.

## 1. The game shows it
- 4 functions hold **both kinds**, so it is no option and no other compiler for a file. The test stands mostly where the argument comes from a call such as `capVu0LengthSq`, the bare one where a sum of products is written out.
- The bare instruction is a **wall for the order of the others**: in `MtxGetScaleVec` the three sums and roots stand strictly one after the other, no load of the second sum is above the first root. With an instruction of its own the
  compiler mixes them (the third column below); with an `asm volatile` it does not.
- All in main have two `nop` in front (one has a third, from the branch before). They are not a part of the block: the one place in the modules (0x1570 of `r206`), which are compiled without `-g`, has none. They come from the label of a line.

## 2. C++ does not give it (build 1.36, compiled, `-O2 -g`)
- `sqrtf`, `__builtin_sqrtf`: always the test and the call, also for `x * x`, `x * x + y * y`, `fabsf(x)`, a constant, an argument compared with 0 before, a result converted to `int`.
- `sqrt`, `__builtin_fsqrt`: calls (with `double`). `sqrtf` declared with `__attribute__((const))`, `__attribute__((pure))`, `throw()`: still the test.
- The compiler knows no other name for a root: `sqrt`, `sqrtf`, `sqrtl`, `__builtin_sqrt*`, `__builtin_fsqrt`; the ones for this processor (`__builtin_p...`) are for integers.
- Only `-ffast-math` was found to take the test away. The program names the address of its flag 30 times in its code, each time to read it, and once in the table of the options: so no pragma or attribute was found that could set it for one function.
- The same samples with each form:

| function | `asm volatile` | `asm` | `sqrtf` with `-ffast-math` |
| --- | --- | --- | --- |
| `capVu0Acos` (15) | **match** | 60% | 67% |
| `MtxGetScaleVec` (40) | **match** | 45% | 40% |
| 0x2c0cb0 (25) | **match** | 92% | match |
| 0x2c0c28 (33) | **match** | 97% | 97% |
| 0x1f8550 (32) | **match** | 88% | 94% |
| 0x1f8810 (35) | **match** | 72% | 77% |
| 0x2daf68 (39) | **match** | 97% | 97% |

  The source was fitted with the first form only (about 3 tries for the three shape tests), so the other two columns are a comparison, no proof by themselves.

## 3. The label
An `asm` does get the label of its line: the front end writes a line for it like for every statement. It is lost when the result goes straight into a fixed register: `return Sq(a);` of a function that is not inline, or `f(Sq(a), b)`.
With a local (`f32 r = Sq(a);`), an `if` or a member it is there. 12 ways to write the helper make no difference; a macro with `({ })` never has the label.
So in the game a local or an inline function stands between the root and a call: `f32 y = Sq(1.0f - x * x); return capVu0Atan2(y, x);`.

## 4. Open, for the one who tries to refute it
- `"=f"(r) : "f"(x)` and `"+f"(x)` give the same in `capVu0Acos` and `MtxGetScaleVec`; 39 places with two different registers speak for the first.
- Compiled were seven functions of 67; not one of the large ones, and not 0x1570 of `r206`. In 0x2abc30 the loop with the root is right, the rest is not.
- The name of the function is not known.

## Where
- `Quaternion_2`: MtxInitRotAxis
- `cArea`: capVu0Acos__Ff, cArea::hitCheckCircle, cArea::hitCheckCircle
- `cCamera`: LineSphere
- `cCollisionScroll`: cCollisionScroll::checkSphereFace, cCollisionScroll::checkSphereSolid (2)
- `cCollisionSolidManage`: cCollisionSolidManage::pushSphereSphere, cCollisionSolidManage::pushBoxBox, cCollisionSolidManage::pushSphereBox
- `cCollisionSolidManage`: func_00134CB0, func_00135040, func_00134E18
- `cEm00`: throwBomb, cEm00::turnPartsToPlayer, func_0026A018, setGotoAwayDanger, moveHang, R1_arenaMoveToPlayer, R1_step, R1_waitAndStep, moveSwing (4), R1_damagePulled
- `cEm00`: throwBomb, func_00274D18, cEm00::moveEm64Look, setGotoAwayDanger, moveHang, R1_arenaMoveToPlayer, R1_step, R1_waitAndStep, moveSwing (4), R1_damagePulled
- `cEm63`: cEm63::moveSwing
- `cEmManage`: SearchTarget
- `cEmManage`: searchNearTarget
- `cEma2`: cEma2::moveHang
- `cEma5`: cEma5::moveHang
- `cEma6`: cEma6::moveHang
- `cGameObj`: func_002A87E8 (2)
- `cIDBase`: cIDBase::setPosAnim, cIDBase::getPosLine, cIDBase::getPosCurve
- `cMc`: AddWind__5ClothRC4cVecfT1f
- `cModel`: cModel::selectLight
- `cObjSimple`: cObjSimple::moveBust, cObjSimple::moveRing (2)
- `cOm52`: func_001A70D8 (2)
- `cOmBase`: calcParabolaVector__7cOmBaseR4cVecRC4cVecT2ff (3)
- `cOmThrow`: cOmThrow::R1_discard, cOmThrow::R1_fall, cOmThrow::R1_throw
- `cOmWeapon`: cOmWeapon::R1_throw, cOmWeapon::R1_shot, cOmWeapon::R1_jump (3), cOmWeapon::R1_shotAbove (and 1 with the test), cOmWeapon::R1_homing2 (2), cOmWeapon::R1_homing (2), cOmWeapon::R1_throwPL
- `cPlCamera`: cPlCamera::calcFixedAngle, cPlCamera::calcNormal (2)
- `cSceAtManager`: cSceHitArea::hitCheckSphere, cSceHitArea::hitCheckCircle
- `cSnd_2`: cSnd::MoveBgmHit
- `cSubScr`: drawCircleLine__FPC4cVecT0fUi (2)
- `esp02`: func_002E2E00 (and 1 with the test)
- `esp03`: esp03::update (4)
- `esp04`: func_002E7098 (and 1 with the test)
- `esp37`: esp37::update (2)
- `clothMove`: ClothHitJoint (and 1 with the test), ClothHitLine (3), ClothHitLink (3), func_00104010 (5)
- `modules/r206/r206`: func_00001570
- `mtx`: MtxGetScaleVec__FR4cVecRC7cMatrix (3)
- `pl00`: func_00123160 (2), R1_run
- `pl00`: pl00::moveAlpha (2), func_0010C5A8
- `setScrollFlagScrollLayer`: hitCkSphere, hitCkCylinderY, hitCkBox (3), hitCkCylinder (3)
