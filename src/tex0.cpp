#include "texture.h"

/* GUESS: the name; the functions that used it were removed from the game, known is only that it holds one empty text */
extern const char *const TexEmptyText = "";

cTex0::cTex0() {
}

void getTex0Size(const u64 *pTex0, int *pWidth, int *pHeight) {
    *pWidth = 1 << ((const sceGsTex0 *)pTex0)->TW;
    *pHeight = 1 << ((const sceGsTex0 *)pTex0)->TH;
}
