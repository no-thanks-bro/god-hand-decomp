#include "esp19.h"
#include "cCamera.h"
#include "dbEffErr.h"
#include "display.h"
#include "eekernel.h"
#include "libgraph.h"
#include "rnd.h"
#include "string.h"
#include "vec.h"

cVec s_Sample; /* the light on the screen, z: its distance; below 0: it was looked at already. GUESS: the name */
static bool s_IsUsed; /* an effect of this kind has moved */
static bool s_IsVisible = false; /* the light is not behind anything */
static f32 s_Alpha = 0.0f;
static u16 s_Depth;
static int s_SampleNum; /* so many places around the light are looked at, too */
static u16 s_DepthBuf[16] __attribute__((aligned(16)));
/* the same variable for code that reads members again behind it. GUESS: the name */
inline int &SampleNum() { return s_SampleNum; }

enum {
    PIC_W = 512,
    PIC_H = 448,
    DEPTH_NUM = 16, /* the depths that are read, beside each other */
    PARTS_MAX = 20
};

int esp19::setup(tagEFF_PARAM *pParam) {
    m_EffType = (u8)m_pEst->m_ParamI[0];
    m_EffNo = (u8)m_pEst->m_ParamI[1];
    SampleNum() = m_pEst->m_ParamI[2];
    EST_FILE *pEst = EspSys.getEst(m_EffType, m_EffNo + 1);
    if (!pEst) {
        printEffErr(this, "esp19:EFF_NO[%d:%d] invalid ", m_EffType, m_EffNo);
        return 0;
    }
    if (pEst->m_Magic != EST_MAGIC) {
        printEffErr(this, "esp19:EFF_NO[%d:%d] invalid EST data(old version?)", m_EffType, m_EffNo);
        return 0;
    }
    s_IsVisible = false;
    s_Alpha = 0.0f;
    s_SampleNum = 0;
    s_IsUsed = false;
    return 1;
}

void esp19::update() {
    espBase::update();
    int *pFile = (int *)EspSys.getEst(m_EffType, m_EffNo + 1);
    if (!pFile) {
        printEffErr(this, "esp19:EFF_NO[%d:%d] invalid ", m_EffType, m_EffNo);
        return;
    }
    if (*pFile != EST_MAGIC) {
        printEffErr(this, "esp19:EFF_NO[%d:%d] invalid EST data(old version?)", m_EffType, m_EffNo);
        return;
    }
    s_IsUsed = true;
    pFile++;
    int num = *pFile;
    pFile += 3;
    EST_DATA *pEst = (EST_DATA *)pFile;
    cVec pos = getLocalTranslation();
    cVec center(PIC_W / 2, PIC_H / 2, 0.0f);
    cVec first;
    cVec light(0.0f, 0.0f, 0.0f);
    sceVu0ApplyMatrix(light, CamWork()->m_ScreenMtx, pos);
    f32 rate = 1.0f / light.w;
    sceVu0ScaleVectorXYZ(light, light, rate);
    s_Depth = (int)light.z;
    light.x += DISPLAY_W / 2 - 0x800;
    light.y += PIC_H / 2 - 0x800;
    if (s_Depth <= 0xFFF0) {
        s_Depth += 5;
    }
    light.z = light.w;
    s_Sample = light;
    cVec way = center - light;
    if (!s_IsVisible) {
        s_Alpha -= 0.05f;
    }
    if (s_Alpha < 0.0f) {
        s_Alpha = 0.0f;
        return;
    }
    if (num > PARTS_MAX) {
        num = PARTS_MAX;
    }
    for (int i = 0; i < num; i++, pEst++) {
        espBase *pEsp = (espBase *)PullEspLast((eEspId)pEst->m_EspId);
        if (pEsp) {
            tagEFF_PARAM param;
            param.m_Color = m_Color;
            param.m_Color.a = s_Alpha;
            m_RandSeed = irand();
            pEsp->init(0, pEst, &param, m_EffId, m_pOwner, 0, m_OwnerId, m_ParamFlag, m_DataType, 0, m_RandSeed, 0);
            if (!pEsp->setup(&param)) {
                pEsp->kill();
            } else {
                cVec place = pEsp->getLocalTranslation();
                if (i == 0) {
                    first = place;
                    pEsp->setLocalTranslation(light);
                } else {
                    f32 part = (place.x - first.x) / (PIC_W / 2 - first.x);
                    place = light + way * part;
                    pEsp->setLocalTranslation(place);
                }
                pEsp->setPatNum(1);
            }
        }
    }
}

void esp19::Trans() {
}

/* Looks at the depths of the picture: is the light behind something? GUESS: the name */
void checkEsp19Light() {
    bool isVisible = false;
    s_IsUsed = false;
    s_IsVisible = false;
    if (s_Sample.x > 1.0f && s_Sample.x < PIC_W - 1 && s_Sample.y > 1.0f && s_Sample.y < PIC_H - 1 && s_Sample.z > 0.0f) {
        sceGsStoreImage image;
        s8 places[] = {-2, 2, -5, 5, -8, 7};
        int x = (int)(s_Sample.x - DEPTH_NUM);
        int y = (int)s_Sample.y;
        int cut = 0; /* so many of the depths lie outside of the picture */
        if (x < 0) {
            cut = -x;
        }
        if (x > PIC_W - DEPTH_NUM) {
            cut = x - (PIC_W - DEPTH_NUM);
        }
        if (x < 0) {
            x = 0;
        }
        if (x > PIC_W) {
            x = PIC_W;
        }
        if (y < 0) {
            y = 0;
        }
        if (y > PIC_H) {
            y = PIC_H;
        }
        memset(s_DepthBuf, 0, sizeof(s_DepthBuf));
        int middle = DEPTH_NUM / 2;
        middle -= cut;
        sceGsSetDefStoreImage(&image, DISP_DEPTH_ADDR, DISPLAY_W / 64, SCE_GS_PSMZ16S, x, y, DEPTH_NUM - cut, 1);
        FlushCache(WRITEBACK_DCACHE);
        u32 mask = sceGsPutIMR(sceGsGetIMR() | 0x400); /* no interrupt at each line of the picture meanwhile */
        int result = sceGsExecStoreImage(&image, (u128 *)s_DepthBuf);
        sceGsPutIMR(mask);
        if (result != -1) {
            if (s_Depth >= s_DepthBuf[middle]) {
                s_IsVisible = true;
                isVisible = true;
                s_Alpha += 0.2f;
                if (s_Alpha > 1.0f) {
                    s_Alpha = 1.0f;
                }
            }
            if (isVisible) {
                int num = s_SampleNum;
                if (num > (int)ARRAY_NUM(places)) {
                    num = ARRAY_NUM(places);
                }
                for (int i = 0; i < num; i++) {
                    int no = places[i] + middle;
                    int diff = x - no;
                    if (diff < 0) {
                        continue;
                    }
                    if (diff <= PIC_W && s_DepthBuf[no] > s_Sample.z) {
                        s_Alpha -= 0.02f;
                    }
                }
            }
        }
    }
    s_Sample.z = -1.0f;
}

bool isEsp19Used() {
    return s_IsUsed;
}
