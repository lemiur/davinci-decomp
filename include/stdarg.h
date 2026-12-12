#ifndef MSL_STDARG_H
#define MSL_STDARG_H

typedef char* va_list;
#define va_start(ap, last) ((ap) = (char*)&(last) + 8)
#define va_end(ap) ((void)0)

#endif
