# cTaskManager

- 0x2d5070 (a constructor that does nothing, for an element of 8 bytes: array [450][2] in 0x1508f8) and 0x2d5080 (width and height of a TEX0 register: bits 26 and 30) are not of this file:
  its first literal is at 0x44d198 and its constructor at 0x2d50c0. They are the rest of a file that was nearly all removed (leftovers from 0x2d5020), `file_2d5070`; its name is open, by the order of the files between `cSpline` and `cTaskManager`.
- `cSceTaskManager` has no written destructor (a written one stands behind `__tf15cSceTaskManager`), `cTaskManager` has an inline one.
- Leftovers not written: three behind `getFreeNo`, two behind `cTaskWork::change` (surely its forms with an argument, 44 bytes each like those of `execute`), six behind the destructor, two at the end.
- `move` of `cTaskWork` has one `goto`: the shared end (state, `WaitSema`) written twice is not joined, also not through an inline function; a flag and an inline test give other branches.
