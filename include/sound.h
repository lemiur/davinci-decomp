#ifndef SOUND_H
#define SOUND_H

typedef struct SOUND_FILE_INFO SOUND_FILE_INFO;
struct SOUND_FILE_INFO
{
	unsigned int LSN;
	unsigned int Size;
	unsigned int Source;
	unsigned int Counter;
	int ATOpenFlag;
	int ATOpenID;
};

typedef struct SOUND_FASTLOAD_INFO SOUND_FASTLOAD_INFO;
struct SOUND_FASTLOAD_INFO
{
	unsigned int StreamChannel;
	unsigned int TotalSize;
	unsigned int LoadSize;
	unsigned int Status;
	unsigned int AllowLoad;
	unsigned int EEStatus;
	unsigned int IOPStatus;
	unsigned int LoadStatus;
	unsigned int EEAddress;
	unsigned int Counter;
	unsigned int FileID;
};

#ifdef __cplusplus
extern "C" {
#endif

int SOUND_GetFastLoadInfo(SOUND_FASTLOAD_INFO* info);
void SOUND_SetFastLoadCallback(int (*callback)(void));
void SOUND_InitWaitUpdate(void);
void SOUND_SetWaitUpdate(void);
int SOUND_CheckForUpdate(void);
void SOUND_CloseWaitUpdate(void);
int SOUND_FlushIOPCommand(int type);
unsigned char SOUND_GetFileInfo(const char* filename);
unsigned char SOUND_ReturnFileInfo(SOUND_FILE_INFO* FileInfo);
unsigned int SOUND_SetFileInfo(int ID, unsigned int LSN, unsigned int size, int source, unsigned int offset);
void SOUND_StoreHOST0FileName(int id, const char* filename);
void SOUND_FreeFileID(int id);
void SOUND_SetFileOffsetAndPlaySize(int ID, unsigned int offset, unsigned int size);
int SOUND_LoadFile(unsigned int dest, unsigned int stream, int FileID, unsigned int address);

#ifdef __cplusplus
}
#endif

#endif
