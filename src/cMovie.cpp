#include <new>
#include <stdio.h>
#include "cMovie.h"
#include "Sys.h"
#include "display.h"
#include "memory.h"
#include "string.h"

extern volatile int TimerReset; /* 1: the interrupt of the picture sets the counter of timer 0 to 0, once */

cMovie Movie;

/* the second table is for all languages but Japanese */
static MOVIE_SET MovieSet[MOVIE_NUM] = {
    {"movie/clover.sfd", 640, 448, 0, 0, DISPLAY_W, DISPLAY_H, 0x600000, 0x11, 1, 2, 3, 0x7F, 0x50, 0x40000023},
    {"movie/staff.sfd", 512, 448, 0, 0, DISPLAY_W, DISPLAY_H, 0x800000, 0x11, 1, 2, 3, 0x7F, 0x50, 0x23},
    {"movie/staff.sfd", 512, 448, 0, 0, DISPLAY_W, DISPLAY_H, 0x800000, 0x11, 1, 2, 3, 0x50, 0x3C, 0x40000021},
    {"movie/public.sfd", 512, 448, 0, 0, DISPLAY_W, DISPLAY_H, 0x600000, 0x11, 1, 2, 3, 0x50, 0x3C, 0x40000021},
    {"movie/order.sfd", 512, 448, 0, 0, DISPLAY_W, DISPLAY_H, 0x600000, 0x11, 1, 2, 3, 0x50, 0x3C, 0x40000021},
    {"movie/e3.sfd", 512, 448, 0, 0, DISPLAY_W, DISPLAY_H, 0x600000, 0x11, 1, 2, 3, 0x50, 0x3C, 0x40000021}};

static MOVIE_SET MovieSetWorld[MOVIE_NUM] = {
    {"movie/clover.sfd", 640, 448, 0, 0, DISPLAY_W, DISPLAY_H, 0x600000, 0x11, 1, 2, 3, 0x7F, 0x50, 0x40000023},
    {"movie/staff_us.sfd", 512, 448, 0, 0, DISPLAY_W, DISPLAY_H, 0x800000, 0x11, 1, 2, 3, 0x7F, 0x50, 0x23},
    {"movie/staff_us.sfd", 512, 448, 0, 0, DISPLAY_W, DISPLAY_H, 0x800000, 0x11, 1, 2, 3, 0x50, 0x3C, 0x40000021},
    {"movie/public.sfd", 512, 448, 0, 0, DISPLAY_W, DISPLAY_H, 0x600000, 0x11, 1, 2, 3, 0x50, 0x3C, 0x40000021},
    {"movie/order.sfd", 512, 448, 0, 0, DISPLAY_W, DISPLAY_H, 0x600000, 0x11, 1, 2, 3, 0x50, 0x3C, 0x40000021},
    {"movie/e3.sfd", 512, 448, 0, 0, DISPLAY_W, DISPLAY_H, 0x600000, 0x11, 1, 2, 3, 0x50, 0x3C, 0x40000021}};

cMoviePlayer cMovie::m_Player[PLAYER_NUM];

static void *movieMalloc(void *obj, u32 size) {
    return Movie.Alloc(obj, size);
}

static void movieFree(void *obj, void *p) {
    Movie.Free(obj, p);
}

cMovie::cMovie() : m_pPlayer(m_Player) {
}

void cMovie::Init() {
    m_LastId = 0;
    m_IsMove = 0;
    m_StopGame = 0;
    m_pPlayer = m_Player;

    MWS_PLY_INIT_SFD prm;
    memset(&prm, 0, sizeof(prm));
    prm.vhz = 59.94f;
    prm.disp_cycle = 1;
    prm.disp_latency = 1;
    prm.dec_svr = 0;
    mwPlyInitSfdFx(&prm);
    mwPlySetTimerCh(-1);
    mwPlySetMallocFn(movieMalloc, movieFree, 0);
    cMoviePlayer *pPlayer = m_pPlayer;
    for (int i = 0; i < PLAYER_NUM; i++, pPlayer++) {
        pPlayer->Release();
        m_Id[i] = 0;
    }
}

void cMovie::Finish() {
    mwPlyFinishSfdFx();
}

void cMovie::Move() {
    bool isMove = false;
    m_IsMove = isMove;
    cMoviePlayer *pPlayer = m_pPlayer;
    for (int i = 0; i < PLAYER_NUM; i++, pPlayer++) {
        if (!pPlayer->isUse()) {
            if (m_Id[i]) {
                m_Id[i] = 0;
                if (m_StopGame) {
                    m_StopGame &= ~(1 << i);
                    if (m_StopGame == 0) {
                        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_MODEL);
                        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL);
                        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EM);
                        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_OM);
                        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EFFECT);
                        bitOffTop(&Sys.m_StopFlag2, 7);
                        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_FILTER);
                        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_SCROLL);
                    }
                }
            }
        } else {
            pPlayer->Move();
            isMove = true;
            m_IsMove = isMove;
        }
    }
}

void cMovie::ExecServer() {
    if (m_IsMove) {
        mwPlyExecServer();
    }
}

int cMovie::Start(int no, bool unused) {
    int free = GetFreeNo();
    if (free < 0) {
        return 0;
    }
    cMoviePlayer *pPlayer = &m_pPlayer[free];
    MOVIE_SET *pSet;
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        pSet = &MovieSet[no];
    } else {
        pSet = &MovieSetWorld[no];
    }
    pPlayer->Start(pSet);
    m_Id[free] = NewId();
    if (pSet->flag & MOVIE_SET::FLAG_STOP_GAME) {
        m_StopGame |= 1 << free;
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_MODEL);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EM);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_OM);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EFFECT);
        bitOnTop(&Sys.m_StopFlag2, 7);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_FILTER);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_SCROLL);
    }
    TimerReset = 1;
    bitOnTop(&Sys.m_Flag5e4[0], cSys::FLAG5E4_MOVIE);
    return m_Id[free];
}

/* A film from memory. GUESS: nothing calls this function, all that is left of it in the game is its text */
int cMovie::StartMemory(const void *pData, u32 size) {
    char path[256];
    sprintf(path, "MFS:%08x.%08x", (u32)pData, size);
    int free = GetFreeNo();
    if (free < 0) {
        return 0;
    }
    MovieSet[MOVIE_CLOVER].path = path;
    m_pPlayer[free].Start(&MovieSet[MOVIE_CLOVER]);
    TimerReset = 1;
    m_Id[free] = NewId();
    return m_Id[free];
}

void cMovie::PauseOff(u32 id) {
    cMoviePlayer *pPlayer = GetPlayer(id);
    if (pPlayer) {
        pPlayer->PauseOff();
    }
}

void cMovie::Stop(u32 id) {
    cMoviePlayer *pPlayer = GetPlayer(id);
    if (pPlayer) {
        pPlayer->Stop();
    }
    bitOffTop(&Sys.m_Flag5e4[0], cSys::FLAG5E4_MOVIE);
}

void cMovie::StopAll() {
    for (int i = 0; i < PLAYER_NUM; i++) {
        if (m_pPlayer[i].isUse()) {
            m_pPlayer[i].Stop();
        }
    }
    bitOffTop(&Sys.m_Flag5e4[0], cSys::FLAG5E4_MOVIE);
}

int cMovie::MoveEndCk() {
    Move();
    for (int i = 0; i < PLAYER_NUM; i++) {
        if (m_pPlayer[i].isUse() == 1) {
            return 0;
        }
    }
    return 1;
}

int cMovie::GetStatus(u32 id) {
    cMoviePlayer *pPlayer = GetPlayer(id);
    if (pPlayer) {
        switch (pPlayer->GetStat()) {
        case cMoviePlayer::STAT_PREP:
            return STATUS_READY;
        case cMoviePlayer::STAT_PLAYING:
            return STATUS_PLAY;
        case cMoviePlayer::STAT_STOP:
        case cMoviePlayer::STAT_DECEND:
        case cMoviePlayer::STAT_PLAYEND:
        case cMoviePlayer::STAT_ERROR:
            return STATUS_END;
        }
    }
    return STATUS_NONE;
}

int cMovie::GetFreeNo() {
    for (int i = 0; i < PLAYER_NUM; i++) {
        if (!m_pPlayer[i].isUse()) {
            return i;
        }
    }
    return -1;
}

int cMovie::NewId() {
    m_LastId++;
    if (m_LastId == 0) {
        m_LastId = 1;
    }
    return m_LastId;
}

cMoviePlayer *cMovie::GetPlayer(u32 id) {
    if (id == 0) {
        return 0;
    }
    for (int i = 0; i < PLAYER_NUM; i++) {
        if (m_Id[i] == id) {
            return &m_pPlayer[i];
        }
    }
    return 0;
}

cMovie::ALLOC *cMovie::SearchAlloc(void *p) {
    for (int i = 0; i < ALLOC_NUM; i++) {
        if (m_Alloc[i].m_p == p) {
            return &m_Alloc[i];
        }
    }
    return 0;
}

inline void cMovie::ALLOC::clear() {
    m_p = 0;
    m_pHeap = 0;
}

inline void *cMovie::Alloc(void *obj, u32 size) {
    cHeap *heap[] = {&RoomHeap, &SoundHeap};
    ALLOC *pAlloc = SearchAlloc(0);
    if (pAlloc == 0) {
        return 0;
    }
    for (int i = 0; i < 2; i++) {
        void *p = _MemoryAlloc(size, 128, *heap[i]);
        if (p) {
            pAlloc->m_p = p;
            pAlloc->m_pHeap = heap[i];
            return p;
        }
    }
    return 0;
}

inline void cMovie::Free(void *obj, void *p) {
    ALLOC *pAlloc = SearchAlloc(p);
    cHeap *pHeap = pAlloc->m_pHeap;
    if (pAlloc->m_p) {
        pHeap->free(pAlloc->m_p);
    }
    pAlloc->clear();
}
