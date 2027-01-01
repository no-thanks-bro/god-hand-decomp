/* Sixth look (1 January 2027), from the dumps (-da), not from more forms.
   NEW, compiled and compared: ALL 32 functions of Quaternion_2 match as ONE file (data too: 6 of 6), with the u64 form below, when the only declaration its caller sees says void:
       void setTexTim2(...) {
           void setTransImage(GP_TEX_PACKET *pPacket, int psm, u32 tbp, int tbw, int w, int h, u8 *pImage);      <- inside the function, none at the top of the file
           ...
   This compiler says nothing when a function defined later in the same file has another result than a declaration inside an earlier function (at the top of the file it is an error, "ambiguates old declaration").
   So no file border is needed, and .bss stays right. But nothing in the game shows this line: like the `goto` and the local `mode` it is a FAKE, and the function is not solved by it. The main session decides whether it goes in.
   The value returned may be written as SCE_GS_TEXFLUSH, `return pPacket->image.texFlush.addr;`, `return .. = SCE_GS_TEXFLUSH;`, a local, or the result of an inline setter: all match, each needs `mode`. u32 and long long do not match.
   Excluded by the dumps:
   - Conditions with dead arms (step (a)) cannot give a void function the second user of $2. One level of them goes at each clean-up: the innermost before .combine, the next one between .greg and .flow2, so in front of the second
     scheduling. (The sentence "the condition does live until the last jump pass" further down holds only for three levels or more.) Three levels do reach it, but leave their load or compare in the text or need a value in $25; none of 168
     forms matches, and nobody would write them.
   - .flow2 also takes out every instruction whose result is not read. What is left behind the last store for the second scheduling can therefore only be a USE, or something that is in the text. As far as is known (the source of the compiler is not at hand) only a function's own result gives
     a USE of $2; reload turns `li $2, 63` into it because the register is marked as the result.
   - A result that is never set: it lives through the whole function, gets $25, and `move $2, $25` is in the text (83.8%).
   - The caller with u64 and a result that is tested, kept, added or used as the condition of a loop (10 forms): at most 82.64%. A test behind the call ends the block there; then, probably, `daddu $a3, $v0` has one instruction
     less waiting for it and no longer stands first. The game's order needs a write of $2 behind the call in the same block that the call itself does not make: void.
*/
/* Fifth look (1 January 2027): compiled again with the present headers, the u64 form below still matches (126 of 126), its caller setTexTim2 still needs void. Both sides were tried once more, on what was open:
   The caller: 22 return types (numbers, f32, u128, structs of 0 to 176 bytes, packed, with and without members): only void, f32 and a struct with one f32 match. With u64: no help from an inline wrapper (void, u64, int, without a return),
       a cast to void, a result kept in a local, or 432 combinations of types of Tim2CalcBufWidth, tbw, its parameter and setTransClut (none above 82.64%).
   Step (a) is done, no form matches as void (about 2,700): conditions behind the packet with dead arms. One dead assignment in the arm: nothing is left of it; two or more: the condition does live until the last jump pass
       (so the idea works), but what it tests then lies in a register of its own ($25 for size) and the li stays last. A condition that is worked out late has the priority of the li's, so it is born before $2 is free.
       Also: conditions on the stored 63, on a variable with it, on a global; a loop left by break; the function as a method; inline helpers that return the register, a struct in a register or nothing (their result leaves no trace).
   What follows, if the reading of the compiler is right: the first scheduling of the plain void form is already the game's (tag, then texFlush.addr as the store that ends two registers). Only the second one differs, so the second user
       of $2 exists only behind the dealing out of registers and is gone in the text. The one thing found that does this is a result register. Then the function has a result and its caller was compiled with a
       declaration that says void: two files, step (b). Looked into on the same day: both halves match, but the order of .bss speaks against
       the border (process/leads/Quaternion.md, "Border at 0x15e510"). The result itself (63, and the local `mode`) is still unexplained, so this is a conclusion by exclusion and not a proof. Nothing else is left to try with more forms.
   Fourth look (31 December 2026), at the callers and not at more forms. The contradiction has a cause on each side:
   (1) setTexTim2 shows a call that does not set $2, at two places. The first variable loaded behind the call (`ld $v0, 0($s3)`) lies in $2; when the call sets $2, local-alloc gives it $3 and the constants $2 (read in the
       .lreg dumps of both forms; probable reason: it lets a life begin one instruction early while it deals out the registers). And `daddu $a3, $v0` (tbw) stands first among the arguments; with a result it comes third (probable
       reason, not traced: without a result the next write of $2 behind the call is one more instruction that waits for it). So setTexTim2 is not fitted to void.
   (2) setTexTim2Fast DOES tell for setTransImageFast: with u64 or int it falls from MATCH to 82.14%, at the same places. (That it does not tell, further down, is about setTransImage, which it does not call.)
   (3) setTransImageFast itself: MATCH as void and as a u64 or int function without a return, 96.30% with the returned constant. It has the same packet macros, and its li 0x3F is the last one, as void gives it. So the macros are right;
       what setTransImage and setTransClut have more comes from what differs: the switch in front, the label behind the packet that `default` jumps to, and the rest of a loop over pieces (num is worked out and not used here).
   Next steps named then ((a) is done, see above):
   (a) for void: a condition behind the packet whose arm changes something used before (`if (..) { h -= num; pImage += size; }`, what a loop over pieces leaves). Such an arm should be dead only for flow, and the jump over nothing
       should stay until the last jump pass, behind the second scheduling, which takes it out with the instruction that sets its condition. If that one writes $2 it is the second user of the li. The "conditions whose arms are dead"
       below were gone before the first scheduling; use arms that change a parameter or a local that is read earlier. In the game only pPacket ($t8) and constants still lie in a register at the end, so the condition can hold little else.
   (b) a file border at 0x15e510, with the function declared void in the file before and defined with a result: .rodata neither shows nor excludes it (0x41ee9c, filled up to 0x41eea0, needed for the jump table anyway), and .text of
       the units is aligned to 8 only, so it shows nothing either. No evidence for it: do not split the file for this alone.
   The notes before: */
/* 100% by itself (31 December 2026), but only with a result that its caller refutes: `u64`, returned at the end: SCE_GS_TEXFLUSH; not set for an unknown psm. setTransClut stands in src/ in this form, marked FAKE.
   Why it cannot land: setTexTim2 matches only when this function is `void` (or f32) for it; with u64, s64 or int it falls to 82.64% (the call then sets $2; about 1,900 forms of setTexTim2 tried, none better than 0.83).
   setTexTim2Fast does not tell, and setTexTim2 does not tell for setTransClut. No sign of a file boundary between setTexTim2Fast and this function (no filling in .text).
   What the two changes do (found with 250 to 1000 forms per second, process/tools/mini_trans.py):
   (1) `return 63` as u64 makes a second `li $2`, which reload turns into a USE of $2: the second user of the li that the readers looked for. With int the modes differ and the second li stays.
   (2) That li lengthens the lives by one (0x50000006: 8 / 27 against 12 / 40 of the row of BITBLTBUF). `u64 mode` = the constant part of the image's GIF tag, set at the top beside `height`, puts its li in front
       of the `lui` of 0x50000006: 8 / 26, right again. A local for the whole tag, or for the whole TRXREG, does not do it.
   Still open: what gives in a void function a user of $2 behind the last store that takes no place in the first scheduling. void with `height` alone: 99.15% of the instructions, only the li late; void with `mode` too: 93%.
   Tried in this round for void, about 49,000 forms: every access (member, pointer, reference, index, walking pointer, builder class, helpers by value and by reference, helpers that return the value), constants in locals of
   u64 / u32 / int at every place, orders of the statements, loops that run once, the C compiler (cc1 of the same build: the same code, no difference for void).
   To get past the default without setting $2 only `goto` works; a helper that returns bool, 0 or -1 and an unset local give other code.
   The notes of the readers before this:
99.2%: one row in another place. `h << 32` of the size (num << 32 in setTransClut) is worked out in front of the registers of BITBLTBUF: that brought it from 85%.
   Left: `li 0x3F` (SCE_GS_TEXFLUSH) stands right behind the two constants that are stored twice (0x11000000, 0xE), ours last. The scheduler puts a constant there when two instructions wait for it, or when it is
   set first in the text; with a variable set first its store comes in front of the first tag (the last statement of the text goes first, because pPacket ends there), in the game as the second one.
   Excluded: a function that returns int (with -fpermissive), return of the constant, loops that run once, every place of the variable and of the shift, a second equal store.
   From the dumps: ours is right up to the first scheduling. In the second one (after the registers are dealt out) the li has one instruction that depends on it, the game needs two and the same priority: an instruction
   behind the store that sets, clobbers or uses $2 and leaves no code (a copy of a register to itself, a CLOBBER, a USE). Refuted too: return type int, u64, f32, bool, pointer, class without a value; a returned constant;
   a local struct of bit fields or of two numbers, used or not; loops around the end or the whole; empty loops behind the end.
   31 December: int / u64 / pointer / f32 without a return value measured again (also `return;` with -fpermissive): the compiler leaves no USE and no CLOBBER of $2 behind, same 99.2%. `return` of the constant as u64 puts
   the li in the right place, but the parameters then get other registers (94%). texFlush written as the second statement: 71 to 75%.
   Second reader: `u64 flush = SCE_GS_TEXFLUSH;` in front of the first statement (or of qwc), stored by the last one, gives all places of the li and all registers right; only the first two stores are exchanged (99.24%).
   In the first scheduling the store that ends the life of two registers (pPacket and its value) goes first as soon as its value is ready. The game has the tag's store in front of it: either the li is the last one there
   (then the second scheduling needs the second user described above), or pPacket does not end at that store.
   Third reader (process/tools/sched.py prints both schedulings by cycles): (1) the game's order is reached whole, only $v0, $v1, $a3 exchanged between 0x3F, 0x10000006 and the GIF tag (91.3%), when texFlush.addr is
   written as the first statement, `u64 dma = DMA_TAG_CNT | 6;` behind it and tag.dma = dma as the last: then both early stores end pPacket or a value. For the registers 0x3F needs a third use that flow still counts
   (3 / 13 against 2 / 10 and 2 / 12). (2) A second equal store does not count: flow takes dead stores out before it counts; written first and last it gives the 99.21% with the two stores exchanged. (3) The
   constant returned (u64): both schedulings right, but the move into $2 lies between two stores and lengthens 0x50000006 past the row of BITBLTBUF (8 / 27 against 12 / 40), so the parameters move: 89.7%; 80 orders of
   the terms and places of the two values change nothing. (4) Excluded too: a class without members or with one or two, with or without constructor, returned; a value never set, returned; conditions behind the end whose arms
   are dead (gone before the first scheduling); do { } while (0) around the start, the end or all (33 to 75%).
   Set at the top of the function (`u64 addr = SCE_GS_TEXFLUSH;` beside `line`, stored in front of the others, tag.dma last): the value gets no register, reload loads it into $v0 in front of its store: 99.21% too, all registers right, li last. */
/* how many bytes a line of a picture has; of another kind: on to the end */
#define TEX_LINE_SIZE(size, psm, w) \
    switch (psm) { \
    case SCE_GS_PSMCT32: \
    case SCE_GS_PSMCT24: \
    case SCE_GS_PSMZ32: \
    case SCE_GS_PSMZ24: \
        size = (w) * 4; \
        break; \
    case SCE_GS_PSMCT16: \
    case SCE_GS_PSMCT16S: \
    case SCE_GS_PSMZ16: \
    case SCE_GS_PSMZ16S: \
        size = (w) * 2; \
        break; \
    case SCE_GS_PSMT8: \
    case SCE_GS_PSMT8H: \
        size = w; \
        break; \
    case SCE_GS_PSMT4: \
    case SCE_GS_PSMT4HL: \
    case SCE_GS_PSMT4HH: \
        size = (w) / 2; \
        break; \
    default: \
        goto end; \
    }

u64 setTransImage(GP_TEX_PACKET *pPacket, int psm, u32 tbp, int tbw, int w, int h, u8 *pImage) {
    int line;
    TEX_LINE_SIZE(line, psm, w);
    {
        u32 all = line * h;
        u32 max = (0x80000 - line) / (u32)line * line;
        u32 size;
        u32 num;
        if (all < max) {
            num = (all + line - 1) / line;
            size = all;
        } else {
            num = (max + line - 1) / line;
            size = max;
        }
        u32 qwc = (size + 15) >> 4;
        u64 height = (u64)h << 32;
        u64 mode = SCE_GIF_SET_TAG(0, 0, 0, 0, SCE_GIF_IMAGE, 0);
        GP_TRANS_TAG(pPacket->image);
        pPacket->image.regs.gif.data = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
        pPacket->image.regs.gif.addr = SCE_GIF_PACKED_AD;
        *(u64 *)&pPacket->image.regs.bitblt = SCE_GS_SET_BITBLTBUF(0, 0, 0, tbp, tbw, psm);
        pPacket->image.regs.bitblt.addr = SCE_GS_BITBLTBUF;
        pPacket->image.regs.trxPos.set(SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0), SCE_GS_TRXPOS);
        pPacket->image.regs.trxReg.data = w | height;
        pPacket->image.regs.trxReg.addr = SCE_GS_TRXREG;
        pPacket->image.regs.trxDir.set(0, SCE_GS_TRXDIR);
        pPacket->image.regs.imageGif.data = SCE_GIF_SET_TAG(qwc, 1, 0, 0, 0, 0) | mode;
        pPacket->image.regs.imageGif.addr = 0;
        GP_TRANS_IMAGE(pPacket->image, pImage, qwc);
        GP_TRANS_FLUSH(pPacket->image, VIF1_FLUSH);
        return SCE_GS_TEXFLUSH;
    }
end:;
}

