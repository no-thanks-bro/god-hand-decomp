/* 0x1e0ca8, 63%, 4132 bytes, all of the logic is there (311 of 323 blocks). Left: isSamePatt: the game copies each argument (`daddu $a0, $v0`) in front of `xori 6`,
   compares the first one with 6 and 7 and reads the second one only then; the result is a bool that starts as 0. Tried: isPrizePatt twice, with if and return, a switch, a local result,
   x != y as a function of its own: all lower or the same. The three stores in case 2 of irand() % 3 come as [2], [0], [1]; no order of the chain changed the score.
   Next idea: the second argument is read by the caller inside of the condition (a macro, or a method of the reel that takes the number of the line). */
#include "Slot1.h"

void Slot1::moveRot() {
    switch (m_SubStep) {
    case 0:
        bitOff(m_Flag, FLAG_STOP_L);
        bitOff(m_Flag, FLAG_STOP_S);
        bitOff(m_Flag, FLAG_STOP_R);
        setButton(0, true, true);
        setButton(1, true, true);
        setButton(2, true, true);
        m_SubStep++;
    case 1:
        if ((Sys.m_Key.m_Push & KEY_SLOT_STOP_L) && bitTest(m_Reel[0].m_Flag, SlotReelBase::FLAG_ROT)) {
            if (!bitTest(m_Flag, FLAG_STOP_S) && !bitTest(m_Flag, FLAG_STOP_R)) {
                switch (irand() % 3) {
                case 0:
                default:
                    m_Reel[0].m_StopPatt[0] = m_NextPatt;
                    break;
                case 1:
                    m_Reel[0].m_StopPatt[2] = m_Reel[0].m_StopPatt[0] = m_NextPatt;
                    break;
                case 2:
                    m_Reel[0].m_StopPatt[1] = m_Reel[0].m_StopPatt[2] = m_Reel[0].m_StopPatt[0] = m_NextPatt;
                    break;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_S) && !bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_Reel[1].m_ResultPatt[0] == m_NextPatt) {
                    m_Reel[0].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[1].m_ResultPatt[1] == m_NextPatt) {
                    m_Reel[0].m_StopPatt[1] = m_Reel[0].m_StopPatt[2] = m_Reel[0].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[1].m_ResultPatt[2] == m_NextPatt) {
                    m_Reel[0].m_StopPatt[2] = m_NextPatt;
                }
            } else if (!bitTest(m_Flag, FLAG_STOP_S) && bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_Reel[2].m_ResultPatt[0] == m_NextPatt) {
                    m_Reel[0].m_StopPatt[2] = m_Reel[0].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[2].m_ResultPatt[1] == m_NextPatt) {
                    m_Reel[0].m_StopPatt[1] = m_NextPatt;
                } else if (m_Reel[2].m_ResultPatt[2] == m_NextPatt) {
                    m_Reel[0].m_StopPatt[2] = m_Reel[0].m_StopPatt[0] = m_NextPatt;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_S) && bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_NextPatt == SlotReelBase::PATT_ANY) {
                    if (isSamePatt(m_Reel[1].m_ResultPatt[0], m_Reel[2].m_ResultPatt[0])) {
                        m_Reel[0].m_NgPatt[0][0] = m_Reel[1].m_ResultPatt[0];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[1], m_Reel[2].m_ResultPatt[2])) {
                        m_Reel[0].m_NgPatt[0][1] = m_Reel[1].m_ResultPatt[1];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[1], m_Reel[2].m_ResultPatt[1])) {
                        m_Reel[0].m_NgPatt[1][0] = m_Reel[1].m_ResultPatt[1];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[2], m_Reel[2].m_ResultPatt[2])) {
                        m_Reel[0].m_NgPatt[2][0] = m_Reel[1].m_ResultPatt[2];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[1], m_Reel[2].m_ResultPatt[0])) {
                        m_Reel[0].m_NgPatt[2][1] = m_Reel[1].m_ResultPatt[1];
                    }
                } else {
                    if (m_Reel[1].m_ResultPatt[0] == m_NextPatt && m_Reel[2].m_ResultPatt[0] == m_NextPatt) {
                        m_Reel[0].m_StopPatt[0] = m_NextPatt;
                    } else if (m_Reel[1].m_ResultPatt[1] == m_NextPatt) {
                        if (m_Reel[2].m_ResultPatt[0] == m_NextPatt) {
                            m_Reel[0].m_StopPatt[2] = m_NextPatt;
                        } else if (m_Reel[2].m_ResultPatt[1] == m_NextPatt) {
                            m_Reel[0].m_StopPatt[1] = m_NextPatt;
                        } else if (m_Reel[2].m_ResultPatt[2] == m_NextPatt) {
                            m_Reel[0].m_StopPatt[0] = m_NextPatt;
                        } else {
                            if (isPrizePatt(m_Reel[1].m_ResultPatt[0])) {
                                m_Reel[0].m_NgPatt[0][0] = m_Reel[1].m_ResultPatt[0];
                            }
                            if (isPrizePatt(m_Reel[1].m_ResultPatt[2])) {
                                m_Reel[0].m_NgPatt[2][0] = m_Reel[1].m_ResultPatt[2];
                            }
                        }
                    } else if (m_Reel[1].m_ResultPatt[2] == m_NextPatt && m_Reel[2].m_ResultPatt[2] == m_NextPatt) {
                        m_Reel[0].m_StopPatt[2] = m_NextPatt;
                    } else {
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[0])) {
                            m_Reel[0].m_NgPatt[0][0] = m_Reel[1].m_ResultPatt[0];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[1])) {
                            m_Reel[0].m_NgPatt[0][1] = m_Reel[1].m_ResultPatt[1];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[1])) {
                            m_Reel[0].m_NgPatt[1][0] = m_Reel[1].m_ResultPatt[1];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[1])) {
                            m_Reel[0].m_NgPatt[2][0] = m_Reel[1].m_ResultPatt[1];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[2])) {
                            m_Reel[0].m_NgPatt[2][1] = m_Reel[1].m_ResultPatt[2];
                        }
                    }
                }
            }
            if (bitTest(m_Reel[0].m_Flag, SlotReelBase::FLAG_ROT)) {
                m_Reel[0].setStep(SlotReelBase::STEP_STOP);
            }
            setButton(0, true, false);
            Snd.SeCall(SE_BLK_0, 0x15E, -1, -1, 0, 0);
            bitOn(m_Flag, FLAG_STOP_L);
        } else if ((Sys.m_Key.m_Push & KEY_SLOT_STOP_S) && bitTest(m_Reel[1].m_Flag, SlotReelBase::FLAG_ROT)) {
            if (!bitTest(m_Flag, FLAG_STOP_L) && !bitTest(m_Flag, FLAG_STOP_R)) {
                switch (irand() % 3) {
                case 0:
                default:
                    m_Reel[1].m_StopPatt[0] = m_NextPatt;
                    break;
                case 1:
                    m_Reel[1].m_StopPatt[2] = m_Reel[1].m_StopPatt[0] = m_NextPatt;
                    break;
                case 2:
                    m_Reel[1].m_StopPatt[1] = m_Reel[1].m_StopPatt[2] = m_Reel[1].m_StopPatt[0] = m_NextPatt;
                    break;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_L) && !bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_Reel[0].m_ResultPatt[0] == m_NextPatt) {
                    m_Reel[1].m_StopPatt[1] = m_Reel[1].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[0].m_ResultPatt[1] == m_NextPatt) {
                    m_Reel[1].m_StopPatt[1] = m_NextPatt;
                } else if (m_Reel[0].m_ResultPatt[2] == m_NextPatt) {
                    m_Reel[1].m_StopPatt[2] = m_Reel[1].m_StopPatt[1] = m_NextPatt;
                }
            } else if (!bitTest(m_Flag, FLAG_STOP_L) && bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_Reel[2].m_ResultPatt[0] == m_NextPatt) {
                    m_Reel[1].m_StopPatt[1] = m_Reel[1].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[2].m_ResultPatt[1] == m_NextPatt) {
                    m_Reel[1].m_StopPatt[1] = m_NextPatt;
                } else if (m_Reel[2].m_ResultPatt[2] == m_NextPatt) {
                    m_Reel[1].m_StopPatt[2] = m_Reel[1].m_StopPatt[1] = m_NextPatt;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_L) && bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_NextPatt == SlotReelBase::PATT_ANY) {
                    if (isSamePatt(m_Reel[0].m_ResultPatt[0], m_Reel[2].m_ResultPatt[0])) {
                        m_Reel[1].m_NgPatt[0][0] = m_Reel[0].m_ResultPatt[0];
                    }
                    if (isSamePatt(m_Reel[0].m_ResultPatt[0], m_Reel[2].m_ResultPatt[2])) {
                        m_Reel[1].m_NgPatt[1][0] = m_Reel[0].m_ResultPatt[0];
                    }
                    if (isSamePatt(m_Reel[0].m_ResultPatt[1], m_Reel[2].m_ResultPatt[1])) {
                        m_Reel[1].m_NgPatt[1][1] = m_Reel[0].m_ResultPatt[1];
                    }
                    if (isSamePatt(m_Reel[0].m_ResultPatt[2], m_Reel[2].m_ResultPatt[0])) {
                        m_Reel[1].m_NgPatt[1][2] = m_Reel[0].m_ResultPatt[2];
                    }
                    if (isSamePatt(m_Reel[0].m_ResultPatt[2], m_Reel[2].m_ResultPatt[2])) {
                        m_Reel[1].m_NgPatt[2][0] = m_Reel[0].m_ResultPatt[2];
                    }
                } else {
                    if (m_Reel[0].m_ResultPatt[0] == m_NextPatt) {
                        if (m_Reel[2].m_ResultPatt[0] == m_NextPatt) {
                            m_Reel[1].m_StopPatt[0] = m_NextPatt;
                        } else if (m_Reel[2].m_ResultPatt[2] == m_NextPatt) {
                            m_Reel[1].m_StopPatt[1] = m_NextPatt;
                        }
                    } else if (m_Reel[0].m_ResultPatt[1] == m_NextPatt && m_Reel[2].m_ResultPatt[1] == m_NextPatt) {
                        m_Reel[1].m_StopPatt[1] = m_NextPatt;
                    } else if (m_Reel[0].m_ResultPatt[2] == m_NextPatt) {
                        if (m_Reel[2].m_ResultPatt[0] == m_NextPatt) {
                            m_Reel[1].m_StopPatt[1] = m_NextPatt;
                        } else if (m_Reel[2].m_ResultPatt[2] == m_NextPatt) {
                            m_Reel[1].m_StopPatt[2] = m_NextPatt;
                        }
                    } else {
                        if (isPrizePatt(m_Reel[0].m_ResultPatt[0])) {
                            m_Reel[1].m_NgPatt[0][0] = m_Reel[0].m_ResultPatt[0];
                        }
                        if (isPrizePatt(m_Reel[0].m_ResultPatt[0])) {
                            m_Reel[1].m_NgPatt[1][0] = m_Reel[0].m_ResultPatt[0];
                        }
                        if (isPrizePatt(m_Reel[0].m_ResultPatt[1])) {
                            m_Reel[1].m_NgPatt[1][1] = m_Reel[0].m_ResultPatt[1];
                        }
                        if (isPrizePatt(m_Reel[0].m_ResultPatt[2])) {
                            m_Reel[1].m_NgPatt[1][2] = m_Reel[0].m_ResultPatt[2];
                        }
                        if (isPrizePatt(m_Reel[0].m_ResultPatt[2])) {
                            m_Reel[1].m_NgPatt[2][0] = m_Reel[0].m_ResultPatt[2];
                        }
                    }
                }
            }
            if (bitTest(m_Reel[1].m_Flag, SlotReelBase::FLAG_ROT)) {
                m_Reel[1].setStep(SlotReelBase::STEP_STOP);
            }
            setButton(1, true, false);
            Snd.SeCall(SE_BLK_0, 0x15E, -1, -1, 0, 0);
            bitOn(m_Flag, FLAG_STOP_S);
        } else if ((Sys.m_Key.m_Push & KEY_SLOT_STOP_R) && bitTest(m_Reel[2].m_Flag, SlotReelBase::FLAG_ROT)) {
            if (!bitTest(m_Flag, FLAG_STOP_L) && !bitTest(m_Flag, FLAG_STOP_S)) {
                switch (irand() % 3) {
                case 0:
                default:
                    m_Reel[2].m_StopPatt[0] = m_NextPatt;
                    break;
                case 1:
                    m_Reel[2].m_StopPatt[2] = m_Reel[2].m_StopPatt[0] = m_NextPatt;
                    break;
                case 2:
                    m_Reel[2].m_StopPatt[1] = m_Reel[2].m_StopPatt[2] = m_Reel[2].m_StopPatt[0] = m_NextPatt;
                    break;
                }
            } else if (!bitTest(m_Flag, FLAG_STOP_L) && bitTest(m_Flag, FLAG_STOP_S)) {
                if (m_Reel[1].m_ResultPatt[0] == m_NextPatt) {
                    m_Reel[2].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[1].m_ResultPatt[1] == m_NextPatt) {
                    m_Reel[2].m_StopPatt[1] = m_Reel[2].m_StopPatt[2] = m_Reel[2].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[1].m_ResultPatt[2] == m_NextPatt) {
                    m_Reel[2].m_StopPatt[2] = m_NextPatt;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_L) && !bitTest(m_Flag, FLAG_STOP_S)) {
                if (m_Reel[0].m_ResultPatt[0] == m_NextPatt) {
                    m_Reel[2].m_StopPatt[2] = m_Reel[2].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[0].m_ResultPatt[1] == m_NextPatt) {
                    m_Reel[2].m_StopPatt[1] = m_Reel[2].m_StopPatt[2] = m_Reel[2].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[0].m_ResultPatt[2] == m_NextPatt) {
                    m_Reel[2].m_StopPatt[2] = m_Reel[2].m_StopPatt[0] = m_NextPatt;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_L) && bitTest(m_Flag, FLAG_STOP_S)) {
                if (m_NextPatt == SlotReelBase::PATT_ANY) {
                    if (isSamePatt(m_Reel[1].m_ResultPatt[0], m_Reel[0].m_ResultPatt[0])) {
                        m_Reel[2].m_NgPatt[0][0] = m_Reel[1].m_ResultPatt[0];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[1], m_Reel[0].m_ResultPatt[2])) {
                        m_Reel[2].m_NgPatt[0][1] = m_Reel[1].m_ResultPatt[1];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[1], m_Reel[0].m_ResultPatt[1])) {
                        m_Reel[2].m_NgPatt[1][0] = m_Reel[1].m_ResultPatt[1];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[2], m_Reel[0].m_ResultPatt[2])) {
                        m_Reel[2].m_NgPatt[2][0] = m_Reel[1].m_ResultPatt[2];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[1], m_Reel[0].m_ResultPatt[0])) {
                        m_Reel[2].m_NgPatt[2][1] = m_Reel[1].m_ResultPatt[1];
                    }
                } else {
                    if (m_Reel[1].m_ResultPatt[0] == m_NextPatt && m_Reel[0].m_ResultPatt[0] == m_NextPatt) {
                        m_Reel[2].m_StopPatt[0] = m_NextPatt;
                    } else if (m_Reel[1].m_ResultPatt[1] == m_NextPatt) {
                        if (m_Reel[0].m_ResultPatt[0] == m_NextPatt) {
                            m_Reel[2].m_StopPatt[2] = m_NextPatt;
                        } else if (m_Reel[0].m_ResultPatt[1] == m_NextPatt) {
                            m_Reel[2].m_StopPatt[1] = m_NextPatt;
                        } else if (m_Reel[0].m_ResultPatt[2] == m_NextPatt) {
                            m_Reel[2].m_StopPatt[0] = m_NextPatt;
                        } else {
                            if (isPrizePatt(m_Reel[1].m_ResultPatt[0])) {
                                m_Reel[2].m_NgPatt[0][0] = m_Reel[1].m_ResultPatt[0];
                            }
                            if (isPrizePatt(m_Reel[1].m_ResultPatt[2])) {
                                m_Reel[2].m_NgPatt[2][0] = m_Reel[1].m_ResultPatt[2];
                            }
                        }
                    } else if (m_Reel[1].m_ResultPatt[2] == m_NextPatt && m_Reel[0].m_ResultPatt[2] == m_NextPatt) {
                        m_Reel[2].m_StopPatt[2] = m_NextPatt;
                    } else {
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[0])) {
                            m_Reel[2].m_NgPatt[0][0] = m_Reel[1].m_ResultPatt[0];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[1])) {
                            m_Reel[2].m_NgPatt[0][1] = m_Reel[1].m_ResultPatt[1];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[1])) {
                            m_Reel[2].m_NgPatt[1][0] = m_Reel[1].m_ResultPatt[1];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[1])) {
                            m_Reel[2].m_NgPatt[2][0] = m_Reel[1].m_ResultPatt[1];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[2])) {
                            m_Reel[2].m_NgPatt[2][1] = m_Reel[1].m_ResultPatt[2];
                        }
                    }
                }
            }
            if (bitTest(m_Reel[2].m_Flag, SlotReelBase::FLAG_ROT)) {
                m_Reel[2].setStep(SlotReelBase::STEP_STOP);
            }
            setButton(2, true, false);
            Snd.SeCall(SE_BLK_0, 0x15E, -1, -1, 0, 0);
            bitOn(m_Flag, FLAG_STOP_R);
        }
        if (bitTest(m_Reel[0].m_Flag, SlotReelBase::FLAG_STOP) && bitTest(m_Reel[1].m_Flag, SlotReelBase::FLAG_STOP) &&
            bitTest(m_Reel[2].m_Flag, SlotReelBase::FLAG_STOP)) {
            Snd.SeStop((eSndId)m_RotSe);
            m_SubStep++;
        }
        break;
    case 2:
        setStep(STEP_PRIZE);
        break;
    }
}
