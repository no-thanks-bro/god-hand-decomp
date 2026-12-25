/* setOpen__7cOmDoor13eDoorOpenKindb, 98% (92 of 91). The game compares kind with the 1 that is still in $a0 from the test of the flag; ours loads a new 1 ($v0).
   Excluded: three returns, one nested if, flagTest, a cast of kind or of the result, if / else if in place of the outer switch.
   Next idea: the type of the constant 1 in the test of the flag (an inline function of the class for it). */
void cOmDoor::setOpen(eDoorOpenKind kind, bool now) {
    if (bitTest(m_DoorFlag, DOOR_FLAG_OPEN) == 1 || bitTest(m_DoorFlag, DOOR_FLAG_LOCK) == 1 || m_Rno0 >= R0_BREAK) {
        return;
    }
    m_CloseAng = m_Rot.y;
    switch (kind) {
    case DOOR_OPEN_MINUS:
        switch (m_Id) {
        case OBJ_ID_OM14:
        case OBJ_ID_OM54:
        case OBJ_ID_OL20:
            m_OpenAng = Adjust_theta(m_Rot.y - PI / 2);
            break;
        default:
            m_OpenAng = Adjust_theta(m_Rot.y - PI * 100 / 180);
            break;
        }
        break;
    case DOOR_OPEN_PLUS:
        switch (m_Id) {
        case OBJ_ID_OM14:
        case OBJ_ID_OM54:
        case OBJ_ID_OL20:
            m_OpenAng = Adjust_theta(m_Rot.y + PI / 2);
            break;
        default:
            m_OpenAng = Adjust_theta(m_Rot.y + PI * 100 / 180);
            break;
        }
        break;
    }
    bitOn(m_DoorFlag, DOOR_FLAG_OPEN);
    if (!now) {
        m_Rno0 = R0_WAIT;
        m_Rno1 = R1_OPEN;
        m_Rno2 = 0;
        m_Rno3 = 0;
    } else {
        m_Rot.y = m_OpenAng;
    }
}
