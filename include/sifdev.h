/* Stand-in for the PS2 SDK's sifdev.h: only the declarations the reconstructed units use. */
#ifndef _SIFDEV_H_DEFS
#define _SIFDEV_H_DEFS

#define SCE_RDONLY 0x0001
#define SCE_WRONLY 0x0002
#define SCE_RDWR 0x0003
#define SCE_APPEND 0x0100
#define SCE_CREAT 0x0200
#define SCE_TRUNC 0x0400

#define SCE_SEEK_SET 0
#define SCE_SEEK_CUR 1
#define SCE_SEEK_END 2

#ifdef __cplusplus
extern "C" {
#endif

struct sce_stat
{
	unsigned int st_mode;
	unsigned int st_attr;
	unsigned int st_size;
	unsigned char st_ctime[8];
	unsigned char st_atime[8];
	unsigned char st_mtime[8];
	unsigned int st_hisize;
	unsigned int st_private[6];
};

void sceFsReset();
int sceMkdir(const char* path, int mode);
int sceGetstat(const char* path, sce_stat* stats);
int sceOpen(const char* name, int flags, ...);
int sceClose(int fd);
int sceRead(int fd, void* buffer, int size);
int sceWrite(int fd, const void* buffer, int size);
int sceLseek(int fd, int offset, int where);
int scePrintf(const char* format, ...);

#ifdef __cplusplus
}
#endif

#endif
