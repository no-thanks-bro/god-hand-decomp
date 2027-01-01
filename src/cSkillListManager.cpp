#include "cSkillListManager.h"
#include "string.h"
#include "Sys.h"

cSkillListManager g_SkillList;

/* a blow that the player has from the beginning. GUESS: the name */
static inline void addFirstSkill(cSkillListManager *pList, int skill) {
    if (pList->m_pTable[skill].m_Flag & SKILL_DATA::FLAG_FIRST) {
        if (CoreSave.getSkill((PL_SKILL)skill) == cSkillListManager::SKILL_NONE) {
            CoreSave.setSkill((PL_SKILL)skill, cSkillListManager::SKILL_HAVE);
        }
    }
}

cSkillListManager::cSkillListManager() {
    m_pTable = 0;
    memset(&m_Head, 0, sizeof(m_Head));
    memset(m_List, 0, sizeof(m_List));
}

cSkillListManager::~cSkillListManager() {
    AllRelease();
}

void cSkillListManager::AllRelease() {
    m_pTable = 0;
    memset(&m_Head, 0, sizeof(m_Head));
    memset(m_List, 0, sizeof(m_List));
}

int cSkillListManager::SetData() {
    u8 *pData = (u8 *)(Sys.m_pTex[5] + (u32)Sys.m_pTex);
    if ((Sys.m_Flag58c[2] & cSys::FLAG594_E3) || Sys.m_Language != 0) {
        pData = (u8 *)(Sys.m_pTex[6] + (u32)Sys.m_pTex);
    }
    if (pData) {
        memcpy(&m_Head, pData, sizeof(m_Head));
        if (m_Head.m_Magic == SKILL_DATA_HEAD::MAGIC) {
            if (m_Head.m_Version == 1) {
                SKILL_DATA *pTable = (SKILL_DATA *)(pData + sizeof(m_Head));
                m_pTable = pTable;
                for (u32 i = 0; i < m_Head.m_TableNum; i++) {
                    pTable->m_SortNo = pTable->m_SkillNo;
                }
            } else {
                m_pTable = (SKILL_DATA *)(pData + sizeof(m_Head));
            }
            RenewList(LIST_HAVE);
            DataSort_SortNo();
            return 1;
        }
    }
    AllRelease();
    return 0;
}

SKILL_DATA *cSkillListManager::GetSaveData(int no) {
    if (!m_pTable || !m_Num || (int)m_Num < no || !m_Head.m_TableNum) {
        return 0;
    }
    if (no >= m_Head.m_TableNum) {
        return 0;
    }
    return &m_pTable[m_List[no]];
}

SKILL_DATA *cSkillListManager::GetData(int skill) {
    if (!m_pTable || !m_Head.m_TableNum) {
        return 0;
    }
    return skill < m_Head.m_TableNum ? &m_pTable[skill] : 0;
}

void cSkillListManager::RenewList(u8 type) {
    u32 num = 0;
    memset(m_List, 0, sizeof(m_List));
    if (!m_pTable) {
        return;
    }
    for (u32 i = 0; i < m_Head.m_TableNum; i++) {
        switch (type) {
        case LIST_HAVE:
            addFirstSkill(this, i);
            if (CoreSave.getSkill((PL_SKILL)i) >= SKILL_HAVE) {
                m_List[num++] = i;
            }
            break;
        case LIST_BUY:
            addFirstSkill(this, i);
            if (SkipList((PL_SKILL)i)) {
                break;
            }
            if (m_pTable[i].isNotFirst()) {
                if (!CoreSave.ckClearStage(m_pTable[i].m_Stage) && !CoreSave.getClearNum() && m_pTable[i].m_Stage) {
                    break;
                }
                if (m_pTable[i].m_NeedSkill != -1 && CoreSave.getSkill((PL_SKILL)m_pTable[i].m_NeedSkill) == SKILL_NONE) {
                    break;
                }
                m_List[num++] = i;
            }
            break;
        case LIST_SELL:
            addFirstSkill(this, i);
            if (SkipList((PL_SKILL)i)) {
                break;
            }
            if (!m_pTable[i].isNotFirst() && CoreSave.getSkill((PL_SKILL)i) != SKILL_NONE) {
                break;
            }
            if (CoreSave.getSkill((PL_SKILL)i) == SKILL_NEW) {
                m_List[num++] = i;
            } else if (CoreSave.getSkill((PL_SKILL)i) == SKILL_HAVE) {
                m_List[num++] = i;
            }
            break;
        case LIST_COMBO_GET:
            addFirstSkill(this, i);
            if (SkipList((PL_SKILL)i)) {
                break;
            }
            if (CoreSave.ckClearStage(m_pTable[i].m_Stage) || !m_pTable[i].m_Stage || CoreSave.getClearNum()) {
                if (CoreSave.getSkill((PL_SKILL)i) == SKILL_NONE) {
                    CoreSave.setSkill((PL_SKILL)i, SKILL_SHOP);
                }
            }
            if (CoreSave.getSkill((PL_SKILL)i) >= SKILL_HAVE) {
                m_List[num++] = i;
            }
            break;
        case LIST_COMBO_SET:
            addFirstSkill(this, i);
            if (CoreSave.getSkill((PL_SKILL)i) == SKILL_SHOP) {
                CoreSave.setSkill((PL_SKILL)i, SKILL_NONE);
            }
            break;
        case LIST_PUNCH:
            Renew_List_Flag((PL_SKILL)i, num, SKILL_DATA::FLAG_PUNCH, 1);
            break;
        case LIST_KICK:
            Renew_List_Flag((PL_SKILL)i, num, SKILL_DATA::FLAG_PUNCH, 0);
            break;
        case LIST_KIND_1:
            Renew_List_Flag((PL_SKILL)i, num, SKILL_DATA::FLAG_KIND_1, 1);
            break;
        case LIST_KIND_2:
            Renew_List_Flag((PL_SKILL)i, num, SKILL_DATA::FLAG_KIND_2, 1);
            break;
        case LIST_KIND_3:
            Renew_List_Flag((PL_SKILL)i, num, SKILL_DATA::FLAG_KIND_3, 1);
            break;
        case LIST_KIND_4:
            Renew_List_Flag((PL_SKILL)i, num, SKILL_DATA::FLAG_KIND_4, 1);
            break;
        case LIST_KIND_5:
            Renew_List_Flag((PL_SKILL)i, num, SKILL_DATA::FLAG_KIND_5, 1);
            break;
        case LIST_KIND_6:
            Renew_List_Flag((PL_SKILL)i, num, SKILL_DATA::FLAG_KIND_6, 1);
            break;
        case LIST_KIND_7:
            Renew_List_Flag((PL_SKILL)i, num, SKILL_DATA::FLAG_KIND_7, 1);
            break;
        case LIST_KIND_8:
            Renew_List_Flag((PL_SKILL)i, num, SKILL_DATA::FLAG_KIND_8, 1);
            break;
        case LIST_KIND_9:
            Renew_List_Flag((PL_SKILL)i, num, SKILL_DATA::FLAG_KIND_9, 1);
            break;
        case LIST_KIND_10:
            Renew_List_Flag((PL_SKILL)i, num, SKILL_DATA::FLAG_KIND_10, 1);
            break;
        }
    }
    switch (type) {
    case LIST_COMBO_GET:
        memcpy(m_Combo, CoreSave.m_pSave->m_Combo, sizeof(m_Combo));
        break;
    case LIST_COMBO_SET:
        memcpy(CoreSave.m_pSave->m_Combo, m_Combo, sizeof(m_Combo));
        break;
    }
    m_Num = num;
}

int cSkillListManager::SkipList(PL_SKILL skill) {
    switch (skill) {
    case PL_SKILL_LOW_KICK_1:
    case PL_SKILL_LEFT_ROUNDHOUSE:
    case PL_SKILL_GRANNY_SMACKER:
    case PL_SKILL_YES_MAN_KABLAAM:
        return 1;
    default:
        return 0;
    }
}

void cSkillListManager::Renew_List_Flag(PL_SKILL skill, u32 &num, u32 flag, u8 on) {
    addFirstSkill(this, skill);
    if (on == 1) {
        if (CoreSave.getSkill(skill) >= SKILL_HAVE) {
            if (m_pTable[skill].m_Flag & flag) {
                m_List[num] = skill;
                num++;
            }
        }
    } else {
        if (CoreSave.getSkill(skill) >= SKILL_HAVE) {
            if (!(m_pTable[skill].m_Flag & flag)) {
                m_List[num] = skill;
                num++;
            }
        }
    }
}

/* By the number of the blow. GUESS: nothing calls this function, it is written after its copy in the room r000 */
void cSkillListManager::DataSort_DataNo() {
    if (!m_pTable || !m_Num) {
        return;
    }
    int isChange;
    do {
        u32 i;
        isChange = 0;
        for (i = 0; i < m_Num - 1; i++) {
            if (m_pTable[m_List[i]].m_SkillNo > m_pTable[m_List[i + 1]].m_SkillNo) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i + 1];
                m_List[i + 1] = skill;
                isChange = 1;
            }
        }
        if (!isChange) {
            break;
        }
        for (; i > 1; i--) {
            if (m_pTable[m_List[i]].m_SkillNo < m_pTable[m_List[i - 1]].m_SkillNo) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i - 1];
                m_List[i - 1] = skill;
                isChange = 1;
            }
        }
    } while (isChange);
}

void cSkillListManager::DataSort_SortNo() {
    if (!m_pTable || !m_Num) {
        return;
    }
    int isChange;
    do {
        u32 i;
        isChange = 0;
        for (i = 0; i < m_Num - 1; i++) {
            if (m_pTable[m_List[i]].m_SortNo > m_pTable[m_List[i + 1]].m_SortNo) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i + 1];
                m_List[i + 1] = skill;
                isChange = 1;
            }
        }
        if (!isChange) {
            break;
        }
        for (; i > 1; i--) {
            if (m_pTable[m_List[i]].m_SortNo < m_pTable[m_List[i - 1]].m_SortNo) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i - 1];
                m_List[i - 1] = skill;
                isChange = 1;
            }
        }
    } while (isChange);
}

/* By the number of the name. GUESS: nothing calls this function, it is written after its copy in the room r000 */
void cSkillListManager::DataSort_FontNo() {
    if (!m_pTable || !m_Num) {
        return;
    }
    int isChange;
    do {
        u32 i;
        isChange = 0;
        for (i = 0; i < m_Num - 1; i++) {
            if (m_pTable[m_List[i]].m_NameNo > m_pTable[m_List[i + 1]].m_NameNo) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i + 1];
                m_List[i + 1] = skill;
                isChange = 1;
            }
        }
        if (!isChange) {
            break;
        }
        for (; i > 1; i--) {
            if (m_pTable[m_List[i]].m_NameNo < m_pTable[m_List[i - 1]].m_NameNo) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i - 1];
                m_List[i - 1] = skill;
                isChange = 1;
            }
        }
    } while (isChange);
}

/* Those with FLAG_4 last. GUESS: nothing calls this function, it is written after its copy in the room r000 */
void cSkillListManager::DataSort_TtoS() {
    DataSort_DataNo();
    if (!m_pTable || !m_Num) {
        return;
    }
    int isChange;
    do {
        u32 i;
        isChange = 0;
        for (i = 0; i < m_Num - 1; i++) {
            if ((m_pTable[m_List[i]].m_Flag & SKILL_DATA::FLAG_4) && !(m_pTable[m_List[i + 1]].m_Flag & SKILL_DATA::FLAG_4)) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i + 1];
                m_List[i + 1] = skill;
                isChange = 1;
            }
        }
        if (!isChange) {
            break;
        }
        for (; i > 1; i--) {
            if (!(m_pTable[m_List[i]].m_Flag & SKILL_DATA::FLAG_4) && (m_pTable[m_List[i - 1]].m_Flag & SKILL_DATA::FLAG_4)) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i - 1];
                m_List[i - 1] = skill;
                isChange = 1;
            }
        }
    } while (isChange);
}

/* Those with FLAG_4 first. GUESS: nothing calls this function, it is written after its copy in the room r000 */
void cSkillListManager::DataSort_StoT() {
    DataSort_DataNo();
    if (!m_pTable || !m_Num) {
        return;
    }
    int isChange;
    do {
        u32 i;
        isChange = 0;
        for (i = 0; i < m_Num - 1; i++) {
            if (!(m_pTable[m_List[i]].m_Flag & SKILL_DATA::FLAG_4) && (m_pTable[m_List[i + 1]].m_Flag & SKILL_DATA::FLAG_4)) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i + 1];
                m_List[i + 1] = skill;
                isChange = 1;
            }
        }
        if (!isChange) {
            break;
        }
        for (; i > 1; i--) {
            if ((m_pTable[m_List[i]].m_Flag & SKILL_DATA::FLAG_4) && !(m_pTable[m_List[i - 1]].m_Flag & SKILL_DATA::FLAG_4)) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i - 1];
                m_List[i - 1] = skill;
                isChange = 1;
            }
        }
    } while (isChange);
}

/* The kicks first. GUESS: nothing calls this function, it is written after its copy in the room r000 */
void cSkillListManager::DataSort_KtoP() {
    DataSort_SortNo();
    if (!m_pTable || !m_Num) {
        return;
    }
    int isChange;
    do {
        u32 i;
        isChange = 0;
        for (i = 0; i < m_Num - 1; i++) {
            if ((m_pTable[m_List[i]].m_Flag & SKILL_DATA::FLAG_PUNCH) && !(m_pTable[m_List[i + 1]].m_Flag & SKILL_DATA::FLAG_PUNCH)) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i + 1];
                m_List[i + 1] = skill;
                isChange = 1;
            }
        }
        if (!isChange) {
            break;
        }
        for (; i > 1; i--) {
            if (!(m_pTable[m_List[i]].m_Flag & SKILL_DATA::FLAG_PUNCH) && (m_pTable[m_List[i - 1]].m_Flag & SKILL_DATA::FLAG_PUNCH)) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i - 1];
                m_List[i - 1] = skill;
                isChange = 1;
            }
        }
    } while (isChange);
}

/* The punches first. GUESS: nothing calls this function, it is written after its copy in the room r000 */
void cSkillListManager::DataSort_PtoK() {
    DataSort_SortNo();
    if (!m_pTable || !m_Num) {
        return;
    }
    int isChange;
    do {
        u32 i;
        isChange = 0;
        for (i = 0; i < m_Num - 1; i++) {
            if (!(m_pTable[m_List[i]].m_Flag & SKILL_DATA::FLAG_PUNCH) && (m_pTable[m_List[i + 1]].m_Flag & SKILL_DATA::FLAG_PUNCH)) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i + 1];
                m_List[i + 1] = skill;
                isChange = 1;
            }
        }
        if (!isChange) {
            break;
        }
        for (; i > 1; i--) {
            if ((m_pTable[m_List[i]].m_Flag & SKILL_DATA::FLAG_PUNCH) && !(m_pTable[m_List[i - 1]].m_Flag & SKILL_DATA::FLAG_PUNCH)) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i - 1];
                m_List[i - 1] = skill;
                isChange = 1;
            }
        }
    } while (isChange);
}

/* By the price. GUESS: nothing calls this function, it is written after its copy in the room r000 */
void cSkillListManager::DataSort_Price() {
    if (!m_pTable || !m_Num) {
        return;
    }
    int isChange;
    do {
        u32 i;
        isChange = 0;
        for (i = 0; i < m_Num - 1; i++) {
            if (m_pTable[m_List[i]].m_Price > m_pTable[m_List[i + 1]].m_Price) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i + 1];
                m_List[i + 1] = skill;
                isChange = 1;
            }
        }
        if (!isChange) {
            break;
        }
        for (; i > 1; i--) {
            if (m_pTable[m_List[i]].m_Price < m_pTable[m_List[i - 1]].m_Price) {
                s8 skill = m_List[i];
                m_List[i] = m_List[i - 1];
                m_List[i - 1] = skill;
                isChange = 1;
            }
        }
    } while (isChange);
}

int cSkillListManager::ckData(int no) {
    if (!m_pTable) {
        return 0;
    }
    return CoreSave.getSkill((PL_SKILL)m_List[no]);
}

int cSkillListManager::ckNewData(int no) {
    return m_pTable ? CoreSave.getSkill((PL_SKILL)m_List[no]) == SKILL_NEW : 0;
}

void cSkillListManager::dropNewData(int no) {
    if (m_pTable) {
        if (CoreSave.getSkill((PL_SKILL)m_List[no]) == SKILL_NEW) {
            CoreSave.setSkill((PL_SKILL)m_List[no], SKILL_HAVE);
        }
    }
}

void cSkillListManager::AddSkill(PL_SKILL skill, u8 value) {
    if (m_pTable) {
        CoreSave.setSkill(skill, value);
    }
}

void cSkillListManager::AddListSkill(int no, u8 value) {
    if (m_pTable) {
        CoreSave.setSkill((PL_SKILL)m_List[no], value);
    }
}

/* Takes a blow from the player. GUESS: nothing calls this function, it is written after its copy in the room r000 */
void cSkillListManager::SubSkill(PL_SKILL skill) {
    if (m_pTable) {
        CoreSave.setSkill(skill, SKILL_NONE);
    }
}

void cSkillListManager::SubListSkill(int no) {
    if (m_pTable) {
        CoreSave.setSkill((PL_SKILL)m_List[no], SKILL_NONE);
    }
}

/* The price of all blows of the shop that are in the combos. GUESS: nothing calls this function, it is written after its copy in the room r000 */
u32 cSkillListManager::GetShopGold() {
    if (!m_pTable) {
        return 0;
    }
    u32 gold = 0;
    int i = 0;
    for (i = 0; i < CoreSave.getComboST(); i++) {
        if (CoreSave.getSkill((PL_SKILL)CoreSave.getCombo(COMBO_SQUARE, i)) == SKILL_SHOP) {
            gold += m_pTable[CoreSave.getCombo(COMBO_SQUARE, i)].m_Price;
        }
    }
    for (i = 0; i < COMBO_NUM; i++) {
        if (CoreSave.getSkill((PL_SKILL)CoreSave.getCombo(i + 1, 0)) == SKILL_SHOP) {
            gold += m_pTable[CoreSave.getCombo(i + 1, 0)].m_Price;
        }
    }
    return gold;
}
