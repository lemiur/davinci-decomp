/* Stand-in for the PS2 SDK's sifdev.h: only the declarations the reconstructed units use. */
#ifndef _SIFDEV_H_DEFS
#define _SIFDEV_H_DEFS

#define SCE_SEEK_SET 0
#define SCE_SEEK_CUR 1
#define SCE_SEEK_END 2

#ifdef __cplusplus
extern "C" {
#endif

int sceLseek(int fd, int offset, int where);

#ifdef __cplusplus
}
#endif

#endif
