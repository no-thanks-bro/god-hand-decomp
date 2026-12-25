/* The part of the C library that the game uses for text. */
#ifndef _STDIO_H_
#define _STDIO_H_

extern "C" {
int printf(const char *format, ...);
int sprintf(char *out, const char *format, ...);
}

#endif
