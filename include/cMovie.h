/* The films: at most three at a time, each with a number that Start gives out. */
#ifndef CMOVIE_H
#define CMOVIE_H

#include "types.h"
#include "cMoviePlayer.h"

class cHeap;

/* the films of the disc. GUESS: the names */
enum eMovieNo {
    MOVIE_CLOVER,
    MOVIE_STAFF,      /* plays at once and to its end */
    MOVIE_STAFF_SKIP, /* the same film, but it waits for PauseOff and can be skipped */
    MOVIE_PUBLIC,
    MOVIE_ORDER,
    MOVIE_E3,
    MOVIE_NUM
};

class cMovie {
public:
    enum {
        PLAYER_NUM = 3,
        ALLOC_NUM = 64
    };

    /* what GetStatus returns */
    enum eStatus {
        STATUS_NONE = 0,  /* there is no such film (any more) */
        STATUS_READY = 1, /* it is being prepared */
        STATUS_PLAY = 2,
        STATUS_END = 3
    };

    /* a piece of memory for the player; GUESS: the names */
    struct ALLOC {
        ALLOC() { clear(); }
        void clear();

        void *m_p;      /* 0x0 0: free */
        cHeap *m_pHeap; /* 0x4 where it comes from */
    };

    cMovie();

    void Init();
    void Finish();
    void Move();
    void ExecServer();
    int Start(int no, bool unused); /* the number of the film, 0: no player is free */
    int StartMemory(const void *pData, u32 size);
    void PauseOff(u32 id);
    void Stop(u32 id);
    void StopAll();
    int MoveEndCk(); /* Move; 1: no film is left */
    int GetStatus(u32 id);
    int GetFreeNo(); /* -1: none */
    int NewId();
    cMoviePlayer *GetPlayer(u32 id);
    ALLOC *SearchAlloc(void *p); /* 0: a free one */
    void *Alloc(void *obj, u32 size);
    void Free(void *obj, void *p);

    static cMoviePlayer m_Player[PLAYER_NUM];

    cMoviePlayer *m_pPlayer;  /* 0x000 */
    int m_Id[PLAYER_NUM];     /* 0x004 0: free */
    int m_LastId;             /* 0x010 */
    u8 m_IsMove;              /* 0x014 a film is there */
    u32 m_StopGame;           /* 0x018 a bit for each film that the game waits for */
    ALLOC m_Alloc[ALLOC_NUM]; /* 0x01C */
};

extern cMovie Movie;

#endif
