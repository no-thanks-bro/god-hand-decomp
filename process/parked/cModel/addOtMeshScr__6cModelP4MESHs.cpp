/* 68%. Open: the compiler knows that the address of m_Last inside of the mesh is not 0 and drops the test of ADD_OT with the call of three arguments;
   the game keeps the test and makes the address in two steps (copy of the packet in $t0, then += 0xA0).
   addOtRate and addOtScr match with the same text: there the packet is a pointer from memory.
   Excluded: &m_Packet[frame] with m_Last at the call, in a local, through getPacketLast(). Next idea: a packet pointer that is moved on (u8 *last = (u8 *)packet; last += ...),
   or the packet as an argument of an inline function of its own class. */
void cModel::addOtMeshScr(MESH *pMesh, s16 no) {
    int frame = Sys.m_FrameNo & 1;
    MESH::PACKET *packet = pMesh->getPacket(frame);
    void *last = pMesh->getPacketLast(frame);
    u32 flag = pMesh->m_Flag;
    if (m_OtType == OT_NUM) {
        if (flag & MESH::FLAG_4080) {
            ADD_OT(OT_TYPE_2, no, packet, last)
        } else {
            ADD_OT(OT_TYPE_1, 13, packet, last)
        }
    } else {
        ADD_OT(m_OtType, m_OtNo, packet, last)
    }
}
