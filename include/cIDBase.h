/* A group of two-dimensional parts that are moved and drawn together. */
#ifndef CIDBASE_H
#define CIDBASE_H

class cIDBase {
public:
    cIDBase();

    /* GUESS: the members are not known yet, only the size and that there are vectors at 0x20 and 0x30 */
    unsigned char m_Unknown[0x50] __attribute__((aligned(16)));
};

#endif
