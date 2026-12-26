/* The C library: memory and strings. */
#ifndef _STRING_H_
#define _STRING_H_

typedef __SIZE_TYPE__ size_t;

extern "C" {
void *memset(void *dst, int c, size_t size);
void *memcpy(void *dst, const void *src, size_t size);
void *memmove(void *dst, const void *src, size_t size);
int strcmp(const char *a, const char *b);
char *strchr(const char *s, int c);
int strncasecmp(const char *a, const char *b, size_t n);
char *strcpy(char *dst, const char *src);
char *strtok(char *s, const char *delimiters);
}

#endif
