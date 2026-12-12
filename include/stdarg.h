#ifndef MSL_STDARG_H
#define MSL_STDARG_H

typedef char* va_list;

// The EE ABI passes the first eight arguments in doubleword register slots.
#define va_start(ap, last) ((ap) = (char*)__builtin_next_arg(last) - \
	(__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8))
#define va_arg(ap, type) (*(type*)(((ap) += ((sizeof(type) + 7) & ~7)) - ((sizeof(type) + 7) & ~7)))
#define va_end(ap) ((void)0)

#endif
