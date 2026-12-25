#ifndef CDAMAGEUNIT_H
#define CDAMAGEUNIT_H
#include "vec.h"
class cGameObj;
enum DMG_KIND { DMG_KIND_2 = 2 };
class cDamageUnit { public:
    int AddDamageCollBox(const cMatrix &, const cVec &, const cVec &, const cVec &);
    int AddDamageCollCylinder(const cMatrix &, const cVec &, const cVec &, f32, f32);
};
class cDamageTake : public cDamageUnit { };
class cDamageManage { public:
    cDamageTake *CreateDamageTake(cGameObj *, DMG_KIND);
    int ReleaseDamageTake(cDamageTake *);
};
extern cDamageManage g_DmgManage;
#endif
