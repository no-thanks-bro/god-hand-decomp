/* The part of the C library that the game uses for text. */
#ifndef _STDIO_H_
#define _STDIO_H_

#include <stdarg.h>

extern "C" {
int printf(const char *format, ...);
int sprintf(char *out, const char *format, ...);
int sscanf(const char *in, const char *format, ...);
int vsprintf(char *out, const char *format, va_list args);
}

#endif
