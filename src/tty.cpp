/* What the C library calls for the standard output: the window of the developer's PC. */
#include <new>

#include "sifdev.h"

static int TtyFile;

extern "C" {

int ttyOpen() {
    TtyFile = sceOpen("tty00:", SCE_WRONLY);
    return 1;
}

int ttyWrite(const char *text, int size) {
    sceWrite(TtyFile, text, size);
    return size;
}

void ttyClose() {
}

}
