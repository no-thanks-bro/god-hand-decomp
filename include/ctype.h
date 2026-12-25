/* The C library: kinds of characters. */
#ifndef _CTYPE_H_
#define _CTYPE_H_

#define _U 01

extern "C" const char _ctype_[];

#define isupper(c) ((_ctype_ + 1)[(unsigned)(c)] & _U)
#define tolower(c) ({ int __x = (c); isupper(__x) ? (__x - 'A' + 'a') : __x; })

#endif
