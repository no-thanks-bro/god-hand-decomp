#include "dbEffErr.h"
#include "espSys.h"
#include "espWork.h"
#include "stdio.h"

dbEffErr::~dbEffErr() {
}

void printEffErr(espBase *pEsp, const char *format, ...) {
    char text[0x100];
    char type[0x40];

    getEffTypeString(type, (eEffDataType)pEsp->m_DataType);
    sprintf(text, "ESP[%s/%03d]-%s", type, pEsp->m_EffId - 1, format);
}
