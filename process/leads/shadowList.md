# The tables of the shadows (0x3c3f58 to 0x3c4070)

- `HUMAN_SHADOWLIST` (0x3c3f68) and its neighbours 0x3c3f58, 0x3c3fb0, 0x3c3ff8: entries of 8 bytes, a size (`f32`), a number of a part, two more numbers; the last entry is {0, 0xFF, 1, 0xFF}. Used by `cEm00`, `cObjSimple` and the enemies, not by `pad`.
- 0x3c4030: 0x40 bytes of zeros, used by the sound code and by 0x31d850: not a shadow table, its file is open.
- They stand between the data of `pad` (ends at 0x3c3f50; 8 more bytes of zeros have no user) and of `scroll_set`. The two files without code there, `literals_450e90` and `literals_450ea0`, have only the text of `<new>`:
  the tables are entered for the first one. That is a guess, nothing tells the two apart.
- To do: a source file with the tables (a header with the type of the entry, `cShadow...`), when the type is clear from its users.
