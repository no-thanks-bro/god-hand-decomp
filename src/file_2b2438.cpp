#include "include_asm.h"
#include "cSnd.h"
#include "stageData.h"
#include "types.h"

/* GUESS: a text on the screen that is driven by a script of 16-bit words. The game shows no class for it. */
struct MessScript {
    u8 field_0x00[0x10];    /* 0x00 */
    int m_Frame;            /* 0x10 frames since the text began to grow */
    u32 m_Flag;             /* 0x14 */
    int field_0x18;         /* 0x18 */
    int field_0x1c;         /* 0x1C */
    int field_0x20;         /* 0x20 */
    u8 field_0x24[0xD];     /* 0x24 */
    u8 field_0x31;          /* 0x31 */
    u8 field_0x32[0x2];     /* 0x32 */
    int field_0x34;         /* 0x34 */
    s16 field_0x38;         /* 0x38 */
    u8 field_0x3a[0x2];     /* 0x3A */
    u8 field_0x3c;          /* 0x3C */
    u8 field_0x3d[0x2F];    /* 0x3D */
    f32 field_0x6c;         /* 0x6C */
    u8 field_0x70;          /* 0x70 */
    u8 field_0x71[0x1B];    /* 0x71 */
    u16 *m_pScript;         /* 0x8C the command that is running; its arguments follow it */
    u8 field_0x90[0x4];     /* 0x90 */
    s16 field_0x94;         /* 0x94 */
    s16 field_0x96;         /* 0x96 */
    f32 m_ScaleX;           /* 0x98 GUESS: which of the two is X */
    f32 m_ScaleY;           /* 0x9C */
    f32 m_Rate;             /* 0xA0 */
    u8 field_0xa4;          /* 0xA4 */
    u8 field_0xa5[0xF];     /* 0xA5 */
    int field_0xb4;         /* 0xB4 */
    int field_0xb8;         /* 0xB8 */
};

extern "C" {

int func_002CB778(cSnd *snd, int no);
int func_002B2A88(MessScript *mess);
void func_002B4428(MessScript *mess, int kind, u32 *data);
int func_002B4518(MessScript *mess, int kind);
void func_002B4528(MessScript *mess, const char *name);
void func_002B4560(MessScript *mess);
void func_002B4598(MessScript *mess);
void func_002B45C8(MessScript *mess);
void func_002B45E0(MessScript *mess, int n);

INCLUDE_ASM(func_002B2438);

INCLUDE_ASM(func_002B2500);

void func_002B2580(MessScript *mess) {
}

INCLUDE_ASM(func_002B2588);

INCLUDE_ASM(func_002B2638);

int func_002B2A30(MessScript *mess) {
    mess->field_0x70 = 0;
    mess->field_0xa4 = 0;
    func_002B2A88(mess);
    return 0;
}

int func_002B2A58(MessScript *mess) {
    mess->field_0x70 = 1;
    mess->field_0xa4 = 0;
    func_002B2A88(mess);
    return 0;
}

INCLUDE_ASM(func_002B2A88);

int func_002B2AE8(MessScript *mess) {
    mess->field_0x70 = 2;
    mess->field_0x18 = 0;
    mess->field_0xa4 = 2;
    mess->field_0x3c = 0;
    return 0;
}

INCLUDE_ASM(func_002B2B08);

int func_002B2B78(MessScript *mess) {
    mess->field_0x70 = 2;
    mess->field_0x18 = 0;
    mess->field_0xa4 = 4;
    mess->field_0x94 = mess->m_pScript[1];
    mess->field_0x96 = 0;
    mess->field_0x3c = 0;
    return 0;
}

INCLUDE_ASM(func_002B2BA8);

INCLUDE_ASM(func_002B2BD8);

INCLUDE_ASM(func_002B2C98);

int func_002B2D08(MessScript *mess) {
    mess->field_0x34 = 1;
    return 0;
}

INCLUDE_ASM(func_002B2D18);

INCLUDE_ASM(func_002B2D28);

INCLUDE_ASM(func_002B2D88);

INCLUDE_ASM(func_002B2E80);

int func_002B2F38(MessScript *mess) {
    mess->field_0x6c = mess->m_pScript[1] / 100.0f;
    return 0;
}

int func_002B2F68(MessScript *mess) {
    return 0;
}

int func_002B2F70(MessScript *mess) {
    return 0;
}

int func_002B2F78(MessScript *mess) {
    return 0;
}

int func_002B2F80(MessScript *mess) {
    func_002B45E0(mess, mess->m_pScript[1]);
    return 0;
}

int func_002B2FA8(MessScript *mess) {
    return 0;
}

int func_002B2FB0(MessScript *mess) {
    mess->field_0x31 = mess->m_pScript[1];
    mess->m_Flag |= 0x200;
    return 0;
}

int func_002B2FD0(MessScript *mess) {
    return 0;
}

int func_002B2FD8(MessScript *mess) {
    mess->field_0x38 = mess->m_pScript[1];
    return 0;
}

int func_002B2FF0(MessScript *mess) {
    return 0;
}

int func_002B2FF8(MessScript *mess) {
    return 0;
}

int func_002B3000(MessScript *mess) {
    return 0;
}

int func_002B3008(MessScript *mess) {
    mess->field_0x3c = mess->m_pScript[1];
    return 0;
}

int func_002B3020(MessScript *mess) {
    mess->m_Flag |= 0x4000;
    return 0;
}

int func_002B3038(MessScript *mess) {
    mess->m_Flag |= 4;
    return 0;
}

int func_002B3050(MessScript *mess) {
    func_002B4528(mess, (const char *)&mess->m_pScript[1]);
    return 0;
}

INCLUDE_ASM(func_002B3078);

void func_002B3158(MessScript *mess) {
    mess->m_Frame = 0;
    mess->m_Flag |= 8;
    mess->m_ScaleX = 0.0f;
    mess->m_ScaleY = 0.0f;
    mess->m_Rate = 0.0f;
    func_002B45C8(mess);
}

int func_002B3190(MessScript *mess) {
    mess->m_Frame++;
    mess->m_Rate = mess->m_Frame * mess->m_Frame / 36.0f;
    f32 t = mess->m_Frame / 6.0f;
    mess->m_ScaleY = mess->m_ScaleX = t * 2.0f - mess->m_Rate;
    return mess->m_Frame == 6;
}

int func_002B31F8(MessScript *mess) {
    if (mess->field_0x1c != 0) {
        return func_002CB778(&Snd, mess->field_0x20);
    }
    return 1;
}

void func_002B3230(MessScript *mess) {
    mess->m_Flag |= 0x10;
}

INCLUDE_ASM(func_002B3240);

INCLUDE_ASM(func_002B3338);

INCLUDE_ASM(func_002B33D8);

INCLUDE_ASM(func_002B3460);

INCLUDE_ASM(func_002B34D8);

INCLUDE_ASM(func_002B39B0);

INCLUDE_ASM(func_002B3A38);

INCLUDE_ASM(func_002B3AD0);

int func_002B3B40(MessScript *mess) {
    int n = (s16)(mess->m_pScript[1] + 1);
    if (mess->field_0x96 < n) {
        mess->field_0x96 = n;
    }
    return 0;
}

INCLUDE_ASM(func_002B3B70);

INCLUDE_ASM(func_002B3BE0);

INCLUDE_ASM(func_002B3C20);

INCLUDE_ASM(func_002B3CF8);

INCLUDE_ASM(func_002B3D70);

INCLUDE_ASM(func_002B3EC8);

INCLUDE_ASM(func_002B4028);

INCLUDE_ASM(func_002B4188);

INCLUDE_ASM(func_002B41F0);

INCLUDE_ASM(func_002B4228);

INCLUDE_ASM(func_002B42F0);

void func_002B4390(MessScript *mess) {
    func_002B4560(mess);
}

INCLUDE_ASM(func_002B43B0);

INCLUDE_ASM(func_002B4428);

int func_002B4518(MessScript *mess, int kind) {
    return mess->field_0xb4 == kind;
}

void func_002B4528(MessScript *mess, const char *name) {
    func_002B4428(mess, 1, SearchCameraData(name));
}

void func_002B4560(MessScript *mess) {
    if (func_002B4518(mess, 1)) {
        func_002B4598(mess);
    }
}

void func_002B4598(MessScript *mess) {
    if (mess->field_0xb8 != 1) {
        mess->field_0xb8 = 1;
    }
}

void func_002B45B0(MessScript *mess) {
    if (mess->field_0xb8 == 1) {
        mess->field_0xb8 = 0;
    }
}

void func_002B45C8(MessScript *mess) {
}

void func_002B45D0(MessScript *mess) {
}

void func_002B45D8(MessScript *mess) {
}

void func_002B45E0(MessScript *mess, int n) {
}

void func_002B45E8(MessScript *mess) {
}

void func_002B45F0(MessScript *mess) {
}

INCLUDE_ASM(func_002B45F8);

INCLUDE_ASM(func_002B4690);

INCLUDE_ASM(func_002B46F0);

INCLUDE_ASM(func_002B4768);

INCLUDE_ASM(func_002B47C8);

INCLUDE_ASM(func_002B4850);

INCLUDE_ASM(func_002B4880);

}
