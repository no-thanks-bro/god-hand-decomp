/* Functions with any number of arguments. The registers of the arguments lie behind each other on the stack, 8 bytes for each;
   the first one behind those that have a name is where the list begins. */
#ifndef _STDARG_H_
#define _STDARG_H_

typedef char *va_list;

#define va_start(ap, last) \
    ((ap) = (va_list)__builtin_next_arg(last) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0))
#define va_end(ap)

#endif
