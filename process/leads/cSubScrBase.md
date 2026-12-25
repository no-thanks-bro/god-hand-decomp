# cSubScrBase: first complete file of main

- Pattern for a file: `#include <new>` first (its "bad_alloc" is the first literal of 346 files), then the header of the class. The virtual table stands in `.rodata` between the literals,
  the type function and then the inline functions of the class behind the ordinary functions; `__ti...` has no file.
- The last plain store of a function comes first in the game's code: `m_a = 0; m_b = 0; m_c = 0;` gives c, a, b. So the first store in the code is the last statement.
- Slots 0 to 5 of all sub screens: `init`, `open`, `close`, `move`, `control`, `trans` (`move` calls `cIDBase::move`, `trans` calls `cIDBase::trans`; `control` reads the pad). The nine derived classes have the same names.
- Open leftovers behind `__tf11cSubScrBase`: `sb $a3, 0x5C($a0)` (an odd number of instructions, writes the third cursor) and an empty one. Not written.
- `check_headers.py` calls the inline functions that the linker removed (`isLocked`, `isHidden`) contradictions: in main they are none.
