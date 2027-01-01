/* The integer and floating point types. `long` has 64 bits. */
#ifndef TYPES_H
#define TYPES_H

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long s64;
typedef unsigned long u64;
typedef int s128 __attribute__((mode(TI)));
typedef unsigned int u128 __attribute__((mode(TI)));
typedef float f32;

/* how many elements an array has */
#define ARRAY_NUM(array) ((int)(sizeof(array) / sizeof((array)[0])))

#ifndef NULL
#define NULL 0
#endif

#endif
