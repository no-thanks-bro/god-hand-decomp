# The films: `cMovie` (0x2b48a0), `cMoviePlayer` (0x2d36e8)

- `src/cMovie.cpp` is written but for `cMovie::Move` (`process/parked/cMovie/`). `ALLOC::clear`, `Alloc` and `Free` are inline functions defined at the end of the file: they come behind the initialiser.
- `cMoviePlayer` (0xAC bytes, our name, `include/cMoviePlayer.h`) is 0x2d36e8 on, now counted to `cSpline`: surely a file of its own, its literals begin with "pObj NULL" (0x44d160). Members and names of the functions are in the header; `isUse()` is `if (m_Ply) return 1; return 0;` with `u8`.
- `mwply.h`: the library (`mwPly...`). 0x346848 gives the state, 0x345ec8 stops, 0x345f48 (handle, 0 or 1) pauses, 0x345b88 asks for the pause, 0x3443c8 destroys: by use only, not named yet.
- Leftovers not written: two behind `Start` (`27bd0130`, `27bd0010`), four behind `MoveEndCk` (`27bd0010` three times, `27bd0020`); the first with the big frame surely uses the text "MFS:%08x.%08x" (0x44b260), a film from memory.
- Border of the player, for the next look: the leftovers between 0x2d36e8 and `cSpline::setBasePoint` stand at 0x2d3708 and 0x2d42d0 / 0x2d42d8; the literals of `cSpline` begin with `bad_alloc` (0x44d150) and "pObj NULL" (0x44d160) follows at once,
  so `bad_alloc` can belong to the player's file and 0x2d3200 to 0x2d36e8 can be a file without literals. Not proven yet; `config/units.csv` is unchanged.
