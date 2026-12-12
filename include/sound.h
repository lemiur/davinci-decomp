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

typedef struct SOUND_STREAM_INFO
{
	unsigned int MaxIOPRAM;
	unsigned char CDError;
	unsigned char CDReady;
	unsigned char CDInternalError;
	unsigned char CDAccess;
	unsigned char CDStatus;
	unsigned char CDChannel;
	unsigned int WriteAddress;
	unsigned char Type;
	unsigned char Status;
	unsigned char Active;
	unsigned char SPUChannel;
	unsigned char PlayHalf;
	unsigned short Envelope;
	unsigned int FileID;
	unsigned int SPUAddress;
	int SPUPitch;
	unsigned int DestinationAddress;
	unsigned int EEDataSize;
	unsigned int EETranSize;
	unsigned int EETranCount;
	unsigned int PlayOffset;
	unsigned int IOPAddress;
	unsigned int UserTransferStatus;
	unsigned short Priority;
	unsigned char Time_Frames;
	unsigned char Time_Seconds;
	unsigned char Time_Minutes;
	unsigned int Time_Hours;
} SOUND_STREAM_INFO;

typedef struct SOUND_MIH_INFO
{
	unsigned int MIHSize;
	unsigned int MIHPad;
	unsigned int NumberOfFiles;
	unsigned int ID;
	unsigned int TrackSize;
	unsigned int Tracks;
	unsigned int Pitch;
	unsigned int EndOffset;
} SOUND_MIH_INFO;

#ifdef __cplusplus
extern "C" {
#endif

int SOUND_GetMIHInfo(unsigned int HeaderInfo, SOUND_MIH_INFO* buffer, unsigned int offset);
int SOUND_FindFreeSPUChannel(int start, int end);
void SOUND_SetChannelEffectOn(int channel);
void SOUND_SetChannelEffectOff(int channel);
void SOUND_SetStreamParent_Int(int StrmChan, int Track, unsigned int TrackSize);
void SOUND_SetStreamChild_Int(unsigned int StrmChan, unsigned int Parent, unsigned int SPUChan, unsigned int Track, int VolL, int VolR, unsigned int SPUAddr);
int SOUND_GetStreamInfo(unsigned int stream, SOUND_STREAM_INFO* buffer);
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

int SOUND_SetChannelVolumeSmooth(short i, short voll, short volr);
int SOUND_StopSound(int SPUChannel);
int SOUND_GetKeyStatus(int channel);
int SOUND_PauseSPUChannels(unsigned int First, unsigned int Last);
int SOUND_ResumeSPUChannels(unsigned int First, unsigned int Last);
int SOUND_SetChannelPitch(int Chan, int Pch);
int SOUND_StopStream(int Chan);
unsigned int SOUND_HzToSPU(int hz);
int FlushIOPCommand(int type);
unsigned int SOUND_GetIOPCounter(void);
void SOUND_PatchSFX(unsigned int ID, unsigned int SPUAddr);
int SOUND_TransferDataToIOP(unsigned int source, unsigned int dest, unsigned int size, int wait);
void SOUND_TransIOPToSPU(unsigned int IOPAddress, unsigned int SPUAddress, unsigned int Size);
int SOUND_InitIOP(void);
void SOUND_InitSPU(void);
void SOUND_InitStreamData(int loadtype, int maxfiles, int maxsfx);
int SOUND_SetEffectBufferAddress(unsigned int address1, unsigned int address2);
int SOUND_ResizeSPUBuffer(int strm, unsigned int size);
unsigned int SOUND_CreateFileInfo(int ID, const char* filename, unsigned int offset);
void SOUND_CloseEverything(void);
int SOUND_HandleCDErrors(void);
int SOUND_SetFastLoadMode(int type);
void SOUND_AllChannelEffectsOn(int core);
void SOUND_AllChannelEffectsOff(int core);
void SOUND_DisableEffects(int core);
void SOUND_SetEffectMasterVolume(int core, int voll, int volr);
int SOUND_EnableEffects(int core, int type, int depl, int depr, int delay, int feedback);
int SOUND_PlaySFXLoop(unsigned int ID, int Chan, int VL, int VR, int Spd, int at, int rl, unsigned int Loop);
int SOUND_PlayStream(int Stream, int StrmChan, int Channel, int VL, int VR, int Spd, int flag, int at, int rl);

#ifdef __cplusplus
}
#endif

#endif
