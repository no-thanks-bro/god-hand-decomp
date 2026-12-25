# messScript (src/file_2b2438.cpp, 0x2b2438 to 0x2b48a0)

- `MessScript` (`include/messScript.h`) is one message: a script of words of 16 bits. States: start codes, open, text, wait for a button, select, close. `runStartCode` reads the codes in front of the text, `runCode` those inside of it.
- `cMessage` keeps a list of them (`getWorkNum` counts those with the same `m_Group`); `setMessage` (0x2b21f0) and `setObj` (0x2b22e0) are methods of `MessScript` in the file before.
- The words behind 0xD100 are a text of 4 letters, "CORE" or "ROOM", then the number of the effect and the name of the object.
- Its .bss is `SaveCam` at 0x5e75b0 (a `cCamera`); `config/sections.csv` still counts it to `cMessage`. `bad_alloc` at 0x44b1b0 begins its .rodata.
- 10 functions are parked in `process/parked/file_2b2438/`, each with the next idea.
- Flags of `MessScript` are `int`: `~FLAG_...` is then loaded with one `addiu`.
