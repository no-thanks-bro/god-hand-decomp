#ifndef CSND_H
#define CSND_H

class cObj; class cParts;
enum eSeBlk { eSeBlk_2 = 2 };
class cSnd { public: int SeCall(eSeBlk, short, cObj &, cObj *, cParts *, unsigned int, int); };
extern cSnd Snd;
#endif
