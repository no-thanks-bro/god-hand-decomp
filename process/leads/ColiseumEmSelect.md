# ColiseumEmSelect (0x1f3580, 9,364 bytes): the list of the battles of the arena

- Complete. `SetStatus(int)`: a value that both arms of an `if` set alike (`reelNum = m_Entry.m_ReelNum;` twice) put `addiu $a0` in front of the other arguments.
- `ColiseumBattle` begins with the same 0x58 bytes (`ColiseumWork` with its constructor in `ColiseumEmSelect.h`, then `m_Flag`), and reads the table `g_ColiseumEntry` (0x3be8b0, defined here: a guess, it lies between the data of both files).
- `DogRace` (0x6280, made by `R000Init`) holds this class at 0x2A10 and the `JukeBox` at 0x61F0.
- `COL` (`CustomIDWork.h`) is passed in a register: no constructors; each member set by hand, or `rgba` at once.
- A whole file can be drafted in one process: all functions of the unit through `tools/funcasm.py FUNC --draft`, six at a time (19 seconds for 35), then one source in one go: 20 of 35 matched at the first compile.
