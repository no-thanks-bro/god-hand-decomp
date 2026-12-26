#include <new>
#include "esp31.h"
#include "cHeap.h"
#include "include_asm.h"

esp31::esp31() {
    m_pSpeed = 0;
}

esp31::~esp31() {
    if (m_pSpeed) {
        cHeap::owner(m_pSpeed)->free(m_pSpeed);
    }
}

INCLUDE_ASM(setup__5esp31P12tagEFF_PARAM);

INCLUDE_ASM(update__5esp31);
