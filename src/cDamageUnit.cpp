#include "cDamageUnit.h"
#include "include_asm.h"

INCLUDE_ASM(__11cDamageColl);

INCLUDE_ASM(init__11cDamageColl);

INCLUDE_ASM(getHit__11cDamageCollPP14cCollisionUnitUs);

INCLUDE_ASM(setBox__11cDamageColl15eCollisionLayerRC7cMatrixRC4cVecN23P11cDamageUnit);

INCLUDE_ASM(setSphere__11cDamageColl15eCollisionLayerRC7cMatrixRC4cVecfP11cDamageUnit);

INCLUDE_ASM(setCylinder__11cDamageColl15eCollisionLayerRC7cMatrixRC4cVecT3ffP11cDamageUnit);

INCLUDE_ASM(release__11cDamageColl);

INCLUDE_ASM(stepFlash__11cDamageColl);

INCLUDE_ASM(init__11cDamageUnit);

INCLUDE_ASM(init__11cDamageGive);

INCLUDE_ASM(init__11cDamageTake);

INCLUDE_ASM(__11cDamageGive);

INCLUDE_ASM(_$_11cDamageGive);

INCLUDE_ASM(updatePos__11cDamageGive);

INCLUDE_ASM(checkHit__11cDamageGive);

INCLUDE_ASM(setup__11cDamageGive8DMG_KINDP8cGameObj);

INCLUDE_ASM(SetDmgGiveHitVec__11cDamageGiveRC4cVec);

INCLUDE_ASM(SetDmgGiveHitVecDir__11cDamageGiveRC4cVec);

INCLUDE_ASM(__11cDamageTake);

INCLUDE_ASM(_$_11cDamageTake);

INCLUDE_ASM(reset__11cDamageTake);

void cDamageTake::move() {
}

INCLUDE_ASM(setup__11cDamageTakeP8cGameObj8DMG_KIND);

INCLUDE_ASM(releaseColl__11cDamageUnit);

INCLUDE_ASM(SetDamageCollActive__11cDamageUnitib);

INCLUDE_ASM(SetDamageCollActive__11cDamageUnitb);

INCLUDE_ASM(SetDamageCollFlashActive__11cDamageUnitibs);

INCLUDE_ASM(SetDamageCollFlashActive__11cDamageUnitbs);

INCLUDE_ASM(stepFlash__11cDamageUnit);

INCLUDE_ASM(SetDamageCollRadius__11cDamageUnitif);

INCLUDE_ASM(SetDamageCollSize__11cDamageUnitRC4cVec);

INCLUDE_ASM(SetDamageCollOffset__11cDamageUnitRC4cVec);

INCLUDE_ASM(getCollUnit__11cDamageUniti);

INCLUDE_ASM(getLayer__11cDamageUnit);

INCLUDE_ASM(setKind__11cDamageUnit8DMG_KIND);

INCLUDE_ASM(AddDamageCollBox__11cDamageUnitRC7cMatrixRC4cVecN22);

INCLUDE_ASM(AddDamageCollSphere__11cDamageUnitRC7cMatrixRC4cVecf);

INCLUDE_ASM(AddDamageCollCylinder__11cDamageUnitRC7cMatrixRC4cVecT2ff);

INCLUDE_ASM(isHit__11cDamageUnitPC8cGameObj);

INCLUDE_ASM(__13cDamageManage);

INCLUDE_ASM(reset__13cDamageManage);

INCLUDE_ASM(init__13cDamageManage);

INCLUDE_ASM(releaseAll__13cDamageManage);

INCLUDE_ASM(move__13cDamageManage);

INCLUDE_ASM(CreateDamageGive__13cDamageManage8DMG_KINDP8cGameObj);

INCLUDE_ASM(ReleaseDamageGive__13cDamageManageP11cDamageGive);

INCLUDE_ASM(releaseAllGive__13cDamageManage);

INCLUDE_ASM(getFreeGive__13cDamageManage);

INCLUDE_ASM(CreateDamageTake__13cDamageManageP8cGameObj8DMG_KIND);

INCLUDE_ASM(ReleaseDamageTake__13cDamageManageP11cDamageTake);

INCLUDE_ASM(releaseAllTake__13cDamageManage);

INCLUDE_ASM(getFreeTake__13cDamageManage);

INCLUDE_ASM(setHitStop__13cDamageManagei);

INCLUDE_ASM(CkHitStop__13cDamageManage);

INCLUDE_ASM(releaseOf__13cDamageManagePC8cGameObj);

INCLUDE_ASM(func_001FE428);

INCLUDE_ASM(__tf11cDamageUnit);

INCLUDE_ASM(_$_11cDamageUnit);

INCLUDE_ASM(__tf11cDamageGive);

INCLUDE_ASM(getFreeColl__11cDamageGive);

INCLUDE_ASM(__tf11cDamageTake);

INCLUDE_ASM(getFreeColl__11cDamageTake);

INCLUDE_ASM(func_001FE698);
