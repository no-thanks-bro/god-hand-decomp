# cMessage (0x2ae990 to 0x2b2438)

- Four classes in this order: `cMessage` (list of `MessScript`, up to 0x2af028), `cMessCommon` (static, 0x2af068 to 0x2af380), `cMessDrawFont` (0x2af3f8 to 0x2b1290: one line of text and its ruby), `MessScript` (from 0x2b12a0: drawing by `m_Kind`, then start and end).
- Complete with its data, in two files: `cMessage.cpp` (`Message` 0x3c23a4 and the object itself) and `cMessDrawFont.cpp` (from 0x2af068 on). `MessScriptEmpty` 0x5e7910 lies behind `SaveCam`, so it belongs to `file_2b2438`.
- `getFont()->` where a member of the font is stored and the font is used again.
- Loop over the words of a text: `while (1) { if (code) { if (end) break; } else { letter } code += getCodeSize(*code); }`, the letter in the `else`.
- `code >> 15` asks for a code, not `code & 0x8000`.
