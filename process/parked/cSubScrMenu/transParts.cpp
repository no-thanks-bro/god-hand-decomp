/* 93.6%: only registers. The address of mtx is in $s4 and `this` in $s5, needs $s5 and $s4: the game makes the address of mtx anew in the loop (addiu $a1, $sp, 0x90),
   ours takes the saved one, so it counts once more. `arm *= mtx` did the same for arm. Without effect: .m, casts, pointers to mtx, inline helpers for the unit matrix and the rotation.
   Next idea: the unit matrix and the rotation are operators of cMatrix, like *= of cVec */
/* the bars, and the ring that fills until the next level */
void cSubScrMenu::transParts() {
    m_LevelId.trans();
    f32 angle = 0.115f;
    GP_INFO info;
    info.m_Uv[0] = 0.87043f;
    info.m_Uv[1] = 0.0f;
    info.m_Uv[2] = 0.999999f;
    info.m_Uv[3] = 0.06145f;
    info.m_Flag = GP_INFO::UV_RECT;
    u32 *pTex = IDManager->getCommonTexAddr(0x21);
    cVec center(46.0f, 334.0f, 0.0f);
    cVec arm(4.5f, 35.0f, 0.0f);
    cMatrix mtx;
    cVec pos[LEVEL_POINT_NUM];
    f32 s[LEVEL_POINT_NUM];
    f32 t[LEVEL_POINT_NUM];
    pos[0] = center;
    s[0] = 0.0f;
    t[0] = 1.0f;
    pos[1] = center + arm;
    s[1] = 0.0f;
    t[1] = 0.0f;
    m_LevelRate = CoreSave.getGameLevelRate();
    angle *= m_LevelRate;
    memset(&mtx, 0, sizeof(mtx));
    mtx.m[0][0] = 1.0f;
    mtx.m[1][1] = 1.0f;
    mtx.m[2][2] = 1.0f;
    mtx.m[3][3] = 1.0f;
    cVec rot(0.0f, 0.0f, angle);
    sceVu0RotMatrix(mtx, mtx, rot);
    for (int i = 2; i < LEVEL_POINT_NUM; i++) {
        arm *= mtx;
        pos[i].x = arm.x * 0.9f + center.x;
        pos[i].y = arm.y + center.y;
        s[i] = m_LevelRate * ((i - 1.0f) / 31.0f);
        t[i] = 0.0f;
    }
    GP_FAN_WORK *p = Gp_draw_fan((const f32 (*)[4])pos, s, t, LEVEL_POINT_NUM, 0x80808080, 1, pTex, STENCIL_COCKPIT_ADDR, cFont::CLUT_ADDR, &info,
                                 OT_TYPE_6, 5);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 1);
    }
    m_PlId.trans();
    m_GodItemId.trans();
}
