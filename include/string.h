/* The C library: memory and strings. */
#ifndef _STRING_H_
#define _STRING_H_

typedef __SIZE_TYPE__ size_t;

extern "C" {
void *memset(void *dst, int c, size_t size);
}

#endif
