#ifndef STDLIB_H
#define STDLIB_H

#define RAND_MAX 2147483647

#ifdef __cplusplus
extern "C" {
#endif

int abs(int value);
int rand(void);

#ifdef __cplusplus
}
#endif

#endif
