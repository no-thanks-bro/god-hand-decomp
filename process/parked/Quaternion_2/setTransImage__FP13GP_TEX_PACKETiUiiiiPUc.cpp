/* 99.2%: one row in another place. `h << 32` of the size (num << 32 in setTransClut) is worked out in front of the registers of BITBLTBUF: that brought it from 85%.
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
/* how many bytes a line of a picture has; 0: not known */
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
        return; \
    }
void setTransImage(GP_TEX_PACKET *pPacket, int psm, u32 tbp, int tbw, int w, int h, u8 *pImage) {
    int line;
    TEX_LINE_SIZE(line, psm, w);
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
    pPacket->image.tag.dma = DMA_TAG_CNT | 6;
    u64 hh = (u64)h << 32;
    pPacket->image.tag.vif[0] = VIF1_FLUSH;
    pPacket->image.tag.vif[1] = VIF1_DIRECT | 6;
    pPacket->image.regs.gif.data = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->image.regs.gif.addr = SCE_GIF_PACKED_AD;
    *(u64 *)&pPacket->image.regs.bitblt = SCE_GS_SET_BITBLTBUF(0, 0, 0, tbp, tbw, psm);
    pPacket->image.regs.bitblt.addr = SCE_GS_BITBLTBUF;
    pPacket->image.regs.trxPos.data = SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0);
    pPacket->image.regs.trxPos.addr = SCE_GS_TRXPOS;
    pPacket->image.regs.trxReg.data = w | hh;
    pPacket->image.regs.trxReg.addr = SCE_GS_TRXREG;
    pPacket->image.regs.trxDir.data = 0;
    pPacket->image.regs.trxDir.addr = SCE_GS_TRXDIR;
    pPacket->image.regs.imageGif.data = SCE_GIF_SET_TAG(qwc, 1, 0, 0, SCE_GIF_IMAGE, 0);
    pPacket->image.regs.imageGif.addr = 0;
    pPacket->image.image.dma = DMA_TAG_REF | (qwc) | DMA_ADDR(pImage);
    pPacket->image.image.vif[0] = VIF1_NOP;
    pPacket->image.image.vif[1] = VIF1_DIRECT | (qwc);
    pPacket->image.flushTag.dma = DMA_TAG_CNT | 2;
    pPacket->image.flushTag.vif[0] = VIF1_FLUSH;
    pPacket->image.flushTag.vif[1] = VIF1_DIRECT | 2;
    pPacket->image.flushGif.data = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->image.flushGif.addr = SCE_GIF_PACKED_AD;
    pPacket->image.texFlush.data = 0xFF;
    pPacket->image.texFlush.addr = SCE_GS_TEXFLUSH;
}
