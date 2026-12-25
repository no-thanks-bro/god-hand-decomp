#include "cGame.h"
#include "include_asm.h"
#include "cFont.h"
#include "packet.h"
#include "Sys.h"

void *cFont::allocPacket(u32 size) {
    u8 *pPacket = m_pPacket;
    u8 *pNext = pPacket + size;
    if (pNext >= m_pPacketEnd) {
        m_pPacket = m_pPacketEnd;
        return NULL;
    }
    m_pPacket = pNext;
    u32 used = pNext - m_Packet[Sys.m_FrameNo & 1];
    if (used > m_PacketMax) {
        m_PacketMax = used;
    }
    return pPacket;
}

INCLUDE_ASM(func_002A4FA0);

INCLUDE_ASM(func_002A4FD8);

void cFont::setColor(u32 color) {
    struct COLOR_PACKET {
        PACKET_HEAD head;
        PACKET_REG rgbaq;
    };
    COLOR_PACKET *pPacket = (COLOR_PACKET *)allocPacket(sizeof(COLOR_PACKET));
    if (pPacket) {
        f32 q = 1.0f;
        pPacket->head.setDma(2);
        pPacket->head.setGif(SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
        pPacket->rgbaq.set(SCE_GS_SET_RGBAQ(color & 0xFF, color >> 8 & 0xFF, color >> 16 & 0xFF, color >> 24 & 0xFF, *(u32 *)&q), SCE_GS_RGBAQ);
    }
}

INCLUDE_ASM(func_002A53A8);

INCLUDE_ASM(func_002A58A0);

INCLUDE_ASM(func_002A58D8);

INCLUDE_ASM(func_002A5930);

INCLUDE_ASM(func_002A5998);

INCLUDE_ASM(func_002A5AD0);

INCLUDE_ASM(func_002A5B00);

INCLUDE_ASM(func_002A5B18);

INCLUDE_ASM(func_002A5BB8);

INCLUDE_ASM(func_002A5D40);

INCLUDE_ASM(func_002A5D80);

INCLUDE_ASM(func_002A5EC0);

INCLUDE_ASM(gameLoop__5cGame);

INCLUDE_ASM(func_002A67D0);

INCLUDE_ASM(setReleaseActiveHeap__5cGamei);

INCLUDE_ASM(isReleaseActiveHeap__5cGame);

INCLUDE_ASM(func_002A6C78);

INCLUDE_ASM(func_002A6CA8);

INCLUDE_ASM(func_002A6DA8);

INCLUDE_ASM(func_002A6FF8);

INCLUDE_ASM(func_002A71B0);

INCLUDE_ASM(func_002A71F0);

INCLUDE_ASM(free__t8cManager1Z14cCollisionUnit);

INCLUDE_ASM(func_002A72C8);

INCLUDE_ASM(func_002A7308);

INCLUDE_ASM(func_002A7318);
