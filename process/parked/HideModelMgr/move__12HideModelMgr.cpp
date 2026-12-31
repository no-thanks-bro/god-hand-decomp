/* 99.47%, 946 of 946 instructions, five places. Two causes are known and independent of each other:
   1. The order of the four spilled values comes from the hash table of gcse: it is right with a table of 351 (700 to 703 instructions in front of the pass, tools/gcse.py; also 343, 345, 353).
      Plain text has 694. Small inline functions with the type `bool` around the tests of a flag give 2 each: isHideOm, isHit here; four others do as well.
   2. pos gets $s6 only with 32 or more uses (5 * 32 / 1114; the plain text has 29 = 104, the address of the second temporary 113.5; tools/lreg.py).
      In this version two uses come from `p` at `y += 1.2f` and in the last loop; exactly these are wrong: the game reads 0x34($sp) there and makes sp + 0x30 anew.
   So wanted: three more uses of pos (one inside the loop over the lines counts two) that leave no code, with `pos[0].y += 1.2f` and isHitLine(.., pos, ..).
   Excluded for that: getters, references, a wrapper of ChkLine, pairs, i + i or a local for the number of the point; p[1] to p[9] (78%).
   31 December 2026: the option -mvu0-use-vf0-vf15 changes nothing; 48 mixtures of p and pos were compared with it, none is better than this one.
   Later the same day: the use of pos in the last call is `pos` written directly (sp + 0x30 is made anew only then), so 29 uses are really all that the code shows. pos counts with its double length because
   the second cse writes a REG_EQUAL note (sp + 48) at the copy behind the constructor (`addiu $v0; daddu $s6, $v0`); the temporary at 0xF0 ($s7, 16 uses, length 564) has no such note. Without the note pos has
   4 * 29 / 557 = 208 and is first at once. So wanted: either three uses more, or a form in which this copy gets no note.
   Without effect: do { } while (0) around both ChkLine blocks, the body, the loop, the first store (84 to 94%). permute.py from the form with pos in `y += 1.2f` and in the last call: 94.9 to 96.1% in 6 minutes.
   Also without effect: `p = pos` in each arm, p only in front of the loop over the lines, lineNum set first or declared first; `cVec &start = pos[0]` 94.7%; pos in front of the first test 68%.
   Not tried: a statement or a call that stands twice in both arms of an `if` (that was the cause in four other functions of this day). */
static inline bool isHideOm(cOmBase *p) { return bitTest(p->m_OmFlag, cOmBase::OM_FLAG_HIDE); }
static inline bool isHit(cGameObj *p, cVec *v, int n) { return p->m_Box.isHitLine(p->m_Mtx, v, n); }
void HideModelMgr::move() {
    if (Sys.m_StopFlag[0] & 0x200000) {
        return;
    }
    showListed();
    ClearHiddenModelList();
    cPlBase *pPl = Getplayer();
    cVec pos[10];
    int lineNum;
    cVec *p = pos;
    if (CamManager.isCk_CamClass(1)) {
        p[0] = *pPl->m_pPos;
        p[0].y += 1.2f;
        cVec cam(CamManager.m_PlCamera.m_Pos);
        cam.y += 0.2f;
        cVec dir(cam - p[0]);
        f32 length = sqrtf(dir.magnitudeSq());
        dir *= 1.0f / length;
        cVec side(dir.cross(cVec(*(const cVec *)V0101)).normalize());
        pos[1] = cam;
        pos[2] = p[0];
        Quaternion q(cVec(*(const cVec *)V0101), -PI / 10.0f);
        pos[3] = p[0] + q.Rotate(dir) * length / 1.4f;
        pos[4] = p[0];
        q.SetRotationAxis(cVec(*(const cVec *)V0101), PI / 10.0f);
        pos[5] = p[0] + q.Rotate(dir) * length / 1.4f;
        pos[6] = p[0] + side * 0.35f * 1.0f;
        pos[7] = pos[1] + side * 0.45f * 1.0f;
        pos[8] = p[0] - side * 0.35f * 1.0f;
        pos[9] = pos[1] - side * 0.45f * 1.0f;
        lineNum = 5;
    } else {
        p[0] = CamWork()->m_Target;
        pos[1] = CamWork()->m_Pos;
        cVec dir(CamWork()->m_Pos - p[0]);
        dir *= 1.0f / sqrtf(dir.magnitudeSq());
        dir = dir.cross(cVec(*(const cVec *)V0101)).normalize();
        pos[2] = p[0] + dir * 0.5f * 1.0f;
        pos[4] = p[0] - dir * 0.5f * 1.0f;
        pos[3] = pos[1] + dir * 0.5f * 1.0f;
        pos[5] = pos[1] - dir * 0.5f * 1.0f;
        lineNum = 3;
    }
    for (int i = 0; i < lineNum; i++) {
        AK_HIT_INFO *pInfo[8];
        cGameObj *pHitObj[8];
        u32 infoNum;
        u32 objNum;
        if (ChkLine(p[i * 2], p[i * 2 + 1], 0, 0, 7, 0, pInfo, 8, &infoNum, 0, 0, 0, false)) {
            for (u32 j = 0; j < infoNum; j++) {
                AKG_HIDE_MODEL *pModel = g_CollScr.getHideModel(pInfo[j]->m_HideNo);
                for (int k = 0; k < pInfo[j]->m_HideScrNum; k++) {
                    AKG_HIDE_MODEL *pScr = &pModel[k];
                    if (pScr->m_NameLow == 0) {
                        cObj *pObj = pScr->m_pObj;
                        if (pObj && add(pObj)) {
                            hideModel(pObj);
                        }
                    }
                }
                pModel += pInfo[j]->m_HideScrNum;
                for (int k = 0; k < pInfo[j]->m_HideObjNum; k++) {
                    for (cObjBase **ppObj = objbaseArray.begin(); ppObj < objbaseArray.end(); ppObj++) {
                        if (isGameObj(*ppObj)) {
                            cGameObj *pObj = (cGameObj *)*ppObj;
                            if (pObj->m_SaveName == pModel[k].m_Name) {
                                bitOn(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_1);
                            }
                        }
                    }
                }
            }
        }
        if (ChkLine(p[i * 2], p[i * 2 + 1], 0, 0, 7, 0, 0, 0, 0, pHitObj, 8, &objNum, false)) {
            for (u32 j = 0; j < objNum; j++) {
                cOmBase *pOm = (cOmBase *)pHitObj[j];
                if (pOm && isIdInRange(pOm->m_Id, OBJ_ID_OM, OBJ_ID_EF) && isHideOm(pOm)) {
                    bitOn(pOm->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_1);
                }
            }
        }
    }
    for (cObjBase **ppObj = objbaseArray.begin(); ppObj < objbaseArray.end(); ppObj++) {
        if (isGameObj(*ppObj)) {
            cGameObj *pObj = (cGameObj *)*ppObj;
            if (bitTest(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_HIDE) && isHit(pObj, p, lineNum)) {
                bitOn(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_1);
            }
        }
    }
}
