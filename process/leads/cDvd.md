# cDvd and cIDManager (both complete)

- cDvd: a test of an element of a member array that loads through a hoisted copy of the array's address = an inline function that takes the array (`IsUsed`). `cHeap::shrink` has a third parameter (16, not used).
- `Dir` (`cDir.h`) gives number and size of a file: `Dir.getFileNo(path, &p->fileSize, p->path)`; `Dir.search(path) != 0` is `FileExist`.
- cIDManager (complete): `IDSys` points to a static `ID_SYS` whose first member is the manager in use. `cIDParam.h` holds only `cIDWork` so far (0xAC bytes, constructor 0x309000): its owner, the
  file `cIDParam`, adds the members and `cIDParam` (0x2E0 bytes). The constructor clears 0x2E0 bytes from the start of the 0xAC of a work: read so in the code.
- fileLoad: the literals "cDir::sceDread End code" to "%s/%s" belong to a removed function behind `cDir::init` (frame 0x160); 0x583D80 (0x140 bytes) is its static `sce_dirent`.
