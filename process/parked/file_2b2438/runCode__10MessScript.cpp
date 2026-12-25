/* 64.52%, 263 of 310 instructions. Stuck: 13 cases call codeEnd() one by one; ours joins them.
   Tried: return in each case, a result variable with break. All other cases are right. Next: `default` first as in runStartCode, one-line inline functions for the cases. */
/* not 0: the text stops here for this frame */
int MessScript::runCode() {
    int result;
    switch (*m_pScript & 0xFF00) {
    case 0x8000:
        result = codeEnd();
        break;
    case 0x8100:
        result = codeEnd();
        break;
    case 0x8200:
        result = codeEnd();
        break;
    case 0x8300:
        result = codeEnd();
        break;
    case 0x8500:
        result = codeEnd();
        break;
    case 0xA600:
        result = codeEnd();
        break;
    case 0xA700:
        result = codeEnd();
        break;
    case 0x8900:
        result = codeEnd();
        break;
    case 0x9000:
        result = codeEnd();
        break;
    case 0xE700:
        result = codeEnd();
        break;
    case 0xA100:
        result = codeNewPage();
        break;
    case 0xA200:
        result = codeSpeed();
        break;
    case 0xA300:
        result = codeWait();
        break;
    case 0xA400:
    case 0xA900:
        result = CODE_NEXT;
        break;
    case 0xAA00:
        result = CODE_WAIT;
        break;
    case 0xAB00:
        result = codeStop();
        break;
    case 0xA500:
        result = codeEnd();
        break;
    case 0xD000:
        result = codeSe();
        break;
    case 0xE100:
        result = codeE100();
        break;
    case 0xE000:
        result = codeE000();
        break;
    case 0xE200:
        result = codeE200();
        break;
    case 0xE400:
        result = codeEnd();
        break;
    case 0xE500:
        result = codeEnd();
        break;
    case 0xA800:
        result = codeSelect();
        break;
    case 0xD100:
        result = codeEffect();
        break;
    case 0xD300:
        result = codeD300();
        break;
    case 0xD400:
        result = codeBgm();
        break;
    case 0x8800:
        result = code8800();
        break;
    case 0x8B00:
        result = code8B00();
        break;
    case 0xD500:
        result = codeD500();
        break;
    case 0xAC00:
        result = codeAC00();
        break;
    case 0xD600:
        result = codeD600();
        break;
    case 0xD700:
        result = codeD700();
        break;
    case 0xD800:
        result = codeD800();
        break;
    case 0x8C00:
        result = code8C00();
        break;
    case 0x8E00:
        result = code8E00();
        break;
    case 0x8F00:
        result = code8F00();
        break;
    case 0xDA00:
        result = codeCamera();
        break;
    case 0xE800:
        result = codeWaitCutFrame();
        break;
    default:
        result = CODE_NEXT;
        break;
    }
    return result;
}
