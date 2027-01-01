#include <new>
#include "emCloth.h"
#include "cObj.h"
#include "mtx.h"

/* The cloth of the enemies: for each kind its joints and the shapes of the body that it stays out of.
   Em56Other and Em52Other: for a model that is not the enemy itself */
static u8 Em50Parts[] = { 36, 37, 38, 39 };
static u8 Em50Parent[] = { 0xFF, 36, 0xFF, 38 };
static u8 Em50Child[] = { 37, 0xFF, 39, 0xFF };
static f32 Em50AngleLimit[] = { 0.17453292f, 0.2617994f, 0.17453292f, 0.2617994f };
static f32 Em50WindPhase[] = { 0.0f, 0.0f, 2.4f, 2.4f };
static f32 Em50WindScale[] = { 1.0f, 1.0f, 1.0f, 1.0f };

static u8 Em14Parts[] = { 29, 30, 31, 32, 33 };
static u8 Em14Parent[] = { 0xFF, 29, 30, 31, 32 };
static u8 Em14Child[] = { 30, 31, 32, 33, 0xFF };
static f32 Em14AngleLimit[] = { 0.34906584f, 0.34906584f, 0.34906584f, 0.34906584f, 0.34906584f };
static f32 Em14WindPhase[] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
static f32 Em14WindScale[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

static u8 Em1cParts[] = { 30, 31, 32, 33, 34, 35, 36, 37, 38, 39 };
static u8 Em1cParent[] = { 0xFF, 30, 31, 32, 33, 0xFF, 35, 36, 37, 38 };
static u8 Em1cChild[] = { 31, 32, 33, 34, 0xFF, 36, 37, 38, 39, 0xFF };
static f32 Em1cAngleLimit[] = {
    0.34906584f, 0.34906584f, 0.34906584f, 0.34906584f, 0.34906584f, 0.34906584f, 0.34906584f, 0.34906584f, 0.34906584f, 0.34906584f
};
static f32 Em1cWindPhase[] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
static f32 Em1cWindScale[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

static u8 Em70Parts[] = { 31, 32, 33, 34, 35, 36 };
static u8 Em70Parent[] = { 0xFF, 31, 32, 33, 34, 35 };
static u8 Em70Child[] = { 32, 33, 34, 35, 36, 0xFF };
static f32 Em70AngleLimit[] = { 1.5707964f, 1.5707964f, 1.5707964f, 1.5707964f, 1.5707964f, 1.5707964f };
static f32 Em70WindPhase[] = { 0.0f, 0.5235988f, 1.0471976f, 2.0943952f, 2.6179938f, 3.1415927f };
static f32 Em70WindScale[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

static u8 Em56Parts[] = { 29, 30, 31, 32, 33, 34, 35, 36 };
static u8 Em56Parent[] = { 0xFF, 29, 30, 0xFF, 32, 33, 0xFF, 0xFF };
static u8 Em56Child[] = { 30, 31, 0xFF, 33, 34, 0xFF, 0xFF, 0xFF };
static f32 Em56AngleLimit[] = { 0.2f, 0.3f, 0.4f, 0.2f, 0.3f, 0.4f, 0.2f, 0.2f };
static f32 Em56WindPhase[] = { 0.0f, 0.0f, 0.0f, 2.0f, 2.0f, 2.0f, 1.0f, 3.0f };
static f32 Em56WindScale[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

static u8 Em56OtherParts[] = { 32, 33, 34, 35, 36, 37, 38, 39 };
static u8 Em56OtherParent[] = { 0xFF, 32, 33, 0xFF, 35, 36, 0xFF, 0xFF };
static u8 Em56OtherChild[] = { 33, 34, 0xFF, 36, 37, 0xFF, 0xFF, 0xFF };
static f32 Em56OtherAngleLimit[] = { 0.2f, 0.3f, 0.4f, 0.2f, 0.3f, 0.4f, 0.3f, 0.3f };
static f32 Em56OtherWindPhase[] = { 0.0f, 0.0f, 0.0f, 2.0f, 2.0f, 2.0f, 1.0f, 3.0f };
static f32 Em56OtherWindScale[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

static u8 Em23Parts[] = { 37, 38, 39, 40 };
static u8 Em23Parent[] = { 0xFF, 37, 38, 39 };
static u8 Em23Child[] = { 38, 39, 40, 0xFF };
static f32 Em23AngleLimit[] = { 0.4f, 0.4f, 0.4f, 0.4f };

static u8 Em66Parts[] = { 4, 5, 6 };
static u8 Em66Parent[] = { 0xFF, 4, 5 };
static u8 Em66Child[] = { 5, 6, 0xFF };
static f32 Em66AngleLimit[] = { 0.4f, 0.4f, 0.4f };

static u8 Em42Parts[] = { 30, 31, 32, 33, 34, 35, 36, 37, 38, 39 };
static u8 Em42Parent[] = { 0xFF, 30, 31, 32, 33, 34, 35, 36, 37, 38 };
static u8 Em42Child[] = { 31, 32, 33, 34, 35, 36, 37, 38, 39, 0xFF };
static f32 Em42AngleLimit[] = { 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f };
static f32 Em42WindPhase[] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
static f32 Em42WindScale[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

static u8 Ema0Parts[] = { 32, 33, 34, 35, 36, 37, 38, 39, 40, 41 };
static u8 Ema0Parent[] = { 0xFF, 32, 0xFF, 34, 0xFF, 36, 0xFF, 0xFF, 0xFF, 0xFF };
static u8 Ema0Child[] = { 33, 0xFF, 35, 0xFF, 37, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
static f32 Ema0AngleLimit[] = { 0.3f, 0.3f, 0.3f, 0.3f, 0.3f, 0.3f, 0.15f, 0.15f, 0.3f, 0.15f };
static f32 Ema0WindPhase[] = { 0.0f, 0.0f, 0.2f, 0.2f, 0.4f, 0.4f, 0.6f, 0.8f, 1.0f, 1.2f };
static f32 Ema0WindScale[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

static u8 Em52Parts[] = { 33, 34, 35, 36, 37, 38 };
static u8 Em52Parent[] = { 0xFF, 33, 34, 0xFF, 36, 37 };
static u8 Em52Child[] = { 34, 35, 0xFF, 37, 38, 0xFF };
static f32 Em52AngleLimit[] = { 0.15f, 0.2f, 0.3f, 0.15f, 0.2f, 0.3f };
static f32 Em52WindPhase[] = { 0.0f, 0.0f, 0.0f, 0.2f, 0.2f, 0.2f };
static f32 Em52WindScale[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

static u8 Em52OtherParts[] = { 32, 33, 34, 35, 36, 37, 38, 39, 40, 41 };
static u8 Em52OtherParent[] = { 0xFF, 32, 33, 0xFF, 35, 36, 0xFF, 0xFF, 0xFF, 0xFF };
static u8 Em52OtherChild[] = { 33, 34, 0xFF, 36, 37, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
static f32 Em52OtherAngleLimit[] = { 0.15f, 0.2f, 0.3f, 0.15f, 0.2f, 0.3f, 0.2f, 0.2f, 0.2f, 0.2f };
static f32 Em52OtherWindPhase[] = { 0.0f, 0.0f, 0.0f, 0.2f, 0.2f, 0.2f, 0.4f, 0.6f, 0.8f, 1.0f };
static f32 Em52OtherWindScale[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

static u8 Em44Parts[] = { 31, 32, 33, 34, 35, 36, 37, 38 };
static u8 Em44Parent[] = { 0xFF, 31, 0xFF, 33, 0xFF, 35, 0xFF, 37 };
static u8 Em44Child[] = { 32, 0xFF, 34, 0xFF, 36, 0xFF, 38, 0xFF };
static f32 Em44AngleLimit[] = { 0.6981317f, 0.6981317f, 0.6981317f, 0.6981317f, 0.6981317f, 0.6981317f, 0.6981317f, 0.6981317f };
static f32 Em44WindPhase[] = { 0.0f, 0.0f, 2.0f, 2.0f, 1.0f, 1.0f, 3.0f, 3.0f };
static f32 Em44WindScale[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

static CLOTH_COLLISION Em50Collision[] = {
    { CLOTH_COLLISION::BALL, 18, 18, 1.0f, 0.24f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { CLOTH_COLLISION::BALL, 22, 22, 1.0f, 0.24f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) }
};

static CLOTH_COLLISION Em14Collision[] = {
    { CLOTH_COLLISION::BALL, 18, 18, 1.0f, 0.11f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { CLOTH_COLLISION::BALL, 18, 19, 0.33f, 0.11f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { CLOTH_COLLISION::BALL, 18, 19, 0.66f, 0.11f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { CLOTH_COLLISION::BALL, 19, 19, 1.0f, 0.11f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) }
};

static CLOTH_COLLISION Em1cCollision[] = {
    { CLOTH_COLLISION::BALL, 3, 2, 0.5f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { CLOTH_COLLISION::BALL, 2, 2, 1.0f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { CLOTH_COLLISION::BALL, 1, 1, 1.0f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { CLOTH_COLLISION::BALL, 18, 18, 1.0f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { CLOTH_COLLISION::BALL, 22, 22, 1.0f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) }
};

static CLOTH_COLLISION Em70Collision[] = {
    { CLOTH_COLLISION::BALL, 3, 2, 0.7f, 0.13f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { CLOTH_COLLISION::BALL, 2, 2, 0.33f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) }
};

static CLOTH_COLLISION Em56Collision[] = {
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.05f, cVec(0.0f, 0.12f, 0.08f), cVec(0.0f, 0.12f, 0.08f) },
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.06f, cVec(0.0f, 0.08f, 0.08f), cVec(0.0f, 0.08f, 0.08f) },
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.055f, cVec(0.0f, 0.03f, 0.08f), cVec(0.0f, 0.03f, 0.08f) },
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.08f, cVec(0.0f, 0.06f, 0.04f), cVec(0.0f, 0.06f, 0.04f) }
};

static CLOTH_COLLISION Em56OtherCollision[] = {
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.05f, cVec(0.0f, 0.12f, 0.08f), cVec(0.0f, 0.12f, 0.08f) },
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.06f, cVec(0.0f, 0.08f, 0.08f), cVec(0.0f, 0.08f, 0.08f) },
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.055f, cVec(0.0f, 0.03f, 0.08f), cVec(0.0f, 0.03f, 0.08f) },
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.08f, cVec(0.0f, 0.06f, 0.04f), cVec(0.0f, 0.06f, 0.04f) }
};

static CLOTH_COLLISION Em42Collision[] = {
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.1f, cVec(0.0f, 0.1f, 0.1f), cVec(0.0f, 0.01f, 0.01f) },
    { CLOTH_COLLISION::BALL, 3, 3, 1.0f, 0.1f, cVec(0.0f, 0.1f, 0.04f), cVec(0.0f, 0.1f, 0.04f) },
    { CLOTH_COLLISION::BALL, 3, 3, 1.0f, 0.1f, cVec(0.0f, 0.0f, 0.01f), cVec(0.0f, 0.0f, 0.01f) },
    { CLOTH_COLLISION::BALL, 2, 2, 1.0f, 0.19f, cVec(0.0f, 0.03f, 0.02f), cVec(0.0f, 0.03f, 0.02f) },
    { CLOTH_COLLISION::BALL, 5, 5, 1.0f, 0.18f, cVec(0.0f, -0.01f, 0.01f), cVec(0.0f, -0.01f, 0.01f) },
    { CLOTH_COLLISION::BALL, 11, 11, 1.0f, 0.18f, cVec(0.0f, -0.01f, 0.01f), cVec(0.0f, -0.01f, 0.01f) },
    { CLOTH_COLLISION::BALL, 6, 6, 1.0f, 0.13f, cVec(0.0f, -0.03f, 0.03f), cVec(0.0f, -0.03f, 0.03f) },
    { CLOTH_COLLISION::BALL, 12, 12, 1.0f, 0.13f, cVec(0.0f, -0.03f, 0.03f), cVec(0.0f, -0.03f, 0.03f) }
};

static CLOTH_COLLISION Ema0Collision[] = {
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.075f, cVec(0.0f, 0.06f, 0.02f), cVec(0.0f, 0.06f, 0.02f) },
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.075f, cVec(0.0f, 0.02f, 0.02f), cVec(0.0f, 0.02f, 0.02f) },
    { CLOTH_COLLISION::BALL, 3, 3, 1.0f, 0.055f, cVec(0.0f, 0.01f, 0.0f), cVec(0.0f, 0.01f, 0.0f) },
    { CLOTH_COLLISION::BALL, 2, 2, 1.0f, 0.09f, cVec(0.0f, 0.195f, -0.03f), cVec(0.0f, 0.195f, -0.03f) },
    { CLOTH_COLLISION::BALL, 5, 5, 1.0f, 0.09f, cVec(-0.03f, -0.015f, 0.0f), cVec(-0.03f, -0.015f, 0.0f) },
    { CLOTH_COLLISION::BALL, 11, 11, 1.0f, 0.09f, cVec(0.03f, -0.015f, 0.0f), cVec(0.03f, -0.015f, 0.0f) }
};

static CLOTH_COLLISION Em52Collision[] = {
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.075f, cVec(0.0f, 0.06f, 0.02f), cVec(0.0f, 0.06f, 0.02f) },
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.075f, cVec(0.0f, 0.02f, 0.02f), cVec(0.0f, 0.02f, 0.02f) },
    { CLOTH_COLLISION::BALL, 3, 3, 1.0f, 0.055f, cVec(0.0f, 0.01f, 0.0f), cVec(0.0f, 0.01f, 0.0f) },
    { CLOTH_COLLISION::BALL, 2, 2, 1.0f, 0.09f, cVec(0.0f, 0.195f, -0.03f), cVec(0.0f, 0.195f, -0.03f) },
    { CLOTH_COLLISION::BALL, 5, 5, 1.0f, 0.09f, cVec(-0.03f, -0.015f, 0.0f), cVec(-0.03f, -0.015f, 0.0f) },
    { CLOTH_COLLISION::BALL, 11, 11, 1.0f, 0.09f, cVec(0.03f, -0.015f, 0.0f), cVec(0.03f, -0.015f, 0.0f) }
};

static CLOTH_COLLISION Em52OtherCollision[] = {
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.075f, cVec(0.0f, 0.06f, 0.02f), cVec(0.0f, 0.06f, 0.02f) },
    { CLOTH_COLLISION::BALL, 4, 4, 1.0f, 0.075f, cVec(0.0f, 0.02f, 0.02f), cVec(0.0f, 0.02f, 0.02f) },
    { CLOTH_COLLISION::BALL, 3, 3, 1.0f, 0.055f, cVec(0.0f, 0.01f, 0.0f), cVec(0.0f, 0.01f, 0.0f) },
    { CLOTH_COLLISION::BALL, 2, 2, 1.0f, 0.09f, cVec(0.0f, 0.195f, -0.03f), cVec(0.0f, 0.195f, -0.03f) },
    { CLOTH_COLLISION::BALL, 5, 5, 1.0f, 0.09f, cVec(-0.03f, -0.015f, 0.0f), cVec(-0.03f, -0.015f, 0.0f) },
    { CLOTH_COLLISION::BALL, 11, 11, 1.0f, 0.09f, cVec(0.03f, -0.015f, 0.0f), cVec(0.03f, -0.015f, 0.0f) }
};

void EmClothInit(eObjId id, cObj *pObj, PEN_INFO *pen, CLOTH_INFO *cloth) {
    if (pObj && pen && cloth) {
        switch (id) {
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            cloth->m_Num = sizeof(Em50Parts);
            cloth->m_pParts = Em50Parts;
            cloth->m_pLink[0] = 0;
            cloth->m_pLink[1] = 0;
            cloth->m_pLink[2] = 0;
            cloth->m_pLink[3] = 0;
            cloth->m_pParent = Em50Parent;
            cloth->m_pChild = Em50Child;
            cloth->m_pAngleLimit = Em50AngleLimit;
            cloth->m_pWindPhase = Em50WindPhase;
            cloth->m_pWindScale = Em50WindScale;
            cloth->m_pCollision = Em50Collision;
            cloth->m_pGravity = 0;
            cloth->m_pDamping = 0;
            cloth->m_CollisionNum = sizeof(Em50Collision) / sizeof(Em50Collision[0]);
            cloth->m_pBody = pObj;
            cloth->m_Gravity = 0.015f;
            cloth->m_Damping = 0.8f;
            cloth->m_LengthLoop = 1;
            cloth->m_WindAng = 0.0f;
            cloth->m_LengthRate = 0.1f;
            cloth->field_0x50 = 0.5f;
            cloth->m_Flag = CLOTH_INFO::NO_FLOOR;
            cloth->m_ppParts = 0;
            cloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            cloth->m_WindAngSpeed = 1.0471976f;
            ClothInit(pObj, cloth, pen, 0.1f, 0.0f);
            break;
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
            cloth->m_Num = sizeof(Em14Parts);
            cloth->m_pParts = Em14Parts;
            cloth->m_pLink[0] = 0;
            cloth->m_pLink[1] = 0;
            cloth->m_pLink[2] = 0;
            cloth->m_pLink[3] = 0;
            cloth->m_pParent = Em14Parent;
            cloth->m_pChild = Em14Child;
            cloth->m_pAngleLimit = Em14AngleLimit;
            cloth->m_pWindPhase = Em14WindPhase;
            cloth->m_pWindScale = Em14WindScale;
            cloth->m_pCollision = Em14Collision;
            cloth->m_pGravity = 0;
            cloth->m_pDamping = 0;
            cloth->m_CollisionNum = sizeof(Em14Collision) / sizeof(Em14Collision[0]);
            cloth->m_pBody = pObj;
            cloth->m_Gravity = 0.015f;
            cloth->m_Damping = 0.8f;
            cloth->m_LengthLoop = 1;
            cloth->m_WindAng = 0.0f;
            cloth->m_LengthRate = 0.1f;
            cloth->field_0x50 = 0.5f;
            cloth->m_Flag = CLOTH_INFO::NO_FLOOR;
            cloth->m_ppParts = 0;
            cloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            cloth->m_WindAngSpeed = 1.0471976f;
            ClothInit(pObj, cloth, pen, 0.1f, 0.0f);
            break;
        case OBJ_ID_EM1C:
            cloth->m_Num = sizeof(Em1cParts);
            cloth->m_pParts = Em1cParts;
            cloth->m_pLink[0] = 0;
            cloth->m_pLink[1] = 0;
            cloth->m_pLink[2] = 0;
            cloth->m_pLink[3] = 0;
            cloth->m_pParent = Em1cParent;
            cloth->m_pChild = Em1cChild;
            cloth->m_pAngleLimit = Em1cAngleLimit;
            cloth->m_pWindPhase = Em1cWindPhase;
            cloth->m_pWindScale = Em1cWindScale;
            cloth->m_pCollision = Em1cCollision;
            cloth->m_pGravity = 0;
            cloth->m_pDamping = 0;
            cloth->m_CollisionNum = sizeof(Em1cCollision) / sizeof(Em1cCollision[0]);
            cloth->m_pBody = pObj;
            cloth->m_Gravity = 0.015f;
            cloth->m_Damping = 0.8f;
            cloth->m_LengthLoop = 1;
            cloth->m_WindAng = 0.0f;
            cloth->m_LengthRate = 0.1f;
            cloth->field_0x50 = 0.5f;
            cloth->m_Flag = CLOTH_INFO::NO_FLOOR;
            cloth->m_ppParts = 0;
            cloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            cloth->m_WindAngSpeed = 1.0471976f;
            ClothInit(pObj, cloth, pen, 0.1f, 0.0f);
            break;
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            cloth->m_Num = sizeof(Em70Parts);
            cloth->m_pParts = Em70Parts;
            cloth->m_pLink[0] = 0;
            cloth->m_pLink[1] = 0;
            cloth->m_pLink[2] = 0;
            cloth->m_pLink[3] = 0;
            cloth->m_pParent = Em70Parent;
            cloth->m_pChild = Em70Child;
            cloth->m_pAngleLimit = Em70AngleLimit;
            cloth->m_pWindPhase = Em70WindPhase;
            cloth->m_pWindScale = Em70WindScale;
            cloth->m_pCollision = Em70Collision;
            cloth->m_pGravity = 0;
            cloth->m_pDamping = 0;
            cloth->m_CollisionNum = sizeof(Em70Collision) / sizeof(Em70Collision[0]);
            cloth->m_pBody = pObj;
            cloth->m_Gravity = 0.015f;
            cloth->m_Damping = 0.8f;
            cloth->m_LengthLoop = 1;
            cloth->m_WindAng = 0.0f;
            cloth->m_LengthRate = 0.1f;
            cloth->field_0x50 = 0.5f;
            cloth->m_Flag = CLOTH_INFO::NO_FLOOR | CLOTH_INFO::OWN_WIND;
            cloth->m_ppParts = 0;
            cloth->m_Wind = cVec(0.0f, 0.02f, -0.02f);
            cloth->m_WindAngSpeed = 1.0471976f;
            ClothInit(pObj, cloth, pen, 0.1f, 0.0f);
            break;
        case OBJ_ID_EM56:
            if (pObj->m_Id == OBJ_ID_EM56 || pObj->m_Id == OBJ_ID_EM58 || pObj->m_Id == OBJ_ID_EMA6) {
                cloth->m_Num = sizeof(Em56Parts);
                cloth->m_pParts = Em56Parts;
                cloth->m_pLink[0] = 0;
                cloth->m_pLink[1] = 0;
                cloth->m_pLink[2] = 0;
                cloth->m_pLink[3] = 0;
                cloth->m_pParent = Em56Parent;
                cloth->m_pChild = Em56Child;
                cloth->m_pAngleLimit = Em56AngleLimit;
                cloth->m_pWindPhase = Em56WindPhase;
                cloth->m_pWindScale = Em56WindScale;
                cloth->m_pCollision = Em56Collision;
                cloth->m_pGravity = 0;
                cloth->m_pDamping = 0;
                cloth->m_CollisionNum = sizeof(Em56Collision) / sizeof(Em56Collision[0]);
                cloth->m_pBody = pObj;
                cloth->m_Gravity = 0.015f;
                cloth->m_Damping = 0.8f;
                cloth->m_LengthLoop = 1;
                cloth->m_WindAng = 0.0f;
                cloth->m_LengthRate = 0.1f;
                cloth->field_0x50 = 0.5f;
                cloth->m_Flag = CLOTH_INFO::NO_FLOOR;
                cloth->m_ppParts = 0;
                cloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
                cloth->m_WindAngSpeed = 1.0471976f;
                ClothInit(pObj, cloth, pen, 0.1f, 0.0f);
            } else {
                cloth->m_Num = sizeof(Em56OtherParts);
                cloth->m_pParts = Em56OtherParts;
                cloth->m_pLink[0] = 0;
                cloth->m_pLink[1] = 0;
                cloth->m_pLink[2] = 0;
                cloth->m_pLink[3] = 0;
                cloth->m_pParent = Em56OtherParent;
                cloth->m_pChild = Em56OtherChild;
                cloth->m_pAngleLimit = Em56OtherAngleLimit;
                cloth->m_pWindPhase = Em56OtherWindPhase;
                cloth->m_pWindScale = Em56OtherWindScale;
                cloth->m_pCollision = Em56OtherCollision;
                cloth->m_pGravity = 0;
                cloth->m_pDamping = 0;
                cloth->m_CollisionNum = sizeof(Em56OtherCollision) / sizeof(Em56OtherCollision[0]);
                cloth->m_pBody = pObj;
                cloth->m_Gravity = 0.015f;
                cloth->m_Damping = 0.8f;
                cloth->m_LengthLoop = 1;
                cloth->m_WindAng = 0.0f;
                cloth->m_LengthRate = 0.1f;
                cloth->field_0x50 = 0.5f;
                cloth->m_Flag = CLOTH_INFO::NO_FLOOR;
                cloth->m_ppParts = 0;
                cloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
                cloth->m_WindAngSpeed = 1.0471976f;
                ClothInit(pObj, cloth, pen, 0.05f, 0.0f);
            }
            break;
        case OBJ_ID_EM23:
            cloth->m_Num = sizeof(Em23Parts);
            cloth->m_pParts = Em23Parts;
            cloth->m_pLink[0] = 0;
            cloth->m_pLink[1] = 0;
            cloth->m_pLink[2] = 0;
            cloth->m_pLink[3] = 0;
            cloth->m_pParent = Em23Parent;
            cloth->m_pChild = Em23Child;
            cloth->m_pAngleLimit = Em23AngleLimit;
            cloth->m_pWindPhase = 0;
            cloth->m_pWindScale = 0;
            cloth->m_pCollision = 0;
            cloth->m_pGravity = 0;
            cloth->m_pDamping = 0;
            cloth->m_pBody = 0;
            cloth->m_CollisionNum = 0;
            cloth->m_Gravity = 0.015f;
            cloth->m_Damping = 0.8f;
            cloth->m_LengthLoop = 1;
            cloth->m_WindAng = 0.0f;
            cloth->m_LengthRate = 0.1f;
            cloth->field_0x50 = 0.5f;
            cloth->m_Flag = 0;
            cloth->m_ppParts = 0;
            cloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            cloth->m_WindAngSpeed = 1.0471976f;
            ClothInit(pObj, cloth, pen, 0.1f, 0.1f);
            break;
        case OBJ_ID_EM42:
        case OBJ_ID_EM43:
            cloth->m_Num = sizeof(Em42Parts);
            cloth->m_pParts = Em42Parts;
            cloth->m_pLink[0] = 0;
            cloth->m_pLink[1] = 0;
            cloth->m_pLink[2] = 0;
            cloth->m_pLink[3] = 0;
            cloth->m_pParent = Em42Parent;
            cloth->m_pChild = Em42Child;
            cloth->m_pAngleLimit = Em42AngleLimit;
            cloth->m_pWindPhase = Em42WindPhase;
            cloth->m_pWindScale = Em42WindScale;
            cloth->m_pCollision = Em42Collision;
            cloth->m_pGravity = 0;
            cloth->m_pDamping = 0;
            cloth->m_CollisionNum = sizeof(Em42Collision) / sizeof(Em42Collision[0]);
            cloth->m_pBody = pObj;
            cloth->m_Gravity = 0.005f;
            cloth->m_Damping = 0.5f;
            cloth->m_LengthLoop = 1;
            cloth->m_WindAng = 0.0f;
            cloth->m_LengthRate = 0.1f;
            cloth->field_0x50 = 0.5f;
            cloth->m_Flag = CLOTH_INFO::NO_FLOOR;
            cloth->m_ppParts = 0;
            cloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            cloth->m_WindAngSpeed = 1.0471976f;
            ClothInit(pObj, cloth, pen, 0.1f, 0.0f);
            break;
        case OBJ_ID_EMA0:
            cloth->m_Num = sizeof(Ema0Parts);
            cloth->m_pParts = Ema0Parts;
            cloth->m_pLink[0] = 0;
            cloth->m_pLink[1] = 0;
            cloth->m_pLink[2] = 0;
            cloth->m_pLink[3] = 0;
            cloth->m_pParent = Ema0Parent;
            cloth->m_pChild = Ema0Child;
            cloth->m_pAngleLimit = Ema0AngleLimit;
            cloth->m_pWindPhase = Ema0WindPhase;
            cloth->m_pWindScale = Ema0WindScale;
            cloth->m_pCollision = Ema0Collision;
            cloth->m_pGravity = 0;
            cloth->m_pDamping = 0;
            cloth->m_CollisionNum = sizeof(Ema0Collision) / sizeof(Ema0Collision[0]);
            cloth->m_pBody = pObj;
            cloth->m_Gravity = 0.005f;
            cloth->m_Damping = 0.5f;
            cloth->m_LengthLoop = 1;
            cloth->m_WindAng = 0.0f;
            cloth->m_LengthRate = 0.1f;
            cloth->field_0x50 = 0.5f;
            cloth->m_Flag = CLOTH_INFO::NO_FLOOR;
            cloth->m_ppParts = 0;
            cloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            cloth->m_WindAngSpeed = 1.0471976f;
            ClothInit(pObj, cloth, pen, 0.06f, 0.0f);
            break;
        case OBJ_ID_EM52:
            if (pObj->m_Id == OBJ_ID_EM52 || pObj->m_Id == OBJ_ID_EMA6) {
                cloth->m_Num = sizeof(Em52Parts);
                cloth->m_pParts = Em52Parts;
                cloth->m_pLink[0] = 0;
                cloth->m_pLink[1] = 0;
                cloth->m_pLink[2] = 0;
                cloth->m_pLink[3] = 0;
                cloth->m_pParent = Em52Parent;
                cloth->m_pChild = Em52Child;
                cloth->m_pAngleLimit = Em52AngleLimit;
                cloth->m_pWindPhase = Em52WindPhase;
                cloth->m_pWindScale = Em52WindScale;
                cloth->m_pCollision = Em52Collision;
                cloth->m_pGravity = 0;
                cloth->m_pDamping = 0;
                cloth->m_CollisionNum = sizeof(Em52Collision) / sizeof(Em52Collision[0]);
                cloth->m_pBody = pObj;
                cloth->m_Gravity = 0.005f;
                cloth->m_Damping = 0.5f;
                cloth->m_LengthLoop = 1;
                cloth->m_WindAng = 0.0f;
                cloth->m_LengthRate = 0.1f;
                cloth->field_0x50 = 0.5f;
                cloth->m_Flag = CLOTH_INFO::NO_FLOOR;
                cloth->m_ppParts = 0;
                cloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
                cloth->m_WindAngSpeed = 1.0471976f;
            } else {
                cloth->m_Num = sizeof(Em52OtherParts);
                cloth->m_pParts = Em52OtherParts;
                cloth->m_pLink[0] = 0;
                cloth->m_pLink[1] = 0;
                cloth->m_pLink[2] = 0;
                cloth->m_pLink[3] = 0;
                cloth->m_pParent = Em52OtherParent;
                cloth->m_pChild = Em52OtherChild;
                cloth->m_pAngleLimit = Em52OtherAngleLimit;
                cloth->m_pWindPhase = Em52OtherWindPhase;
                cloth->m_pWindScale = Em52OtherWindScale;
                cloth->m_pCollision = Em52OtherCollision;
                cloth->m_pGravity = 0;
                cloth->m_pDamping = 0;
                cloth->m_CollisionNum = sizeof(Em52OtherCollision) / sizeof(Em52OtherCollision[0]);
                cloth->m_pBody = pObj;
                cloth->m_Gravity = 0.005f;
                cloth->m_Damping = 0.5f;
                cloth->m_LengthLoop = 1;
                cloth->m_WindAng = 0.0f;
                cloth->m_LengthRate = 0.1f;
                cloth->field_0x50 = 0.5f;
                cloth->m_Flag = CLOTH_INFO::NO_FLOOR;
                cloth->m_ppParts = 0;
                cloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
                cloth->m_WindAngSpeed = 1.0471976f;
            }
            ClothInit(pObj, cloth, pen, 0.06f, 0.0f);
            break;
        case OBJ_ID_EM66:
            cloth->m_Num = sizeof(Em66Parts);
            cloth->m_pParts = Em66Parts;
            cloth->m_pLink[0] = 0;
            cloth->m_pLink[1] = 0;
            cloth->m_pLink[2] = 0;
            cloth->m_pLink[3] = 0;
            cloth->m_pParent = Em66Parent;
            cloth->m_pChild = Em66Child;
            cloth->m_pAngleLimit = Em66AngleLimit;
            cloth->m_pWindPhase = 0;
            cloth->m_pWindScale = 0;
            cloth->m_pCollision = 0;
            cloth->m_pGravity = 0;
            cloth->m_pDamping = 0;
            cloth->m_pBody = 0;
            cloth->m_CollisionNum = 0;
            cloth->m_Gravity = 0.015f;
            cloth->m_Damping = 0.8f;
            cloth->m_LengthLoop = 1;
            cloth->m_WindAng = 0.0f;
            cloth->m_LengthRate = 0.1f;
            cloth->field_0x50 = 0.5f;
            cloth->m_Flag = 0;
            cloth->m_ppParts = 0;
            cloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            cloth->m_WindAngSpeed = 1.0471976f;
            ClothInit(pObj, cloth, pen, 0.1f, 0.3f);
            break;
        case OBJ_ID_EM44:
            cloth->m_Num = sizeof(Em44Parts);
            cloth->m_pParts = Em44Parts;
            cloth->m_pLink[0] = 0;
            cloth->m_pLink[1] = 0;
            cloth->m_pLink[2] = 0;
            cloth->m_pLink[3] = 0;
            cloth->m_pParent = Em44Parent;
            cloth->m_pChild = Em44Child;
            cloth->m_pAngleLimit = Em44AngleLimit;
            cloth->m_pWindPhase = Em44WindPhase;
            cloth->m_pWindScale = Em44WindScale;
            cloth->m_pCollision = 0;
            cloth->m_pGravity = 0;
            cloth->m_pDamping = 0;
            cloth->m_CollisionNum = 0;
            cloth->m_pBody = pObj;
            cloth->m_Gravity = 0.015f;
            cloth->m_Damping = 0.8f;
            cloth->m_LengthLoop = 1;
            cloth->m_WindAng = 0.0f;
            cloth->m_LengthRate = 0.1f;
            cloth->field_0x50 = 0.5f;
            cloth->m_Flag = CLOTH_INFO::NO_FLOOR;
            cloth->m_ppParts = 0;
            cloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            cloth->m_WindAngSpeed = 1.0471976f;
            ClothInit(pObj, cloth, pen, 0.1f, 0.0f);
            break;
        }
    }
}

void EmClothMove(eObjId id, cObj *pObj, PEN_INFO *pen, CLOTH_INFO *cloth) {
    if (pObj && pen && cloth) {
        cMatrix mtx;
        cVec wind;
        switch (id) {
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            MtxInitRotY(mtx, pObj->m_Rot.y);
            wind.x = 0.02f;
            wind.y = 0.02f;
            wind.z = -0.02f;
            wind *= mtx;
            cloth->m_Wind = wind;
            break;
        }
        ClothMove(pObj, cloth, pen);
    }
}

void EmClothSetBody(cObj *pBody, CLOTH_INFO *cloth) {
    if (pBody && cloth) {
        cloth->m_pBody = pBody;
    }
}
