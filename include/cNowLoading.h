/* The sign that the game is loading; it has a task of its own. */
#ifndef CNOWLOADING_H
#define CNOWLOADING_H

class cNowLoading {
public:
    void executeTask();
    void exitTask();
};

extern cNowLoading *NowLoading;

#endif
