#include "cSnd.h"
#include "include_asm.h"

INCLUDE_ASM(GetHeadPtr__8cBgmData);

INCLUDE_ASM(GetTblPtr__8cBgmDatai);

INCLUDE_ASM(GetBgmLevel__4cSndi);

INCLUDE_ASM(GetBgmTrack__4cSndi);

INCLUDE_ASM(GetBgmTrackVol__4cSndi);

INCLUDE_ASM(func_002D05D8);

INCLUDE_ASM(SetBgmTblNo__4cSndUii);

INCLUDE_ASM(func_002D0658);

INCLUDE_ASM(func_002D0728);

INCLUDE_ASM(func_002D0748);

INCLUDE_ASM(func_002D0758);

INCLUDE_ASM(GetBgmAttr__4cSnd);

INCLUDE_ASM(SetBgmDefAttr__4cSndUif);

INCLUDE_ASM(func_002D07A8);

INCLUDE_ASM(func_002D07D8);

INCLUDE_ASM(func_002D0820);

INCLUDE_ASM(func_002D0850);

INCLUDE_ASM(BgmControl__4cSnd);

void cSnd::SetBgmState(eBgmState state) {
    m_BgmState = state;
}

INCLUDE_ASM(SetBgmTbl__FUs9eBgmReqNo9eBgmState);

INCLUDE_ASM(func_002D0B88);

INCLUDE_ASM(func_002D0C10);

INCLUDE_ASM(func_002D0CD0);

INCLUDE_ASM(func_002D0D70);

INCLUDE_ASM(func_002D0EA0);

INCLUDE_ASM(BattleBgmAllPause__4cSndf);

INCLUDE_ASM(BattleBgmAllPauseOff__4cSndf);

INCLUDE_ASM(BgmEventCheck__4cSnd9eBgmReqNo);

INCLUDE_ASM(BgmEventSet__4cSnd9eBgmReqNoii);

INCLUDE_ASM(BgmEventStart__4cSnd9eBgmReqNoii);

INCLUDE_ASM(BgmEventFade__4cSnd9eBgmReqNofff);

INCLUDE_ASM(BgmEventStop__4cSndb);

INCLUDE_ASM(BgmEvDataInit__4cSndUi);

INCLUDE_ASM(BgmEvDataEnd__4cSnd);

INCLUDE_ASM(BgmEvDataCheck__4cSnd);

INCLUDE_ASM(BgmEvCutSet__4cSndi);

INCLUDE_ASM(BgmEvCutCheck__4cSndi);

INCLUDE_ASM(BgmEvSet__4cSnd6eBgmPt9eBgmReqNo);

INCLUDE_ASM(BgmEvStart__4cSnd6eBgmPt9eBgmReqNoi);

INCLUDE_ASM(func_002D1DD0);

INCLUDE_ASM(func_002D1E18);

INCLUDE_ASM(BgmEvPause__4cSnd6eBgmPt9eBgmReqNo);

INCLUDE_ASM(BgmEvReStart__4cSnd6eBgmPt9eBgmReqNoi);

INCLUDE_ASM(BgmEvFadeSet__4cSnd6eBgmPt9eBgmReqNofff);

INCLUDE_ASM(BgmEvAllSuspend__4cSndf);

INCLUDE_ASM(BgmEvAllSignal__4cSndf);

INCLUDE_ASM(BgmFadeOutAll__4cSndf6eBgmPt9eBgmReqNo);

INCLUDE_ASM(func_002D2228);

INCLUDE_ASM(func_002D22B0);

INCLUDE_ASM(func_002D22F0);

INCLUDE_ASM(BgmHitBeSet__4cSndbUs);

INCLUDE_ASM(func_002D2CF0);

INCLUDE_ASM(SetBgmLevel__4cSndi9eBgmReqNoif);

INCLUDE_ASM(GetBgmData__4cSndi);

INCLUDE_ASM(GetBgm__4cSndi);

INCLUDE_ASM(func_002D2DC8);

INCLUDE_ASM(func_002D2E38);

INCLUDE_ASM(func_002D2EE8);

INCLUDE_ASM(func_002D2F78);

INCLUDE_ASM(func_002D3020);

INCLUDE_ASM(func_002D3050);

INCLUDE_ASM(func_002D30E0);

INCLUDE_ASM(func_002D3110);

INCLUDE_ASM(func_002D3190);

INCLUDE_ASM(func_002D31B0);

INCLUDE_ASM(func_002D31E0);
