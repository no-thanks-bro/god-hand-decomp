/* The module of the memory card: the card itself and the screens; only what the main program uses so far. */
#ifndef CMCPORT_H
#define CMCPORT_H

#include "types.h"

/* the commands for the card */
class cMcPort {
public:
    void Initialize();
    void End();
};

/* what the screens have in common */
class cMcSys {
public:
    void StopSet();
};

class cMcSave : public cMcSys {
public:
    void Main();
};

class cMcLoad : public cMcSys {
public:
    void Main();
};

class cMcBoot : public cMcSys {
public:
    void Main();
};

extern cMcPort McPort;
extern cMcSave McSave;
extern cMcLoad McLoad;
extern cMcBoot McBoot;

#endif
