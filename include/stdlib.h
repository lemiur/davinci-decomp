#ifndef STDLIB_H
#define STDLIB_H

#define RAND_MAX 2147483647

#ifdef __cplusplus
extern "C" {
#endif

int abs(int value);
int rand(void);
void qsort(void* base, unsigned int count, unsigned int size, int (*compare)(const void*, const void*));
void exit(int status);

#ifdef __cplusplus
}
#endif

#endif
