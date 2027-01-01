#include <new>
#include "emCloth.h"
#include "cObj.h"
#include "mtx.h"

/* The cloth of the enemies: for each kind its joints and the shapes of the body that it stays out of.
   Em56Other and Em52Other: for a model that is not the enemy itself */
static u8 Em50Parts[] = { 36, 37, 38, 39 };
static u8 Em50Parent[] = { 0xFF, 36, 0xFF, 38 };
static u8 Em50Child[] = { 37, 0xFF, 39, 0xFF };
static f32 Em50AngleLimit[] = { RAD(10.0f), RAD(15.0f), RAD(10.0f), RAD(15.0f) };
static f32 Em50WindPhase[] = { 0.0f, 0.0f, 2.4f, 2.4f };
static f32 Em50WindScale[] = { 1.0f, 1.0f, 1.0f, 1.0f };

static u8 Em14Parts[] = { 29, 30, 31, 32, 33 };
static u8 Em14Parent[] = { 0xFF, 29, 30, 31, 32 };
static u8 Em14Child[] = { 30, 31, 32, 33, 0xFF };
static f32 Em14AngleLimit[] = { RAD(20.0f), RAD(20.0f), RAD(20.0f), RAD(20.0f), RAD(20.0f) };
static f32 Em14WindPhase[] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
static f32 Em14WindScale[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

static u8 Em1cParts[] = { 30, 31, 32, 33, 34, 35, 36, 37, 38, 39 };
static u8 Em1cParent[] = { 0xFF, 30, 31, 32, 33, 0xFF, 35, 36, 37, 38 };
static u8 Em1cChild[] = { 31, 32, 33, 34, 0xFF, 36, 37, 38, 39, 0xFF };
static f32 Em1cAngleLimit[] = {
    RAD(20.0f), RAD(20.0f), RAD(20.0f), RAD(20.0f), RAD(20.0f), RAD(20.0f), RAD(20.0f), RAD(20.0f), RAD(20.0f), RAD(20.0f)
};
static f32 Em1cWindPhase[] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
static f32 Em1cWindScale[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

static u8 Em70Parts[] = { 31, 32, 33, 34, 35, 36 };
static u8 Em70Parent[] = { 0xFF, 31, 32, 33, 34, 35 };
static u8 Em70Child[] = { 32, 33, 34, 35, 36, 0xFF };
static f32 Em70AngleLimit[] = { PI / 2.0f, PI / 2.0f, PI / 2.0f, PI / 2.0f, PI / 2.0f, PI / 2.0f };
static f32 Em70WindPhase[] = { 0.0f, RAD(30.0f), RAD(60.0f), RAD(120.0f), RAD(150.0f), PI };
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
static f32 Em44AngleLimit[] = { RAD(40.0f), RAD(40.0f), RAD(40.0f), RAD(40.0f), RAD(40.0f), RAD(40.0f), RAD(40.0f), RAD(40.0f) };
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

void EmClothInit(eObjId id, cObj *pObj, PEN_INFO *pPen, CLOTH_INFO *pCloth) {
    if (pObj && pPen && pCloth) {
        switch (id) {
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            pCloth->m_Num = sizeof(Em50Parts);
            pCloth->m_pParts = Em50Parts;
            pCloth->m_pLink[0] = 0;
            pCloth->m_pLink[1] = 0;
            pCloth->m_pLink[2] = 0;
            pCloth->m_pLink[3] = 0;
            pCloth->m_pParent = Em50Parent;
            pCloth->m_pChild = Em50Child;
            pCloth->m_pAngleLimit = Em50AngleLimit;
            pCloth->m_pWindPhase = Em50WindPhase;
            pCloth->m_pWindScale = Em50WindScale;
            pCloth->m_pCollision = Em50Collision;
            pCloth->m_pGravity = 0;
            pCloth->m_pDamping = 0;
            pCloth->m_CollisionNum = sizeof(Em50Collision) / sizeof(Em50Collision[0]);
            pCloth->m_pBody = pObj;
            pCloth->m_Gravity = 0.015f;
            pCloth->m_Damping = 0.8f;
            pCloth->m_LengthLoop = 1;
            pCloth->m_WindAng = 0.0f;
            pCloth->m_LengthRate = 0.1f;
            pCloth->field_0x50 = 0.5f;
            pCloth->m_Flag = CLOTH_INFO::NO_FLOOR;
            pCloth->m_ppParts = 0;
            pCloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            pCloth->m_WindAngSpeed = PI / 3.0f;
            ClothInit(pObj, pCloth, pPen, 0.1f, 0.0f);
            break;
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
            pCloth->m_Num = sizeof(Em14Parts);
            pCloth->m_pParts = Em14Parts;
            pCloth->m_pLink[0] = 0;
            pCloth->m_pLink[1] = 0;
            pCloth->m_pLink[2] = 0;
            pCloth->m_pLink[3] = 0;
            pCloth->m_pParent = Em14Parent;
            pCloth->m_pChild = Em14Child;
            pCloth->m_pAngleLimit = Em14AngleLimit;
            pCloth->m_pWindPhase = Em14WindPhase;
            pCloth->m_pWindScale = Em14WindScale;
            pCloth->m_pCollision = Em14Collision;
            pCloth->m_pGravity = 0;
            pCloth->m_pDamping = 0;
            pCloth->m_CollisionNum = sizeof(Em14Collision) / sizeof(Em14Collision[0]);
            pCloth->m_pBody = pObj;
            pCloth->m_Gravity = 0.015f;
            pCloth->m_Damping = 0.8f;
            pCloth->m_LengthLoop = 1;
            pCloth->m_WindAng = 0.0f;
            pCloth->m_LengthRate = 0.1f;
            pCloth->field_0x50 = 0.5f;
            pCloth->m_Flag = CLOTH_INFO::NO_FLOOR;
            pCloth->m_ppParts = 0;
            pCloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            pCloth->m_WindAngSpeed = PI / 3.0f;
            ClothInit(pObj, pCloth, pPen, 0.1f, 0.0f);
            break;
        case OBJ_ID_EM1C:
            pCloth->m_Num = sizeof(Em1cParts);
            pCloth->m_pParts = Em1cParts;
            pCloth->m_pLink[0] = 0;
            pCloth->m_pLink[1] = 0;
            pCloth->m_pLink[2] = 0;
            pCloth->m_pLink[3] = 0;
            pCloth->m_pParent = Em1cParent;
            pCloth->m_pChild = Em1cChild;
            pCloth->m_pAngleLimit = Em1cAngleLimit;
            pCloth->m_pWindPhase = Em1cWindPhase;
            pCloth->m_pWindScale = Em1cWindScale;
            pCloth->m_pCollision = Em1cCollision;
            pCloth->m_pGravity = 0;
            pCloth->m_pDamping = 0;
            pCloth->m_CollisionNum = sizeof(Em1cCollision) / sizeof(Em1cCollision[0]);
            pCloth->m_pBody = pObj;
            pCloth->m_Gravity = 0.015f;
            pCloth->m_Damping = 0.8f;
            pCloth->m_LengthLoop = 1;
            pCloth->m_WindAng = 0.0f;
            pCloth->m_LengthRate = 0.1f;
            pCloth->field_0x50 = 0.5f;
            pCloth->m_Flag = CLOTH_INFO::NO_FLOOR;
            pCloth->m_ppParts = 0;
            pCloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            pCloth->m_WindAngSpeed = PI / 3.0f;
            ClothInit(pObj, pCloth, pPen, 0.1f, 0.0f);
            break;
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            pCloth->m_Num = sizeof(Em70Parts);
            pCloth->m_pParts = Em70Parts;
            pCloth->m_pLink[0] = 0;
            pCloth->m_pLink[1] = 0;
            pCloth->m_pLink[2] = 0;
            pCloth->m_pLink[3] = 0;
            pCloth->m_pParent = Em70Parent;
            pCloth->m_pChild = Em70Child;
            pCloth->m_pAngleLimit = Em70AngleLimit;
            pCloth->m_pWindPhase = Em70WindPhase;
            pCloth->m_pWindScale = Em70WindScale;
            pCloth->m_pCollision = Em70Collision;
            pCloth->m_pGravity = 0;
            pCloth->m_pDamping = 0;
            pCloth->m_CollisionNum = sizeof(Em70Collision) / sizeof(Em70Collision[0]);
            pCloth->m_pBody = pObj;
            pCloth->m_Gravity = 0.015f;
            pCloth->m_Damping = 0.8f;
            pCloth->m_LengthLoop = 1;
            pCloth->m_WindAng = 0.0f;
            pCloth->m_LengthRate = 0.1f;
            pCloth->field_0x50 = 0.5f;
            pCloth->m_Flag = CLOTH_INFO::NO_FLOOR | CLOTH_INFO::OWN_WIND;
            pCloth->m_ppParts = 0;
            pCloth->m_Wind = cVec(0.0f, 0.02f, -0.02f);
            pCloth->m_WindAngSpeed = PI / 3.0f;
            ClothInit(pObj, pCloth, pPen, 0.1f, 0.0f);
            break;
        case OBJ_ID_EM56:
            if (pObj->m_Id == OBJ_ID_EM56 || pObj->m_Id == OBJ_ID_EM58 || pObj->m_Id == OBJ_ID_EMA6) {
                pCloth->m_Num = sizeof(Em56Parts);
                pCloth->m_pParts = Em56Parts;
                pCloth->m_pLink[0] = 0;
                pCloth->m_pLink[1] = 0;
                pCloth->m_pLink[2] = 0;
                pCloth->m_pLink[3] = 0;
                pCloth->m_pParent = Em56Parent;
                pCloth->m_pChild = Em56Child;
                pCloth->m_pAngleLimit = Em56AngleLimit;
                pCloth->m_pWindPhase = Em56WindPhase;
                pCloth->m_pWindScale = Em56WindScale;
                pCloth->m_pCollision = Em56Collision;
                pCloth->m_pGravity = 0;
                pCloth->m_pDamping = 0;
                pCloth->m_CollisionNum = sizeof(Em56Collision) / sizeof(Em56Collision[0]);
                pCloth->m_pBody = pObj;
                pCloth->m_Gravity = 0.015f;
                pCloth->m_Damping = 0.8f;
                pCloth->m_LengthLoop = 1;
                pCloth->m_WindAng = 0.0f;
                pCloth->m_LengthRate = 0.1f;
                pCloth->field_0x50 = 0.5f;
                pCloth->m_Flag = CLOTH_INFO::NO_FLOOR;
                pCloth->m_ppParts = 0;
                pCloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
                pCloth->m_WindAngSpeed = PI / 3.0f;
                ClothInit(pObj, pCloth, pPen, 0.1f, 0.0f);
            } else {
                pCloth->m_Num = sizeof(Em56OtherParts);
                pCloth->m_pParts = Em56OtherParts;
                pCloth->m_pLink[0] = 0;
                pCloth->m_pLink[1] = 0;
                pCloth->m_pLink[2] = 0;
                pCloth->m_pLink[3] = 0;
                pCloth->m_pParent = Em56OtherParent;
                pCloth->m_pChild = Em56OtherChild;
                pCloth->m_pAngleLimit = Em56OtherAngleLimit;
                pCloth->m_pWindPhase = Em56OtherWindPhase;
                pCloth->m_pWindScale = Em56OtherWindScale;
                pCloth->m_pCollision = Em56OtherCollision;
                pCloth->m_pGravity = 0;
                pCloth->m_pDamping = 0;
                pCloth->m_CollisionNum = sizeof(Em56OtherCollision) / sizeof(Em56OtherCollision[0]);
                pCloth->m_pBody = pObj;
                pCloth->m_Gravity = 0.015f;
                pCloth->m_Damping = 0.8f;
                pCloth->m_LengthLoop = 1;
                pCloth->m_WindAng = 0.0f;
                pCloth->m_LengthRate = 0.1f;
                pCloth->field_0x50 = 0.5f;
                pCloth->m_Flag = CLOTH_INFO::NO_FLOOR;
                pCloth->m_ppParts = 0;
                pCloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
                pCloth->m_WindAngSpeed = PI / 3.0f;
                ClothInit(pObj, pCloth, pPen, 0.05f, 0.0f);
            }
            break;
        case OBJ_ID_EM23:
            pCloth->m_Num = sizeof(Em23Parts);
            pCloth->m_pParts = Em23Parts;
            pCloth->m_pLink[0] = 0;
            pCloth->m_pLink[1] = 0;
            pCloth->m_pLink[2] = 0;
            pCloth->m_pLink[3] = 0;
            pCloth->m_pParent = Em23Parent;
            pCloth->m_pChild = Em23Child;
            pCloth->m_pAngleLimit = Em23AngleLimit;
            pCloth->m_pWindPhase = 0;
            pCloth->m_pWindScale = 0;
            pCloth->m_pCollision = 0;
            pCloth->m_pGravity = 0;
            pCloth->m_pDamping = 0;
            pCloth->m_pBody = 0;
            pCloth->m_CollisionNum = 0;
            pCloth->m_Gravity = 0.015f;
            pCloth->m_Damping = 0.8f;
            pCloth->m_LengthLoop = 1;
            pCloth->m_WindAng = 0.0f;
            pCloth->m_LengthRate = 0.1f;
            pCloth->field_0x50 = 0.5f;
            pCloth->m_Flag = 0;
            pCloth->m_ppParts = 0;
            pCloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            pCloth->m_WindAngSpeed = PI / 3.0f;
            ClothInit(pObj, pCloth, pPen, 0.1f, 0.1f);
            break;
        case OBJ_ID_EM42:
        case OBJ_ID_EM43:
            pCloth->m_Num = sizeof(Em42Parts);
            pCloth->m_pParts = Em42Parts;
            pCloth->m_pLink[0] = 0;
            pCloth->m_pLink[1] = 0;
            pCloth->m_pLink[2] = 0;
            pCloth->m_pLink[3] = 0;
            pCloth->m_pParent = Em42Parent;
            pCloth->m_pChild = Em42Child;
            pCloth->m_pAngleLimit = Em42AngleLimit;
            pCloth->m_pWindPhase = Em42WindPhase;
            pCloth->m_pWindScale = Em42WindScale;
            pCloth->m_pCollision = Em42Collision;
            pCloth->m_pGravity = 0;
            pCloth->m_pDamping = 0;
            pCloth->m_CollisionNum = sizeof(Em42Collision) / sizeof(Em42Collision[0]);
            pCloth->m_pBody = pObj;
            pCloth->m_Gravity = 0.005f;
            pCloth->m_Damping = 0.5f;
            pCloth->m_LengthLoop = 1;
            pCloth->m_WindAng = 0.0f;
            pCloth->m_LengthRate = 0.1f;
            pCloth->field_0x50 = 0.5f;
            pCloth->m_Flag = CLOTH_INFO::NO_FLOOR;
            pCloth->m_ppParts = 0;
            pCloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            pCloth->m_WindAngSpeed = PI / 3.0f;
            ClothInit(pObj, pCloth, pPen, 0.1f, 0.0f);
            break;
        case OBJ_ID_EMA0:
            pCloth->m_Num = sizeof(Ema0Parts);
            pCloth->m_pParts = Ema0Parts;
            pCloth->m_pLink[0] = 0;
            pCloth->m_pLink[1] = 0;
            pCloth->m_pLink[2] = 0;
            pCloth->m_pLink[3] = 0;
            pCloth->m_pParent = Ema0Parent;
            pCloth->m_pChild = Ema0Child;
            pCloth->m_pAngleLimit = Ema0AngleLimit;
            pCloth->m_pWindPhase = Ema0WindPhase;
            pCloth->m_pWindScale = Ema0WindScale;
            pCloth->m_pCollision = Ema0Collision;
            pCloth->m_pGravity = 0;
            pCloth->m_pDamping = 0;
            pCloth->m_CollisionNum = sizeof(Ema0Collision) / sizeof(Ema0Collision[0]);
            pCloth->m_pBody = pObj;
            pCloth->m_Gravity = 0.005f;
            pCloth->m_Damping = 0.5f;
            pCloth->m_LengthLoop = 1;
            pCloth->m_WindAng = 0.0f;
            pCloth->m_LengthRate = 0.1f;
            pCloth->field_0x50 = 0.5f;
            pCloth->m_Flag = CLOTH_INFO::NO_FLOOR;
            pCloth->m_ppParts = 0;
            pCloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            pCloth->m_WindAngSpeed = PI / 3.0f;
            ClothInit(pObj, pCloth, pPen, 0.06f, 0.0f);
            break;
        case OBJ_ID_EM52:
            if (pObj->m_Id == OBJ_ID_EM52 || pObj->m_Id == OBJ_ID_EMA6) {
                pCloth->m_Num = sizeof(Em52Parts);
                pCloth->m_pParts = Em52Parts;
                pCloth->m_pLink[0] = 0;
                pCloth->m_pLink[1] = 0;
                pCloth->m_pLink[2] = 0;
                pCloth->m_pLink[3] = 0;
                pCloth->m_pParent = Em52Parent;
                pCloth->m_pChild = Em52Child;
                pCloth->m_pAngleLimit = Em52AngleLimit;
                pCloth->m_pWindPhase = Em52WindPhase;
                pCloth->m_pWindScale = Em52WindScale;
                pCloth->m_pCollision = Em52Collision;
                pCloth->m_pGravity = 0;
                pCloth->m_pDamping = 0;
                pCloth->m_CollisionNum = sizeof(Em52Collision) / sizeof(Em52Collision[0]);
                pCloth->m_pBody = pObj;
                pCloth->m_Gravity = 0.005f;
                pCloth->m_Damping = 0.5f;
                pCloth->m_LengthLoop = 1;
                pCloth->m_WindAng = 0.0f;
                pCloth->m_LengthRate = 0.1f;
                pCloth->field_0x50 = 0.5f;
                pCloth->m_Flag = CLOTH_INFO::NO_FLOOR;
                pCloth->m_ppParts = 0;
                pCloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
                pCloth->m_WindAngSpeed = PI / 3.0f;
            } else {
                pCloth->m_Num = sizeof(Em52OtherParts);
                pCloth->m_pParts = Em52OtherParts;
                pCloth->m_pLink[0] = 0;
                pCloth->m_pLink[1] = 0;
                pCloth->m_pLink[2] = 0;
                pCloth->m_pLink[3] = 0;
                pCloth->m_pParent = Em52OtherParent;
                pCloth->m_pChild = Em52OtherChild;
                pCloth->m_pAngleLimit = Em52OtherAngleLimit;
                pCloth->m_pWindPhase = Em52OtherWindPhase;
                pCloth->m_pWindScale = Em52OtherWindScale;
                pCloth->m_pCollision = Em52OtherCollision;
                pCloth->m_pGravity = 0;
                pCloth->m_pDamping = 0;
                pCloth->m_CollisionNum = sizeof(Em52OtherCollision) / sizeof(Em52OtherCollision[0]);
                pCloth->m_pBody = pObj;
                pCloth->m_Gravity = 0.005f;
                pCloth->m_Damping = 0.5f;
                pCloth->m_LengthLoop = 1;
                pCloth->m_WindAng = 0.0f;
                pCloth->m_LengthRate = 0.1f;
                pCloth->field_0x50 = 0.5f;
                pCloth->m_Flag = CLOTH_INFO::NO_FLOOR;
                pCloth->m_ppParts = 0;
                pCloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
                pCloth->m_WindAngSpeed = PI / 3.0f;
            }
            ClothInit(pObj, pCloth, pPen, 0.06f, 0.0f);
            break;
        case OBJ_ID_EM66:
            pCloth->m_Num = sizeof(Em66Parts);
            pCloth->m_pParts = Em66Parts;
            pCloth->m_pLink[0] = 0;
            pCloth->m_pLink[1] = 0;
            pCloth->m_pLink[2] = 0;
            pCloth->m_pLink[3] = 0;
            pCloth->m_pParent = Em66Parent;
            pCloth->m_pChild = Em66Child;
            pCloth->m_pAngleLimit = Em66AngleLimit;
            pCloth->m_pWindPhase = 0;
            pCloth->m_pWindScale = 0;
            pCloth->m_pCollision = 0;
            pCloth->m_pGravity = 0;
            pCloth->m_pDamping = 0;
            pCloth->m_pBody = 0;
            pCloth->m_CollisionNum = 0;
            pCloth->m_Gravity = 0.015f;
            pCloth->m_Damping = 0.8f;
            pCloth->m_LengthLoop = 1;
            pCloth->m_WindAng = 0.0f;
            pCloth->m_LengthRate = 0.1f;
            pCloth->field_0x50 = 0.5f;
            pCloth->m_Flag = 0;
            pCloth->m_ppParts = 0;
            pCloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            pCloth->m_WindAngSpeed = PI / 3.0f;
            ClothInit(pObj, pCloth, pPen, 0.1f, 0.3f);
            break;
        case OBJ_ID_EM44:
            pCloth->m_Num = sizeof(Em44Parts);
            pCloth->m_pParts = Em44Parts;
            pCloth->m_pLink[0] = 0;
            pCloth->m_pLink[1] = 0;
            pCloth->m_pLink[2] = 0;
            pCloth->m_pLink[3] = 0;
            pCloth->m_pParent = Em44Parent;
            pCloth->m_pChild = Em44Child;
            pCloth->m_pAngleLimit = Em44AngleLimit;
            pCloth->m_pWindPhase = Em44WindPhase;
            pCloth->m_pWindScale = Em44WindScale;
            pCloth->m_pCollision = 0;
            pCloth->m_pGravity = 0;
            pCloth->m_pDamping = 0;
            pCloth->m_CollisionNum = 0;
            pCloth->m_pBody = pObj;
            pCloth->m_Gravity = 0.015f;
            pCloth->m_Damping = 0.8f;
            pCloth->m_LengthLoop = 1;
            pCloth->m_WindAng = 0.0f;
            pCloth->m_LengthRate = 0.1f;
            pCloth->field_0x50 = 0.5f;
            pCloth->m_Flag = CLOTH_INFO::NO_FLOOR;
            pCloth->m_ppParts = 0;
            pCloth->m_Wind = cVec(0.0f, 0.0f, 0.0f);
            pCloth->m_WindAngSpeed = PI / 3.0f;
            ClothInit(pObj, pCloth, pPen, 0.1f, 0.0f);
            break;
        }
    }
}

void EmClothMove(eObjId id, cObj *pObj, PEN_INFO *pPen, CLOTH_INFO *pCloth) {
    if (pObj && pPen && pCloth) {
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
            pCloth->m_Wind = wind;
            break;
        }
        ClothMove(pObj, pCloth, pPen);
    }
}

void EmClothSetBody(cObj *pBody, CLOTH_INFO *pCloth) {
    if (pBody && pCloth) {
        pCloth->m_pBody = pBody;
    }
}
