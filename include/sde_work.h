#ifndef SDE_WORK_H
#define SDE_WORK_H

/* the work of the driver, in the order of the memory */

#include "cAdx.h"
#include "sde_ssq.h"
#include "sde_system.h"

enum {
    SDE_IOP_ORDER_NUM = 80, /* what is left of the buffer of the orders */
    SDE_IOP_STAT_NUM = 272  /* and of the buffer of the states */
};

/* the orders for the sound processor, together SDE_IOP_BUF_SIZE */
extern SDE_VOICE_OUT Sde_voice_out[SDE_VOICE_HARD];
extern SDE_STR_OUT Sde_str_out[SDE_STR_MAX];
extern SDE_EFX Sde_efx_out[SDE_SYSTEM_WORK::CORE_MAX];
extern int Sde_iop_order[SDE_IOP_ORDER_NUM];

/* what it answers, together SDE_IOP_BUF_SIZE */
extern SDE_VOICE_STAT Sde_voice_stat[SDE_VOICE_HARD];
extern SDE_STR_STAT Sde_str_stat[SDE_STR_MAX];
extern SDE_EFX Sde_efx_stat[SDE_SYSTEM_WORK::CORE_MAX]; /* GUESS: nothing reads it, it has the place of Sde_efx_out */
extern int Sde_iop_stat[SDE_IOP_STAT_NUM];

extern SDE_ISS_REQ Sde_iss_req[SDE_ISS_REQ_MAX];
extern SDE_CHANNEL Sde_channel[SDE_VOICE_MAX];
extern SDE_VOICE Sde_voice[SDE_VOICE_MAX];
extern SDE_ISS_HED Sde_iss_hed[SDE_ISS_BLK_MAX];
extern SDE_STR_HED Sde_str_hed[SDE_STR_BLK_MAX];
extern SDE_STR_REQ Sde_str_req[SDE_STR_REQ_MAX];
extern SDE_STR_WORK Sde_str_work[SDE_STR_MAX];
extern SDE_SSQ_HED Sde_ssq_hed[SDE_SSQ_BLK_MAX];
extern SDE_SSQ_REQ Sde_ssq_req[SDE_SSQ_REQ_MAX];
extern SDE_SSQ_WORK Sde_ssq_work[SDE_SSQ_MAX];
extern SDE_LONG_HED *Sde_long_hed[SDE_LONG_BLK_MAX];

#endif
