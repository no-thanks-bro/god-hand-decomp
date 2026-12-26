/* 92.7%. Stuck: the number is cut to 16 bits in its own register (`andi v1,v1,0xffff`), ours into $v0. Excluded: getMessNo() as u16 or int,
   by `if` or `? :`, `no` as u16, u32, int. Next: a u16 variable that is set twice. */
void cEventMessage::initPlay() {
    m_MessNo = EventConfig.m_pConfig->m_MessNo;

    u16 no = Event.getMessNo();
    if (no != cMessage::MESS_NONE) {
        m_MessNo = no;
    }
    if (EventEnv.debugIsEditMode()) {
        m_MessNo = cMessage::MESS_NONE;
    }
    if (m_MessNo != cMessage::MESS_NONE) {
        m_WorkId = getMessage()->create(m_MessNo, 0, 0, 0);
    }
}
