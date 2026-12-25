/* One two-dimensional part of the screen and how it moves. */
#ifndef CIDPARAM_H
#define CIDPARAM_H

struct cIDWork {
    cIDWork();

    unsigned char m_Unknown[0xAC]; /* 0x00 */
} __attribute__((aligned(4)));

#endif
