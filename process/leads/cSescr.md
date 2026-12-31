# cSescr (0x2c84b0 on)

- Complete with its data. Two borders found on the way: a jump table lies on 16 bytes, so a `.rodata` that begins 8 bytes off and holds a table belongs to two files
  (`effEvent` + `alphaReg`), and a `.data` with a table on 8 bytes cannot begin 4 bytes off (`cMessage` + `cMessDrawFont`).
