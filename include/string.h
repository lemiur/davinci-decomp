#ifndef STRING_H
#define STRING_H

#ifdef __cplusplus
extern "C" {
#endif

void* memset(void* dst, int value, unsigned int size);
void* memcpy(void* dst, const void* src, unsigned int size);
void* memmove(void* dst, const void* src, unsigned int size);
int memcmp(const void* a, const void* b, unsigned int size);
char* strcpy(char* dst, const char* src);
char* strncpy(char* dst, const char* src, unsigned int size);
char* strcat(char* dst, const char* src);
int strcmp(const char* a, const char* b);
int strcasecmp(const char* a, const char* b);
int strncmp(const char* a, const char* b, unsigned int size);
int strncasecmp(const char* a, const char* b, unsigned int size);
unsigned int strlen(const char* s);
char* strstr(const char* s, const char* find);
char* strchr(const char* s, int c);
char* strrchr(const char* s, int c);

#ifdef __cplusplus
}
#endif

#endif
