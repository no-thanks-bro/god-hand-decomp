# cDvd and cIDManager: read completely, not written yet

- `cDvd.h` has all members. 0x201290 (start of the next request): moves the requests to the front, sorts them by `priority` (`REQUEST tmp` on the stack, 0x88 bytes), then `m_pReading = m_Request` and 0x201840
  (`ADXF_OpenAfs`, `ADXF_Seek`, `ADXF_ReadNw`). 0x200AC0 init, 0x200B20 move (switch over `m_Step`), 0x200B88 read into given memory, 0x200DF8 like `ReadAlloc` but gives the size back in place of taking one,
  0x200F50 cancel(id), 0x201018 cancel all, 0x2011B0 wait for the running one, 0x201228 clear a request, 0x201250 idle, 0x201718 reading, 0x201788 new number, 0x2017A8 free request,
  0x2018D0 status, 0x2018F0 end of a request (`cHeap::shrink`), 0x201960 check of the disc, 0x2019F8 its result, 0x201A00 wrong disc, 0x201A50 drive is ready.
- `Dir` (`cDir.h`) gives number and size of a file: `Dir.getFileNo(path, &p->fileSize, p->path)`; `Dir.search(path) != 0` is `FileExist`.
- `cIDManager`: 0x00 32 pairs of pointers {data, textures}, one for each `eIdData` (0x21 = none of them, the packed data at 0x7479F4); 0x100 100 records {`eIdData`, `eIdNo`, `cIDWork *`, s8 number, u8 used};
  0x740 number of records; 0x744 640 `cIDWork` of 0xAC bytes (constructor 0x309000); 0x1B544 number of works in use. 0x2ACE48 takes works, 0x2ACF30 gives the last ones back, 0x2ACD78 is `getTexAddr` for the
  data, 0x2ACE28 `getTexAddr` with `eIdData` 1. The object is static, 0x5CB3B0. 0x747A0C is the language (int).
- fileLoad: the literals "cDir::sceDread End code" to "%s/%s" belong to a removed function behind `cDir::init` (frame 0x160); 0x583D80 (0x140 bytes) is its static `sce_dirent`.
