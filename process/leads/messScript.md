# messScript (src/messScript.cpp, 0x2b2438 to 0x2b48a0)

- `MessScript` (`include/messScript.h`) is one message: a script of words of 16 bits. States: start codes, open, text, wait for a button, select, close. `runStartCode` reads the codes in front of the text, `runCode` those inside of it.
- `cMessage` keeps a list of them (`getWorkNum` counts those with the same `m_Group`); `setMessage` (0x2b21f0) and `setObj` (0x2b22e0) are methods of `MessScript` in the file before.
- The words behind 0xD100 are a text of 4 letters, "CORE" or "ROOM", then the number of the effect and the name of the object.
- Its .bss is `SaveCam` at 0x5e75b0 (a `cCamera`). `bad_alloc` at 0x44b1b0 begins its .rodata.
- Flags of `MessScript` are `int`: `~FLAG_...` is then loaded with one `addiu`.
- `moveWaitKey`: a member is loaded behind the store to a file variable, ours in front (the variable is a plain number, the member part of an object: the compiler takes them for independent) -> the variable is reached through an inline function that returns a reference.
- Cases with equal bodies, each written out with its `break` (`codeBgm`), leave their comparisons in the code; 13 cases with `return codeEnd();` stay apart when `default:` is the first case (`runCode`).
- `playVoice`: a member read into a local in front of the `if` puts `obj = NULL` at the top; the 0 in a register is the argument of an inline function.
- A `beqz` to a block of its own that gives 0: `if (!flag) return 0; if (a) return 0; return 1;` (`waitCutFrame`).
- `lh` for a member that is only stored again: an `int` local between (`moveSelect`). A limit with `lh` and `lhu` of the same member: the macro `LOOP_NO` or `? :` written out, never an inline function (`moveSelect2`).
- `lw v0; and v1,v0,..; dsrl v0,v0,6`: the old flag word in a local, `flagTest` of the local (`endClose`).
