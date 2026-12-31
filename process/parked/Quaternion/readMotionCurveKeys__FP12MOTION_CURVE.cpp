/* 94%, 137 of 137. $v0 and $v1 are exchanged in the four copies into speed.half. Excluded: a constructor, reference, pointer or by value parameter, the head loaded anew.
   98.5% in a test only: unpackF16x4(speed, speed) behind `half = speed` (wrong argument, but the right registers), and curve->m_To of the 16 bit keys as
   head->m_Base + key->m_Value * head->m_Scale. So the copy has no variable of its own: next, a parameter by value that the caller copies. 
   Tried with the new option (31 December 2026): the four numbers by ten ways (constructor, inline functions with head, with values, with references, a walking pointer), the copy by seven: 94.2 at best with 137 instructions.
   97.1 (138): an inline function that gets `&head->m_SpeedInBase` as `const u16 *p` and reads p[0] to p[3]; the registers are right then, only the `addiu` of p is too much. */
/* the values of the two keys around the present frame */
void readMotionCurveKeys(MOTION_CURVE *curve) {
    switch (curve->m_Type) {
    case TRACK_CONST:
        break;
    case TRACK_KEY_8: {
        f32 base = unpackF16(((TRACK_KEY8_HEAD *)curve->m_pHead)->m_Base);
        f32 scale = unpackF16(((TRACK_KEY8_HEAD *)curve->m_pHead)->m_Scale);
        TRACK_KEY8_HEAD *head = (TRACK_KEY8_HEAD *)curve->m_pHead;
        F32X4 half;
        F32X4 speed;
        speed.bits[0] = head->m_SpeedInBase;
        speed.bits[1] = head->m_SpeedInScale;
        speed.bits[2] = head->m_SpeedOutBase;
        speed.bits[3] = head->m_SpeedOutScale;
        half = speed;
        unpackF16x4(speed, half);
        TRACK_KEY8 *key = (TRACK_KEY8 *)curve->m_pKey;
        TRACK_KEY8 *before = key - 1;
        curve->m_To = key->m_Value * scale + base;
        curve->m_SpeedTo = key->m_SpeedIn * speed.f[1] + speed.f[0];
        curve->m_From = before->m_Value * scale + base;
        curve->m_SpeedFrom = before->m_SpeedOut * speed.f[3] + speed.f[2];
        break;
    }
    case TRACK_KEY_16: {
        TRACK_KEY16 *key = (TRACK_KEY16 *)curve->m_pKey;
        TRACK_KEY16_HEAD *head = (TRACK_KEY16_HEAD *)curve->m_pHead;
        TRACK_KEY16 *before = key - 1;
        curve->m_To = key->m_Value * head->m_Scale + head->m_Base;
        curve->m_SpeedTo = key->m_SpeedIn * head->m_SpeedInScale + head->m_SpeedInBase;
        curve->m_From = before->m_Value * head->m_Scale + head->m_Base;
        curve->m_SpeedFrom = before->m_SpeedOut * head->m_SpeedOutScale + head->m_SpeedOutBase;
        break;
    }
    case TRACK_KEY_F: {
        TRACK_KEY_FLOAT *key = (TRACK_KEY_FLOAT *)curve->m_pKey;
        TRACK_KEY_FLOAT *before = key - 1;
        curve->m_From = before->m_Value;
        curve->m_To = key->m_Value;
        curve->m_SpeedFrom = before->m_SpeedOut;
        curve->m_SpeedTo = key->m_SpeedIn;
        break;
    }
    }
}
