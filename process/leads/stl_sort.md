# `sort()` for `NEAR_POINT` (0x2A8A08 to 0x2A9300, `src/cGameObj.cpp`): one difference is left in seven functions

- `searchNearPoint` and four of the eleven functions match since `__value_type()`, `__distance_type()` and `__iterator_category()` take `const Iter &` and go through `iterator_traits` (`stl_iterator.h`): the copy in the
  callers of `sort()` stands in memory then. `copy()` must not call them (`stl_copy.h` takes the types itself), else `sdeDir::read` does not match.
- The other seven (`__adjust_heap`, `__make_heap`, `sort_heap`, `__partial_sort`, `__introsort_loop`, `__insertion_sort`, `__unguarded_insertion_sort_aux`, 1,728 bytes) are written in `stl_algo.h` and differ in one thing only, once each:
  a structure of 8 bytes, aligned to 4, that is passed by value from a copy on the stack. Game: `lwu a3,4(sp); lwu v0,0(sp); dsll32 a3; or a3,v0`; ours: `ld a3,0(sp)`.
  They are declared as specialisations and stay `INCLUDE_INLINE`; the three `template ...;` lines behind them make the functions that only these seven call. All of these lines go when the seven match.
- The compiler: our `.rtl` has one `unspec 4` (load of 8 bytes that need not be aligned) for the argument, which becomes `ld` on the stack. The game has the general way in two parts, as if that instruction were not there for it.
- No other place of the game decides it: over main and all modules no function passes such a structure with `ld` from a copy on the stack, and only these seven pass it in two halves.
- Tried on a small function (`f(1, P(*i), 2)`, `P t = *i; f(1, t, 2)`, through an inline function): 31 forms of the type (constructor, copy constructor, base class and private member: goes by address; operators, template, nested,
  packed, union, bit field, array, const, volatile members: `ld`); a `volatile` object: `memcpy`; every word of the compiler's program as `-f`, `-fno-`, `-m`, `-mno-` alone (9,004): none gives the halves; the eight builds at hand: all `ld`.
