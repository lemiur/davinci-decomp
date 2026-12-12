#ifndef STDIO_H
#define STDIO_H

#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

int printf(const char* format, ...);
int sprintf(char* dst, const char* format, ...);
int vsprintf(char* dst, const char* format, va_list args);

#ifdef __cplusplus
}
#endif

#endif
