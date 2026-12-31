# `file_31d6e8` (0x31d6e8 to 0x31da48)

- A file of its own behind `scroll_set`: its literals begin with "bad_alloc" (0x450f10), then ">", " ", "%s\n", "out of memory". Its functions were removed; left are three of the allocator of the C++ library (`include/stl_alloc.h`) and the initialiser of `DebugParam` (0x755bc0).
- Open: the removed functions, so the leftovers behind `refill` and the initialiser; the block 0x755a40 to 0x755bc0 belongs to `crt0` (its arguments).
- `_S_chunk_alloc` with `p->_M_free_list_link = *list` gives 95.33% with build 1.36 and MATCH with the copy `ee-gcc2.95.3-136-late-loads`: `_S_start_free`, a plain static `char *`, is loaded again after a store to a member. Here `*(_Obj **)p = *list` (marked FAKE) matches with build 1.36.
  The header was written from memory, not from the published source, so it is no proof that the library's own line has the member; the published header of 2.95.3 would decide it (`docs/compiler.md`, "Late loads").
  Two functions of the C library (`atexit`, `printf`) show the same without this doubt: `process/leads/late_loads.md`.
- Its literals are complete now (`printWords`). `INCLUDE_DATA` stands only for the order of the allocator's static members in `.data`: the game has `_S_free_list` first (0x3c4030), then the oom handler (0x3c4070),
  `_S_start_free`, `_S_end_free`, `_S_heap_size`; ours has the handler first and the list last. Then set its `.bss` in `config/sections.csv` to 0x755bc0 (`DebugParam`).
