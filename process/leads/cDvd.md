# cDvd (complete) and cIDManager

- cDvd: a test of an element of a member array that loads through a hoisted copy of the array's address = an inline function that takes the array (`IsUsed`). `cHeap::shrink` has a third parameter (16, not used).
- `Dir` (`cDir.h`) gives number and size of a file: `Dir.getFileNo(path, &p->fileSize, p->path)`; `Dir.search(path) != 0` is `FileExist`.
- `cIDManager`: 0x00 32 pairs of pointers {data, textures}, one for each `eIdData` (0x21 = none of them, the packed data at 0x7479F4); 0x100 100 records {`eIdData`, `eIdNo`, `cIDWork *`, s8 number, u8 used};
  0x740 number of records; 0x744 640 `cIDWork` of 0xAC bytes (constructor 0x309000); 0x1B544 number of works in use. 0x2ACE48 takes works, 0x2ACF30 gives the last ones back, 0x2ACD78 is `getTexAddr` for the
  data, 0x2ACE28 `getTexAddr` with `eIdData` 1. The object is static, 0x5CB3B0. 0x747A0C is the language (int).
- fileLoad: the literals "cDir::sceDread End code" to "%s/%s" belong to a removed function behind `cDir::init` (frame 0x160); 0x583D80 (0x140 bytes) is its static `sce_dirent`.
