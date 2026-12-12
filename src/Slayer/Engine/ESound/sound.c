// sound.c -- EE command queue for the IOP sound driver
// flags: -lang=c -sdatathreshold 4
// C linkage throughout. Eight-byte masks and reverb arrays use HI16/LO16, four-byte globals use GP.
#include <sound.h>
#include <kernel.h>
#include <string.h>
#include <sifrpc.h>

#define SPU_VOICES_PER_CORE 24
#define SPU_VOICES (2 * SPU_VOICES_PER_CORE)
#define SPU_SAMPLE_RATE 48000
#define UNCACHED_SEGMENT 0x20000000

// Command numbers shared with the sound module on the IOP.
enum
{
	CMD_PLAY_STREAM = 1,
	CMD_SET_PITCH = 3,
	CMD_STOP_SOUND = 4,
	CMD_STOP_STREAM = 5,
	CMD_INIT_SPU = 7,
	CMD_GET_STATUS = 9,
	CMD_INIT_STREAM = 12,
	CMD_ALLOCATE_STREAM = 13,
	CMD_SET_SPU_ADDRESS = 14,
	CMD_FREE_STREAM = 15,
	CMD_STREAM_LIMIT = 16,
	CMD_ENABLE_EFFECTS = 19,
	CMD_DISABLE_EFFECTS = 20,
	CMD_EFFECT_VOLUME = 21,
	CMD_ALL_EFFECTS_ON = 22,
	CMD_ALL_EFFECTS_OFF = 23,
	CMD_CHANNEL_EFFECT_ON = 24,
	CMD_CHANNEL_EFFECT_OFF = 25,
	CMD_PATCH_SFX = 28,
	CMD_GET_FILE = 29,
	CMD_SET_FILE = 30,
	CMD_CREATE_FILE = 31,
	CMD_FREE_FILE = 32,
	CMD_HOST_NAME = 34,
	CMD_FREE_ALL_FILES = 36,
	CMD_FILE_RANGE = 41,
	CMD_INIT_CD = 42,
	CMD_STREAM_PARENT = 43,
	CMD_STREAM_CHILD = 44,
	CMD_SET_EE_ADDRESS = 49,
	CMD_SET_IOP_ADDRESS = 50,
	CMD_IOP_TO_SPU = 52,
	CMD_PLAY_SFX_LOOP = 57,
	CMD_WAIT_UPDATE = 73,
	CMD_FAST_LOAD = 81,
	CMD_RESIZE_SPU_BUFFER = 82,
	CMD_SET_SPU_REGISTER = 92,
	CMD_VOLUME_SMOOTH = 96,
	CMD_PAUSE = 101,
	CMD_RESUME = 102,
	CMD_EFFECT_BUFFER = 103
};

volatile int SOUND_MTSafe = -1; // volatile: sound threads recheck ownership before sleeping
volatile int SOUND_ThreadSleep[256]; // volatile: thread IDs exchanged under interrupt masking
volatile unsigned char SOUND_SleepCount; // volatile: shared thread queue tail
volatile unsigned char SOUND_WakeCount; // volatile: shared thread queue head
int SOUND_Command = -1;
unsigned int SOUND_DataCounter;
short SOUND_BufferFull;
unsigned short IOPCommandData[1024];
unsigned int SOUND_MSChannelUseMask[2] = { 0x00ffffff, 0x00ffffff };
unsigned char SOUND_SPUKeyStatus[SPU_VOICES];
unsigned int SOUND_MSUpdate[32];
unsigned int SOUND_CurrentMSUpdate;
int SOUND_IOP_COUNTER;
int (*SOUND_UserRPC_Callback)(void);

unsigned int SOUND_FILE_LSN;
unsigned int SOUND_FILE_SIZE;
int SOUND_FILE_SOURCE;
int SOUND_FILE_AT_OPEN = -1;
int SOUND_FILE_AT_ID = -1;
int SOUND_FILE_COUNTER = 255;

void SOUND_CopyIOPBuffer(void);
void SOUND_EndCommand(void);

static inline void SOUND_Lock(void)
{
	int thread = GetThreadId();
	if (SOUND_MTSafe != -1 && SOUND_MTSafe != thread)
	{
		DIntr();
		SOUND_ThreadSleep[SOUND_SleepCount] = thread;
		SOUND_SleepCount++;
		EIntr();
		SleepThread();
	}
	SOUND_MTSafe = thread;
}

static inline void SOUND_Unlock(void)
{
	if (SOUND_SleepCount != SOUND_WakeCount)
	{
		int thread;
		DIntr();
		thread = SOUND_ThreadSleep[SOUND_WakeCount];
		SOUND_WakeCount++;
		EIntr();
		WakeupThread(thread);
	}
	SOUND_MTSafe = -1;
}

static inline void SOUND_StartCommand(int command)
{
	if (SOUND_Command == -1)
	{
		SOUND_DataCounter = 0;
		SOUND_Command = command;
	}
}

static inline void SOUND_AddData(short data)
{
	if (SOUND_BufferFull != 1)
	{
		IOPCommandData[SOUND_DataCounter] = data;
		SOUND_DataCounter++;
	}
}

unsigned int SOUND_CurrentReverb[2];
unsigned int SOUND_CurrentReverbSize[2];
int SOUND_LastStream;
int SOUND_IOPThreadPriority = 40;
int SOUND_StreamInit;
unsigned short senddata[1024];
int IOP_Cnt;
char SOUND_GETSTATUS_FLAG;
volatile int SOUND_TransFlag[1]; // volatile: RPC completion releases the waiting EE thread
unsigned int SOUND_COMMAND_COUNTER;

static inline void SOUND_AddLong(unsigned int data)
{
	if (SOUND_BufferFull != 1)
	{
		IOPCommandData[SOUND_DataCounter] = data >> 16;
		SOUND_DataCounter++;
		IOPCommandData[SOUND_DataCounter] = data;
		SOUND_DataCounter++;
	}
}

int SOUND_SetFileIDCounter;
unsigned char SOUND_GetInfoCounter;
unsigned int SOUND_USER_TRANSFER_STATUS;

static inline void SOUND_AddString(const char* text)
{
	if (SOUND_BufferFull != 1)
	{
		char* dst = (char*)IOPCommandData;
		int length;
		dst += SOUND_DataCounter * 2;
		strcpy(dst, text);
		length = strlen(text);
		dst += length;
		*dst = 0;
		SOUND_DataCounter += (length + 2) / 2;
	}
}
static inline int SOUND_NextFileID(void)
{
	int id = SOUND_SetFileIDCounter++;
	if (SOUND_SetFileIDCounter == -1)
		SOUND_SetFileIDCounter = 0;
	return id;
}

#define STREAM_VOICE_BASE 64
#define NO_STREAM 255
#define STREAM_STOPPING 3
#define SPU_RESERVED 3

#define EFFECT_END_MASK 0x1ffff
#define MASTER_UNITY 4096

char SOUND_STREAM_STATUS[SPU_VOICES];
char SOUND_SPU2StreamRef[SPU_VOICES] =
{
	255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
	255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255
};

unsigned int SOUND_EffectBuffer[2] = { 0x1fffff, 0x1dffff };
short SOUND_VolL[SPU_VOICES];
short SOUND_VolR[SPU_VOICES];
unsigned int SOUND_SPU_MasterVol[SPU_VOICES];
short SOUND_MasterVolumeLeft[4] = { MASTER_UNITY, MASTER_UNITY, MASTER_UNITY, MASTER_UNITY };
short SOUND_MasterVolumeRight[4] = { MASTER_UNITY, MASTER_UNITY, MASTER_UNITY, MASTER_UNITY };
int SOUND_MasterL;
int SOUND_MasterR;

typedef struct SOUND_MEM_ALLOC
{
	unsigned int Address;
	unsigned int Size;
	unsigned int Next;
	int SFX_ID;
	unsigned char SFX_ID_Used;
} SOUND_MEM_ALLOC;

unsigned int SOUND_MemAllocBuffer;
unsigned short SOUND_MemAllocCounter;
unsigned int SOUND_ALLOC_COUNTER;
void (*SOUND_FreeFunc)(void*);
void StdFree(void* ptr);

static inline void SOUND_RecordSFX(unsigned int ID, unsigned int address)
{
	if (SOUND_MemAllocBuffer)
	{
		int i;
		SOUND_MEM_ALLOC* entry = (SOUND_MEM_ALLOC*)SOUND_MemAllocBuffer;
		for (i = 0; i < SOUND_MemAllocCounter; entry++, i++)
		{
			if (entry->Address == address)
			{
				entry->SFX_ID = ID;
				entry->SFX_ID_Used = 1;
				break;
			}
		}
	}
}

static inline int SOUND_ScaleVolume(int volume, int master)
{
	int phase = 0;
	if (volume >= 0x4000)
	{
		phase = 1;
		volume = 0x7fff - volume;
	}
	volume = volume * master / MASTER_UNITY;
	if (phase == 1)
		volume = 0x7fff - volume;
	return volume;
}

static inline void SOUND_ApplyMaster(int channel, int left, int right)
{
	int group;
	SOUND_VolL[channel] = left;
	SOUND_VolR[channel] = right;
	if (!SOUND_SPU_MasterVol[channel])
	{
		SOUND_MasterL = (short)left;
		SOUND_MasterR = (short)right;
	}
	else
	{
		group = ((int)SOUND_SPU_MasterVol[channel] >> 16) - 1;
		SOUND_MasterL = SOUND_ScaleVolume(SOUND_VolL[channel], SOUND_MasterVolumeLeft[group]);
		SOUND_MasterR = SOUND_ScaleVolume(SOUND_VolR[channel], SOUND_MasterVolumeRight[group]);
	}
}

static inline int SOUND_StreamFromChannel(unsigned int channel)
{
	int stream;
	if (channel > SPU_VOICES - 1)
		return -2;
	stream = SOUND_SPU2StreamRef[channel];
	if (stream == NO_STREAM)
		return -1;
	return stream;
}

static inline unsigned long SOUND_ChannelMask(int channel)
{
	return channel < SPU_VOICES_PER_CORE ?
		(1UL << channel) & SOUND_MSChannelUseMask[0] :
		(1UL << (channel - SPU_VOICES_PER_CORE)) & SOUND_MSChannelUseMask[1];
}

sceSifClientData jgCd;

static inline void SOUND_Free(void* ptr)
{
	SOUND_ALLOC_COUNTER--;
	if (SOUND_FreeFunc == 0)
		StdFree(ptr);
	else
		SOUND_FreeFunc(ptr);
}

#define FAST_LOAD_RPC_ID 0x12344321
#define FAST_LOAD_INVALIDATE 999

sceSifQueueData SOUND_rpcqd;
sceSifServeData SOUND_rpcsd;
unsigned int SOUND_rpcarg[64];
unsigned int SOUND_packet[16];
volatile SOUND_FASTLOAD_INFO SOUND_FastLoad; // volatile: shared between RPC and EE threads
volatile char SOUND_FLoad; // volatile: RPC interrupts the status copy
int SOUND_FastLoadInCallback;
int SOUND_RPC_th;
char* SOUND_INTERNALStack;

void* SOUND_FASTLOAD_RPC(unsigned int, void* pdata, int);
int SOUND_DSP_CHECKSUM;
unsigned int sbuff2[512];
unsigned short senddata2[1024];
char SOUND_STREAM_TYPE[SPU_VOICES];
char SOUND_STREAM_ACTIVE[SPU_VOICES];
unsigned int SOUND_SPU_ADDR = 0x5010;
unsigned int SOUND_DSPUpdate[32];




int SOUND_InitIOP(void)
{
	int i;

	SOUND_MTSafe = -1;
	SOUND_Lock();


	SOUND_MSUpdate[0] = 0;
	SOUND_DSPUpdate[0] = 0;

	SOUND_StreamInit = 0;
	SOUND_IOPThreadPriority = 40;
	SOUND_FastLoad.EEStatus = 0;
	SOUND_FastLoad.IOPStatus = 0;
	SOUND_SetFileIDCounter = 0;
	SOUND_GetInfoCounter = 0;

	SOUND_SPU_ADDR = 0x5010;

	for (i = 0; i < SPU_VOICES; i++)
	{
		SOUND_STREAM_STATUS[i] = 0;
		SOUND_STREAM_ACTIVE[i] = 0;
		SOUND_STREAM_TYPE[i] = 0;
		SOUND_SPUKeyStatus[i] = 0;
		SOUND_VolL[i] = 0;
		SOUND_VolR[i] = 0;
		SOUND_SPU_MasterVol[i] = 0;
		SOUND_SPU2StreamRef[i] = NO_STREAM;
	}
	for (i = 0; i < 4; i++)
	{
		SOUND_MasterVolumeLeft[i] = MASTER_UNITY;
		SOUND_MasterVolumeRight[i] = MASTER_UNITY;
	}

	sceSifInitRpc(0);

	do
	{

		if (sceSifBindRpc(&jgCd, 0x12345, 0) < 0)
		{
			for (;;)
				;
		}


	} while (!jgCd.serve);



	SOUND_Unlock();

	return 0;
}











void SOUND_JP(void) { SOUND_CopyIOPBuffer(); }












static inline int SOUND_FindFreeStream(int start, int end)
{
	int i;
	if (end >= SOUND_LastStream)
		return -1;
	for (i = start; i <= end; i++)
	{
		if (!SOUND_STREAM_STATUS[i] || SOUND_STREAM_STATUS[i] == STREAM_STOPPING)
			return i;
	}
	return -1;
}


static inline int SOUND_FindAnyStream(void)
{
	int i;
	for (i = 0; i < SOUND_LastStream; i++)
	{
		if (!SOUND_STREAM_STATUS[i] || SOUND_STREAM_STATUS[i] == STREAM_STOPPING)
			return i;
	}
	return -1;
}










void SOUND_EndCommand(void)
{
	int i, a;

	if (SOUND_Command == -1)
		return;









	if (IOP_Cnt + SOUND_DataCounter + 3 >= 1024)
	{


		SOUND_GETSTATUS_FLAG = 1;
		a = SOUND_TransFlag[0];
		while (a == 1)
		{
			a = SOUND_TransFlag[0];
		}
		i = SOUND_FlushIOPCommand(0);
		SOUND_GETSTATUS_FLAG = 0;
		if (i == -1)
		{
			SOUND_BufferFull = 1;

			return;
		}
	}




	SOUND_BufferFull = 0;
	senddata[IOP_Cnt + 2] = SOUND_Command;
	senddata[IOP_Cnt + 3] = SOUND_DataCounter;
	i = SOUND_DataCounter;
	for (a = 0; a < i; a++)
	{
		senddata[IOP_Cnt + a + 4] = IOPCommandData[a];
	}


	IOP_Cnt += 2;
	IOP_Cnt += i;
	SOUND_COMMAND_COUNTER++;
	SOUND_DataCounter = 0;
	SOUND_Command = -1;
}







typedef struct SPUDSP_TRANS
{
	int IOPAddress;
	int EEAddress;
	int Counter;
} SPUDSP_TRANS;

unsigned int SOUND_IOPInitialBufferSizes[SPU_VOICES];
unsigned int SOUND_IOPCurrentBufferSizes[SPU_VOICES];
unsigned int SOUND_SPUBufferSizes[SPU_VOICES];
unsigned char SOUND_StreamType[SPU_VOICES];
unsigned char SOUND_CD_ERROR;
int eerror;
unsigned char SOUND_CD_STAT;
unsigned char SOUND_CD_IERROR;
int ierror;
unsigned int SOUND_CD_ERRORCODE;
unsigned int SOUND_MAX_IOP_RAM;
int SOUND_STREAM_CD_ACCESS_CHAN;
int SOUND_STREAM_CD_ACCESS;
int SOUND_CD_STATUS;
unsigned int SOUND_LAST_EE_TRAN_SIZE;
unsigned int SOUND_EE_TRAN_COUNT;
short SOUND_STREAM_SPU_PITCH[SPU_VOICES];
int SOUND_STREAM_TIME[SPU_VOICES];
unsigned short SOUND_STREAM_PRIORITY[SPU_VOICES];
unsigned int SOUND_STREAM_IOP_BUFFER_ADDR[SPU_VOICES];
char SOUND_STREAM_PLAY_HALF[SPU_VOICES];
unsigned int SOUND_STREAM_WADDR[SPU_VOICES];
unsigned short SOUND_STREAM_ENV[SPU_VOICES];
unsigned char SOUND_STREAM_SPU_CHAN[SPU_VOICES];
unsigned int SOUND_STREAM_EE_SIZE[SPU_VOICES];
int SOUND_STREAM_ID[SPU_VOICES];
unsigned int SOUND_STREAM_POFFSET[SPU_VOICES];
int SOUND_STREAM_SPU_ADDR[SPU_VOICES];
int SOUND_Previous;
int SOUND_did;
int test0;
int SOUND_DSP_CHECKCOUNT;
int SOUND_LastCounter = 0x1234;
char SOUND_STREAM_TIMER[SPU_VOICES];
int SOUND_IOP_REQUEST_LOAD = -1;
unsigned char SOUND_SPUAddrSet;
int SOUND_STEREO_READY_FLAG;
unsigned int SOUND_IOP_DATA_ADDRESS;
unsigned int SOUND_IOP_DATA_SIZE;
unsigned int SOUND_IOP_DATA_CHECK;
unsigned int SOUND_IOP_DATA_SEEK[9];
int SOUND_IOP_DATA_ID[9];
unsigned int SOUND_IOP_DATA_PLAYSIZE[9];
unsigned int SOUND_IOP_DATA_LSN[9];
unsigned int SOUND_IOP_DATA_CHAIN_COUNT;
unsigned char SOUND_EEAddrSet;
unsigned int SOUND_IOP_DATA_CHAIN_POS;
unsigned int SOUND_IOP_DATA_REMAIN;
unsigned int SOUND_IOP_DATA_OFFSET;
unsigned int SOUND_EE_ADDR;
unsigned char SOUND_IOPAddrSet;
unsigned int SOUND_IOP_ADDR;
unsigned int SOUND_IOP_LOAD_TYPE;
int SOUND_DTS_STATUS;
unsigned int SOUND_PCM_IOP_ADDR;
unsigned int SOUND_PCM_SIZE;
unsigned int SOUND_PCM_CURRENT_ADDR;
unsigned int SOUND_PCM_STATUS = 2;
unsigned int SOUND_SPU_NAX[SPU_VOICES];
unsigned int SOUND_DEBUG_SCAN[2];
unsigned int SOUND_DSP_IOP_INFO[8];
SPUDSP_TRANS SOUND_DSPData[64];
unsigned int SOUND_DSP_IOP_BUFFER;
int SOUND_DSPCount;
unsigned char SOUND_DSP_STATUS;
unsigned int SOUND_CD_ERRORCOUNT;
unsigned int SOUND_SFXID[SPU_VOICES];

static inline void SOUND_SetEEAddress(unsigned int address)
{
	SOUND_Lock();
	SOUND_EEAddrSet = 1;
	SOUND_EE_ADDR = address;
	SOUND_StartCommand(CMD_SET_EE_ADDRESS);
	SOUND_AddLong(address);
	SOUND_EndCommand();
	SOUND_Unlock();
}

static inline void SOUND_SetSPUAddress(unsigned int address)
{
	SOUND_Lock();
	SOUND_SPUAddrSet = 1;
	SOUND_SPU_ADDR = address;
	SOUND_StartCommand(CMD_SET_SPU_ADDRESS);
	SOUND_AddLong(address);
	SOUND_EndCommand();
	SOUND_Unlock();
}

static inline void SOUND_SetIOPAddress(unsigned int address)
{
	SOUND_Lock();
	SOUND_IOPAddrSet = 1;
	SOUND_IOP_ADDR = address;
	SOUND_StartCommand(CMD_SET_IOP_ADDRESS);
	SOUND_AddLong(address);
	SOUND_EndCommand();
	SOUND_Unlock();
}


int SOUND_PlayStream(int Stream, int StrmChan, int Channel, int VL, int VR, int Spd, int flag, int at, int rl) // NONMATCHING: automatic stream search and master volume inlines differ
{
	int adsr;
	int group;
	int a = 0;

	SOUND_Lock();


	if (StrmChan == 128)
		StrmChan = SOUND_FindAnyStream();
	else if (StrmChan == 129)
	{
		do
		{
			StrmChan = a = SOUND_FindFreeStream(a, SOUND_LastStream - 1);
			if (StrmChan != -1 && SOUND_StreamType[StrmChan] == 1)
				break;
			a++;
		} while (a != SOUND_LastStream);





	}
	else if (StrmChan == 130)
	{
		do
		{
			StrmChan = a = SOUND_FindFreeStream(a, SOUND_LastStream - 1);
			if (StrmChan != -1 && SOUND_StreamType[StrmChan] == 0)
				break;
			a++;
		} while (a != SOUND_LastStream);
	}







	if (StrmChan < 0)
	{


		SOUND_Unlock();
		return -1;
	}

	if (StrmChan >= SOUND_LastStream)
	{



		SOUND_Unlock();
		return -1;
	}

	SOUND_STREAM_STATUS[StrmChan] = 2;
	SOUND_STREAM_PRIORITY[StrmChan] = 0x8080;


	SOUND_STREAM_ACTIVE[StrmChan] = 0;

	group = Channel & 0xffff0000;
	Channel &= 0xffff;

	if (Channel < 0 || Channel > SPU_VOICES - 1)
	{
		SOUND_Unlock();
		return -1;
	}

	if (flag == 1 || flag == 0)
	{


		SOUND_SPUKeyStatus[Channel] = SPU_RESERVED;

		SOUND_SPU_MasterVol[Channel] = group;
		SOUND_ApplyMaster(Channel, VL, VR);
		VL = SOUND_MasterL;
		VR = SOUND_MasterR;

		SOUND_SPU2StreamRef[Channel] = StrmChan;
	}

	adsr = at + (rl << 8);
	Channel += StrmChan << 8;

	if (flag == 126)
		SOUND_STREAM_EE_SIZE[StrmChan] = 0;

	SOUND_StartCommand(CMD_PLAY_STREAM);
	SOUND_AddLong(Stream);
	SOUND_AddData(Channel);
	SOUND_AddData(VL);
	SOUND_AddData(VR);
	SOUND_AddData(Spd);
	SOUND_AddData(flag);
	SOUND_AddData(adsr);
	SOUND_EndCommand();


	SOUND_Unlock();
	return StrmChan;
}






















int SOUND_LoadFile(unsigned int dest, unsigned int stream, int FileID, unsigned int address)
{
	int ret;

	SOUND_Lock();


	if (dest != 126 && dest != 123 && dest != 125 && dest != 127 && dest != 127) // QUIRK: both destination tests repeat 127.
	{






		SOUND_Unlock();
		return -2;
	}


	if (address)
	{
		if (dest == 126)
			SOUND_SetEEAddress(address);
		else if (dest == 127 || dest == 127)
			SOUND_SetSPUAddress(address);
		else if (dest == 125)
			SOUND_SetIOPAddress(address);
	}

	ret = SOUND_PlayStream(FileID, stream, 0, 0, 0, 0, dest, 0, 0);
	SOUND_Unlock();
	return ret;
}







































































































































































































int SOUND_PlaySFXLoop(unsigned int ID, int Chan, int VL, int VR, int Spd, int at, int rl, unsigned int Loop) // NONMATCHING: pitch, loop and envelope arguments get different saved registers
{
	int adsr;
	unsigned int group;

	SOUND_Lock();

	group = Chan & 0xffff0000;
	Chan &= 0xffff;

	if (Chan < 0 || Chan > SPU_VOICES - 1)
	{
		SOUND_Unlock();
		return -1;
	}

	if (Loop > 0xffff)
	{
		SOUND_Unlock();
		return -2;
	}



	SOUND_SPUKeyStatus[Chan] = SPU_RESERVED;


	adsr = at + (rl << 8);

	SOUND_SFXID[Chan] = ID;

	SOUND_SPU_MasterVol[Chan] = group;
	SOUND_ApplyMaster(Chan, VL, VR);

	SOUND_StartCommand(CMD_PLAY_SFX_LOOP);
	SOUND_AddLong(ID);
	SOUND_AddData(Chan);
	SOUND_AddData(SOUND_MasterL);
	SOUND_AddData(SOUND_MasterR);
	SOUND_AddData(Spd);
	SOUND_AddData(adsr);
	SOUND_AddData(Loop);
	SOUND_EndCommand();

	SOUND_Unlock();
	return 0;
}














































int SOUND_SetChannelPitch(int Chan, int Pch)
{
	if (Chan < 0 || Chan > SPU_VOICES - 1)
		return -1;

	SOUND_Lock();

	SOUND_StartCommand(CMD_SET_PITCH);
	SOUND_AddData(Chan);
	SOUND_AddData(Pch);
	SOUND_EndCommand();
	SOUND_Unlock();
	return 0;
}












int SOUND_StopStream(int Chan) // NONMATCHING: compiler folds the stream voice base into the reference store
{
	int stream;

	if (Chan < 0)
		return -1;

	SOUND_Lock();

	if (Chan >= STREAM_VOICE_BASE)
	{

		stream = SOUND_StreamFromChannel(Chan - STREAM_VOICE_BASE);
		if (stream >= 0)
		{
			SOUND_SPU2StreamRef[Chan - STREAM_VOICE_BASE] = NO_STREAM;
			Chan = stream;
			SOUND_STREAM_STATUS[Chan] = STREAM_STOPPING;
		}
		else
		{
			SOUND_Unlock();
			return -1;
		}
	}
	else
	{

		SOUND_STREAM_STATUS[Chan] = STREAM_STOPPING;
	}


	SOUND_StartCommand(CMD_STOP_STREAM);
	SOUND_AddData(Chan);
	SOUND_EndCommand();
	SOUND_Unlock();

	return 0;
}











int SOUND_StopSound(int SPUChannel)
{
	if (SPUChannel < 0 || SPUChannel > SPU_VOICES - 1)
		return -1;

	SOUND_Lock();

	SOUND_StartCommand(CMD_STOP_SOUND);
	SOUND_AddData(SPUChannel);
	SOUND_EndCommand();

	SOUND_Unlock();

	return 0;
}







































































void SOUND_InitSPU(void)
{
	SOUND_Lock();

	SOUND_StartCommand(CMD_INIT_SPU);
	SOUND_EndCommand();

	SOUND_Unlock();
}











void SOUND_InitStreamData(int loadtype, int maxfiles, int maxsfx)
{
	SOUND_Lock();

	SOUND_StartCommand(CMD_INIT_STREAM);
	SOUND_AddData(loadtype);
	SOUND_AddData(maxfiles);
	SOUND_AddData(maxsfx);
	SOUND_AddData(SOUND_IOPThreadPriority);
	SOUND_EndCommand();
	SOUND_StreamInit = 1;

	SOUND_Unlock();
}












































int SOUND_SetMaxStreamLimit(unsigned int limit)
{
	if (limit > SPU_VOICES - 1)
	{


		return -1;
	}

	SOUND_Lock();

	SOUND_LastStream = limit;
	SOUND_StartCommand(CMD_STREAM_LIMIT);
	SOUND_AddData(limit);
	SOUND_EndCommand();

	SOUND_Unlock();

	return 0;
}



































































int SOUND_AllocateStreamBuffer(int strm, unsigned int spuaddr, unsigned int size)
{
	if (strm > SPU_VOICES - 1)




		return -1;


	SOUND_Lock();

	SOUND_IOPInitialBufferSizes[strm] = size;
	SOUND_IOPCurrentBufferSizes[strm] = size;
	SOUND_SPUBufferSizes[strm] = size;

	if (spuaddr == 1)
	{
		spuaddr = 0;
		SOUND_StreamType[strm] = 1;
	}
	else
		SOUND_StreamType[strm] = 0;

	SOUND_StartCommand(CMD_ALLOCATE_STREAM);
	SOUND_AddData(strm);
	SOUND_AddLong(spuaddr);
	SOUND_AddLong(size);
	SOUND_EndCommand();

	SOUND_Unlock();

	return 0;
}











































































int SOUND_ResizeSPUBuffer(int strm, unsigned int size)
{
	unsigned int a;

	if (strm >= SOUND_LastStream)




		return -1;


	if (size < 1024 && size != 0)




		return -2;


	if (!SOUND_IOPInitialBufferSizes[strm])



		return -1;


	a = (size + 63) & ~63;







	if (a > SOUND_IOPCurrentBufferSizes[strm])




		return -1;


	SOUND_Lock();

	SOUND_SPUBufferSizes[strm] = a;

	SOUND_StartCommand(CMD_RESIZE_SPU_BUFFER);
	SOUND_AddData(strm);
	SOUND_AddLong(a);
	SOUND_EndCommand();

	SOUND_Unlock();

	return 0;
}






























void SOUND_CopyIOPBuffer(void) // NONMATCHING: packed key status loop and later fields allocate different registers
{
	int i, j, k, l;
	char spuchan;
	int streams;
	unsigned char streamnum;
	int count;




	SOUND_TransFlag[0] = 0;

	if (SOUND_DSP_CHECKSUM == 2)
	{
		SOUND_DSP_CHECKSUM = 0;
		SOUND_DSP_CHECKCOUNT = 0;
	}

	SOUND_STREAM_CD_ACCESS = 0;

	streams = sbuff2[0] & 0xff;


	SOUND_IOP_COUNTER = sbuff2[streams * 9 + 1];



	if (SOUND_IOP_COUNTER == SOUND_LastCounter)
		return;
	SOUND_LastCounter = SOUND_IOP_COUNTER;

	for (i = 0; i < SPU_VOICES; i++)
	{


		if (SOUND_STREAM_STATUS[i] == 5)
		{
			SOUND_STREAM_TIMER[i]--;
			if (!SOUND_STREAM_TIMER[i])
			{
				SOUND_STREAM_STATUS[i] = 0;
			}
		}
		if (SOUND_STREAM_STATUS[i] == 1)
		{
			SOUND_STREAM_TIMER[i] = 3;
			SOUND_STREAM_STATUS[i] = 0;
		}
		else if (SOUND_STREAM_STATUS[i] == 2)
		{
			SOUND_STREAM_STATUS[i] = 5;
		}
		SOUND_SPU2StreamRef[i] = NO_STREAM;
	}

	count = 0;
	for (i = 0; i < streams; i++)
	{
		j = sbuff2[count + 1];
		streamnum = (j >> 4) & 63;


		if (SOUND_STREAM_STATUS[streamnum] != STREAM_STOPPING)
			SOUND_STREAM_STATUS[streamnum] = 1;
		else
		{

			SOUND_STREAM_STATUS[streamnum] = 4;
		}

		spuchan = (j >> 10) & 63;
		SOUND_STREAM_PLAY_HALF[streamnum] = (j >> 2) & 3;
		if (j & 3)
		{
			SOUND_STREAM_CD_ACCESS = j & 3;
			SOUND_STREAM_CD_ACCESS_CHAN = streamnum;
		}
		SOUND_STREAM_ENV[streamnum] = j >> 16;
		SOUND_STREAM_SPU_ADDR[streamnum] = sbuff2[count + 2] & 0xffffff;
		SOUND_STREAM_ID[streamnum] = sbuff2[count + 3];

		SOUND_STREAM_TYPE[streamnum] = sbuff2[count + 4] & 0x7fffffff;
		SOUND_STREAM_ACTIVE[streamnum] = (sbuff2[count + 4] >> 31) & 1;
		if (!SOUND_STREAM_TYPE[streamnum])
		{

			SOUND_SPU2StreamRef[SOUND_STREAM_SPU_CHAN[streamnum]] = streamnum;
		}
		SOUND_STREAM_SPU_CHAN[streamnum] = spuchan;

		SOUND_STREAM_WADDR[streamnum] = sbuff2[count + 5];





		SOUND_STREAM_POFFSET[streamnum] = sbuff2[count + 6];

		if (SOUND_STREAM_STATUS[streamnum] == 1)
			SOUND_STREAM_EE_SIZE[streamnum] = sbuff2[count + 7];
		else
			SOUND_STREAM_EE_SIZE[streamnum] = 0;


		SOUND_STREAM_SPU_PITCH[streamnum] = sbuff2[count + 8];
		j = sbuff2[count + 8];


		if (!(SOUND_STREAM_PRIORITY[streamnum] & 0x8000))
			SOUND_STREAM_PRIORITY[streamnum] = j >> 16;
		else
			SOUND_STREAM_PRIORITY[streamnum] &= 0x7fff;

		SOUND_STREAM_TIME[streamnum] = sbuff2[count + 9];

		count += 9;
	}

	for (i = 0; i < SPU_VOICES; i++)
	{
		if (SOUND_STREAM_STATUS[i] == 4)
		{

			SOUND_STREAM_STATUS[i] = STREAM_STOPPING;
		}
		else if (SOUND_STREAM_STATUS[i] == STREAM_STOPPING)
		{

			SOUND_STREAM_STATUS[i] = 0;
		}
	}

	SOUND_IOP_REQUEST_LOAD = sbuff2[count + 2];
	SOUND_CD_STATUS = sbuff2[count + 3];

	if (!SOUND_SPUAddrSet)
		SOUND_SPU_ADDR = sbuff2[count + 4];
	else
		SOUND_SPUAddrSet = 0;


	SOUND_STEREO_READY_FLAG = sbuff2[count + 5];

	for (i = 0; i < 3; i++)
	{
		for (j = 0; j < 16; j++)
		{
			k = (int)sbuff2[count + 6 + i] >> (30 - j * 2);
			l = k & 3;

			if (!l && SOUND_SPUKeyStatus[i * 16 + j] == SPU_RESERVED)
			{

				SOUND_SPUKeyStatus[i * 16 + j] = 4;
			}
			else if (!l && SOUND_SPUKeyStatus[i * 16 + j] == 4)
			{
				SOUND_SPUKeyStatus[i * 16 + j] = 0;
			}
			else
				SOUND_SPUKeyStatus[i * 16 + j] = l;
		}
	}


	SOUND_IOP_DATA_ADDRESS = sbuff2[count + 9];
	SOUND_IOP_DATA_SIZE = sbuff2[count + 10];
	SOUND_IOP_DATA_CHECK = sbuff2[count + 11];

	count += 12;
	for (i = 0; i < 9; i++)
	{
		SOUND_IOP_DATA_SEEK[i] = sbuff2[count + i];
		SOUND_IOP_DATA_ID[i] = sbuff2[count + i + 9];
		SOUND_IOP_DATA_PLAYSIZE[i] = sbuff2[count + i + 18];
		SOUND_IOP_DATA_LSN[i] = sbuff2[count + i + 27];
	}
	count += 36;

	SOUND_IOP_DATA_CHAIN_COUNT = sbuff2[count];
	SOUND_IOP_DATA_CHAIN_POS = sbuff2[count + 1];

	SOUND_MAX_IOP_RAM = sbuff2[count + 2];
	j = sbuff2[count + 3];
	SOUND_FILE_COUNTER = j >> 8;
	SOUND_FILE_SOURCE = j & 0xff;
	SOUND_FILE_SIZE = sbuff2[count + 4];
	SOUND_FILE_LSN = sbuff2[count + 5];
	SOUND_IOP_DATA_REMAIN = sbuff2[count + 6];
	SOUND_IOP_DATA_OFFSET = sbuff2[count + 7];

	if (!SOUND_EEAddrSet)
		SOUND_EE_ADDR = sbuff2[count + 8];
	else
		SOUND_EEAddrSet = 0;
	if (!SOUND_IOPAddrSet)
		SOUND_IOP_ADDR = sbuff2[count + 9];
	else
		SOUND_IOPAddrSet = 0;

	SOUND_CD_ERROR = sbuff2[count + 10] & 1;
	SOUND_CD_IERROR = (sbuff2[count + 10] >> 1) & 1;
	SOUND_CD_STAT = (sbuff2[count + 10] >> 2) & 1;

	SOUND_IOP_LOAD_TYPE = sbuff2[count + 11];

	SOUND_DTS_STATUS = sbuff2[count + 12];



	SOUND_LAST_EE_TRAN_SIZE = sbuff2[count + 13];
	SOUND_EE_TRAN_COUNT = sbuff2[count + 14];

	SOUND_PCM_IOP_ADDR = sbuff2[count + 15];
	SOUND_PCM_SIZE = sbuff2[count + 16];
	SOUND_PCM_CURRENT_ADDR = sbuff2[count + 17];
	SOUND_PCM_STATUS = sbuff2[count + 18];

	j = sbuff2[count + 19];
	for (i = 0; i < j; i++)
	{
		SOUND_STREAM_IOP_BUFFER_ADDR[i] = sbuff2[count + 20 + i];
	}
	count += i;
	SOUND_USER_TRANSFER_STATUS = sbuff2[count + 21];

	for (i = 0; i < SPU_VOICES; i++)
	{
		SOUND_SPU_NAX[i] = sbuff2[count + 22 + i];
	}
	count += i;

	SOUND_DEBUG_SCAN[0] = sbuff2[count + 23];
	SOUND_DEBUG_SCAN[1] = sbuff2[count + 24];

	for (i = 0; i < 8; i++)
	{
		SOUND_DSP_IOP_INFO[i] = sbuff2[count + 25 + i];
	}

	SOUND_DSP_IOP_BUFFER = sbuff2[count + 33];

	count += 34;
	j = 0;

	SOUND_DSPCount = sbuff2[count];
	for (i = 0; i < SOUND_DSPCount; i++)
	{


		SOUND_DSPData[j].Counter |= 0x8000; // QUIRK: overwritten by the incoming counter on the next line.
		SOUND_DSPData[j].Counter = sbuff2[count + 1 + i * 3];
		SOUND_DSPData[j].IOPAddress = sbuff2[count + 2 + i * 3];
		SOUND_DSPData[j].EEAddress = sbuff2[count + 3 + i * 3];
		j++;

	}
	count += i * 3 + 1;


	SOUND_DSP_STATUS = sbuff2[count];


	SOUND_CD_ERRORCODE = sbuff2[count + 1];
	SOUND_CD_ERRORCOUNT = count + 1;

	SOUND_FILE_AT_OPEN = sbuff2[count + 2];
	SOUND_FILE_AT_ID = sbuff2[count + 3];
}





































int SOUND_FindFreeSPUChannel(int start, int end)
{
	int i;
	if (start < 0 || start > SPU_VOICES - 1)
		return -2;
	if (end < start || end > SPU_VOICES - 1)
		return -3;

	SOUND_Lock();

	for (i = start; i <= end; i++)
	{
		if (!SOUND_SPUKeyStatus[i] && SOUND_ChannelMask(i))
		{
			SOUND_SPUKeyStatus[i] = SPU_RESERVED;
			SOUND_Unlock();
			return i;
		}
	}

	SOUND_Unlock();

	return -1;
}
















int SOUND_GetKeyStatus(int channel)
{
	if (channel < 0 || channel > SPU_VOICES - 1)
		return -1;


	if (!SOUND_ChannelMask(channel))
		return -1;

	return SOUND_SPUKeyStatus[channel];
}






















































static inline void SOUND_RequestStatus(void)
{
	SOUND_Lock();
	SOUND_StartCommand(CMD_GET_STATUS);
	SOUND_AddData(0xffff);
	SOUND_AddData(0);
	SOUND_EndCommand();
	SOUND_GETSTATUS_FLAG = 1;
	SOUND_Unlock();
}


















int FlushIOPCommand(int type) { int ret = SOUND_FlushIOPCommand(type); return ret; }



int SOUND_FlushIOPCommand(int type) // NONMATCHING: senddata2 and jgCd address loads scheduled differently at sceSifCallRpc
{
	int oldcnt, a;

	SOUND_Lock();







	if (!type)
		while (SOUND_TransFlag[0] == 1);

	else
		if (SOUND_TransFlag[0] == 1)
		{
			SOUND_Unlock();
			return -1;
		}



	a = sceSifCheckStatRpc(&jgCd.rpcd);
	if (a)
	{
		SOUND_Unlock();
		return -1;
	}


	if (!SOUND_GETSTATUS_FLAG)
	{
		SOUND_RequestStatus();
	}
	SOUND_GETSTATUS_FLAG = 0;

	senddata[0] = 72;
	senddata[1] = SOUND_COMMAND_COUNTER;

	for (a = 0; a < IOP_Cnt + 2; a++)
	{
		senddata2[a] = senddata[a];
	}

	SOUND_TransFlag[0] = 1;

	if (SOUND_DSP_CHECKSUM == 1)
		SOUND_DSP_CHECKSUM = 2;

	sceSifCallRpc(&jgCd, 0, type, senddata2, sizeof(senddata2), sbuff2, sizeof(sbuff2), (sceSifEndFunc)SOUND_JP, 0);
	oldcnt = IOP_Cnt;

	SOUND_COMMAND_COUNTER = 0;
	IOP_Cnt = 0;
	SOUND_Unlock();

	return oldcnt;
}








unsigned int SOUND_CurrentReverbAddr[2];
unsigned int ReverbSizes[10] =
{
	0x80, 0x26c0, 0x1f40, 0x4840, 0x6fe0, 0xade0, 0xf6c0, 0x18040, 0x18040, 0x3c00
};















int SOUND_EnableEffects(int core, int type, int depl, int depr, int delay, int feedback)
{

	if (core > 1 || core < 0)
	{


		return -1;
	}
	if (type > 9)
	{


		return -1;
	}

	SOUND_Lock();



	if (!SOUND_CurrentReverb[1 - core])
		SOUND_CurrentReverbAddr[core] = SOUND_EffectBuffer[0];
	else
	{
		if (SOUND_CurrentReverbAddr[1 - core] == SOUND_EffectBuffer[0])
			SOUND_CurrentReverbAddr[core] = SOUND_EffectBuffer[1];
		else
			SOUND_CurrentReverbAddr[core] = SOUND_EffectBuffer[0];
	}
	SOUND_CurrentReverb[core] = type;
	SOUND_CurrentReverbSize[core] = ReverbSizes[type];

	SOUND_StartCommand(CMD_ENABLE_EFFECTS);
	SOUND_AddData(core);
	SOUND_AddData(type);
	SOUND_AddData(depl);
	SOUND_AddData(depr);
	SOUND_AddData(delay);
	SOUND_AddData(feedback);
	SOUND_EndCommand();

	SOUND_Unlock();

	return 0;
}








void SOUND_DisableEffects(int core)
{
	SOUND_Lock();

	SOUND_CurrentReverb[core] = 0;
	SOUND_CurrentReverbSize[core] = 0;
	SOUND_StartCommand(CMD_DISABLE_EFFECTS);
	SOUND_AddData(core);
	SOUND_EndCommand();

	SOUND_Unlock();

}










void SOUND_SetEffectMasterVolume(int core, int voll, int volr)
{
	SOUND_Lock();

	SOUND_StartCommand(CMD_EFFECT_VOLUME);
	SOUND_AddData(core);
	SOUND_AddData(voll);
	SOUND_AddData(volr);
	SOUND_EndCommand();

	SOUND_Unlock();

}











void SOUND_SetChannelEffectOn(int channel)
{
	SOUND_Lock();

	SOUND_StartCommand(CMD_CHANNEL_EFFECT_ON);
	SOUND_AddData(channel);
	SOUND_EndCommand();

	SOUND_Unlock();
}











void SOUND_SetChannelEffectOff(int channel)
{
	SOUND_Lock();

	SOUND_StartCommand(CMD_CHANNEL_EFFECT_OFF);
	SOUND_AddData(channel);
	SOUND_EndCommand();

	SOUND_Unlock();
}












void SOUND_AllChannelEffectsOn(int core)
{
	SOUND_Lock();

	SOUND_StartCommand(CMD_ALL_EFFECTS_ON);
	SOUND_AddData(core);
	SOUND_EndCommand();

	SOUND_Unlock();
}












void SOUND_AllChannelEffectsOff(int core)
{
	SOUND_Lock();

	SOUND_StartCommand(CMD_ALL_EFFECTS_OFF);
	SOUND_AddData(core);
	SOUND_EndCommand();

	SOUND_Unlock();
}


























































































void SOUND_PatchSFX(unsigned int ID, unsigned int SPUAddr)
{
	SOUND_Lock();

	SOUND_StartCommand(CMD_PATCH_SFX);
	SOUND_AddLong(ID);
	SOUND_AddLong(SPUAddr);
	SOUND_EndCommand();

	SOUND_Unlock();

	SOUND_RecordSFX(ID, SPUAddr);
}














unsigned int SOUND_HzToSPU(int hz)
{
	return (hz << 12) / (unsigned int)SPU_SAMPLE_RATE;
}


























unsigned char SOUND_GetFileInfo(const char* filename)
{
	unsigned char counter;

	SOUND_Lock();

	counter = SOUND_GetInfoCounter++;

	SOUND_StartCommand(CMD_GET_FILE);
	SOUND_AddData(counter);
	SOUND_AddString(filename);
	SOUND_EndCommand();

	SOUND_Unlock();
	return counter;
}





























unsigned int SOUND_SetFileInfo(int ID, unsigned int LSN, unsigned int size, int source, unsigned int offset)
{
	SOUND_Lock();

	if (ID == -1)
		ID = SOUND_NextFileID();

	SOUND_StartCommand(CMD_SET_FILE);
	SOUND_AddLong(ID);
	SOUND_AddLong(LSN);
	SOUND_AddLong(size);
	SOUND_AddData(source);
	SOUND_AddLong(offset);
	SOUND_EndCommand();

	SOUND_Unlock();
	return ID;
}





















unsigned int SOUND_CreateFileInfo(int ID, const char* filename, unsigned int offset)
{
	SOUND_Lock();

	if (ID == -1)
		ID = SOUND_NextFileID();
	SOUND_StartCommand(CMD_CREATE_FILE);
	SOUND_AddLong(ID);
	SOUND_AddLong(offset);

	SOUND_AddString(filename);
	SOUND_EndCommand();

	SOUND_Unlock();
	return ID;
}











void SOUND_StoreHOST0FileName(int id, const char* filename)
{
	SOUND_Lock();

	SOUND_StartCommand(CMD_HOST_NAME);
	SOUND_AddLong(id);
	SOUND_AddString(filename);
	SOUND_EndCommand();

	SOUND_Unlock();
}









void SOUND_FreeFileID(int id)
{
	SOUND_Lock();

	SOUND_StartCommand(CMD_FREE_FILE);
	SOUND_AddLong(id);
	SOUND_EndCommand();

	SOUND_Unlock();
}

























































































































































void SOUND_SetFileOffsetAndPlaySize(int ID, unsigned int offset, unsigned int size)
{
	SOUND_Lock();

	SOUND_StartCommand(CMD_FILE_RANGE);
	SOUND_AddLong(ID);
	SOUND_AddLong(offset);
	SOUND_AddLong(size);
	SOUND_EndCommand();

	SOUND_Unlock();
}































void SOUND_InitCD(unsigned int type)
{
	SOUND_Lock();

	SOUND_StartCommand(CMD_INIT_CD);
	SOUND_AddData(type);
	SOUND_EndCommand();

	SOUND_Unlock();
}


































































































































































































































void SOUND_SetStreamParent_Int(int StrmChan, int Track, unsigned int TrackSize)
{
	if (StrmChan >= SOUND_LastStream)
		return;






	SOUND_Lock();

	SOUND_StartCommand(CMD_STREAM_PARENT);
	SOUND_AddData(StrmChan);
	SOUND_AddData(Track);
	SOUND_AddLong(TrackSize);
	SOUND_EndCommand();

	SOUND_Unlock();
}
























void SOUND_SetStreamChild_Int(unsigned int StrmChan, unsigned int Parent, unsigned int SPUChan, unsigned int Track, int VolL, int VolR, unsigned int SPUAddr) // NONMATCHING: masked channel and master volume conversions differ
{
	unsigned int group;

	group = SPUChan & 0xffff0000;
	SPUChan &= 0xffff;

	if ((int)StrmChan >= SOUND_LastStream)
		return;





	if (Parent > SPU_VOICES - 1)
		return;




	if (SPUChan > SPU_VOICES - 1)
		return;





	SOUND_Lock();

	SOUND_STREAM_STATUS[StrmChan] = 2;

	SOUND_SPUKeyStatus[SPUChan] = SPU_RESERVED;

	SOUND_SPU_MasterVol[SPUChan] = group;
	SOUND_ApplyMaster(SPUChan, VolL, VolR);

	SOUND_StartCommand(CMD_STREAM_CHILD);
	SOUND_AddData((StrmChan << 8) | Parent);
	SOUND_AddData(SPUChan);
	SOUND_AddData(Track);
	SOUND_AddData(SOUND_MasterL);
	SOUND_AddData(SOUND_MasterR);
	SOUND_AddLong(SPUAddr);
	SOUND_EndCommand();

	SOUND_Unlock();
}






































int SOUND_GetMIHInfo(unsigned int HeaderInfo, SOUND_MIH_INFO* buffer, unsigned int offset)
{
	unsigned int* HeaderPtr = (unsigned int*)HeaderInfo;
	buffer->MIHSize = *HeaderPtr++;
	buffer->MIHPad = *HeaderPtr;
	buffer->MIHPad &= 0xff;
	buffer->EndOffset = *HeaderPtr++;
	buffer->EndOffset >>= 8;
	buffer->EndOffset &= 0xffffff;
	buffer->NumberOfFiles = *HeaderPtr++;
	buffer->Pitch = *HeaderPtr++;
	buffer->TrackSize = *HeaderPtr++;
	buffer->Tracks = *HeaderPtr++;

	if (offset >= buffer->NumberOfFiles)




		return -1;


	if (buffer->EndOffset < buffer->TrackSize / 2)








		buffer->EndOffset = buffer->TrackSize / 2;


	HeaderPtr += offset;


	buffer->ID = *HeaderPtr;
	return 0;
}







































































































sceSifCmdHdr sch;

void test_f0(void* p, void* q)
{
	*(unsigned int*)q = ((sceSifCmdHdr*)p)->opt;


}

int SOUND_TransferDataToIOP(unsigned int source, unsigned int dest, unsigned int size, int wait)
{


	if (wait != 1 && wait != 0)




		return -1;


	if (size >= 1024 * 1024)



		return -1;


	SOUND_Lock();

	FlushCache(0);
	if (SOUND_Previous)
		while (sceSifDmaStat(SOUND_did) >= 0) ;

	SOUND_Previous = 1;
	FlushCache(0);








	sceSifAddCmdHandler(0, test_f0, &test0);
	test0 = 0;
	sch.opt = 0;
	if (!(SOUND_did = sceSifSendCmd(0, &sch, sizeof(sch), (void*)source, (void*)dest, size)))
	{


		*(int*)0 = 1; // BUG: failed SIF command writes 1 to address zero
		SOUND_Previous = 0;


		SOUND_Unlock();
		return -1;
	}

	if (wait == 1)
		while (sceSifDmaStat(SOUND_did) >= 0) ;

	SOUND_Unlock();
	return 0;
}































































































































































































int SOUND_GetStreamInfo(unsigned int stream, SOUND_STREAM_INFO* buffer)
{
	unsigned int m;
	buffer->MaxIOPRAM = SOUND_MAX_IOP_RAM;
	buffer->CDChannel = SOUND_STREAM_CD_ACCESS_CHAN;
	buffer->CDAccess = SOUND_STREAM_CD_ACCESS;
	buffer->CDStatus = SOUND_CD_STATUS;
	buffer->CDError = SOUND_CD_ERROR;
	buffer->CDReady = SOUND_CD_STAT;
	buffer->CDInternalError = SOUND_CD_IERROR;
	buffer->EETranSize = SOUND_LAST_EE_TRAN_SIZE;
	buffer->EETranCount = SOUND_EE_TRAN_COUNT;
	buffer->UserTransferStatus = SOUND_USER_TRANSFER_STATUS;

	if ((int)stream >= SOUND_LastStream)






		return -1;



	if (SOUND_STREAM_STATUS[stream] == 0 || SOUND_STREAM_STATUS[stream] == STREAM_STOPPING)
	{

		buffer->Status = 0;
		buffer->SPUPitch = 0;
		buffer->Time_Frames = 0;
		buffer->Time_Seconds = 0;
		buffer->Time_Minutes = 0;
		buffer->Time_Hours = 0;
	}
	else if (SOUND_STREAM_STATUS[stream] == 2 || SOUND_STREAM_STATUS[stream] == 5)
	{

		buffer->Status = 6;
		buffer->SPUPitch = 0;
		buffer->Time_Frames = 0;
		buffer->Time_Seconds = 0;
		buffer->Time_Minutes = 0;
		buffer->Time_Hours = 0;
	}
	else
	{
		buffer->Status = 1;
		buffer->SPUPitch = SOUND_STREAM_SPU_PITCH[stream];
		m = SOUND_STREAM_TIME[stream];

		buffer->Time_Frames = m % 60;
		buffer->Time_Seconds = (m / 60) % 60;
		buffer->Time_Minutes = (m / 3600) % 60;
		buffer->Time_Hours = (unsigned char)(m / 216000);
	}

	buffer->Priority = SOUND_STREAM_PRIORITY[stream] & 0x7fff;

	buffer->IOPAddress = SOUND_STREAM_IOP_BUFFER_ADDR[stream];
	buffer->WriteAddress = SOUND_STREAM_WADDR[stream];
	buffer->Type = SOUND_STREAM_TYPE[stream];
	buffer->Active = SOUND_STREAM_ACTIVE[stream];
	buffer->SPUChannel = SOUND_STREAM_SPU_CHAN[stream];
	buffer->FileID = SOUND_STREAM_ID[stream];

	buffer->SPUAddress = SOUND_STREAM_SPU_ADDR[stream];
	buffer->DestinationAddress = SOUND_STREAM_SPU_ADDR[stream];
	buffer->PlayHalf = SOUND_STREAM_PLAY_HALF[stream];
	buffer->Envelope = SOUND_STREAM_ENV[stream];
	buffer->PlayOffset = SOUND_STREAM_POFFSET[stream];
	buffer->EEDataSize = SOUND_STREAM_EE_SIZE[stream];
	return 0;
}













































































unsigned char SOUND_ReturnFileInfo(SOUND_FILE_INFO* FileInfo)
{
	FileInfo->LSN = SOUND_FILE_LSN;
	FileInfo->Size = SOUND_FILE_SIZE;
	FileInfo->Source = SOUND_FILE_SOURCE;
	FileInfo->ATOpenFlag = SOUND_FILE_AT_OPEN;
	FileInfo->ATOpenID = SOUND_FILE_AT_ID;
	FileInfo->Counter = SOUND_FILE_COUNTER;
	return SOUND_FILE_COUNTER;
}

















































































void SOUND_TransIOPToSPU(unsigned int IOPAddress, unsigned int SPUAddress, unsigned int Size)
{
	SOUND_Lock();

	SOUND_USER_TRANSFER_STATUS = 2;
	SOUND_StartCommand(CMD_IOP_TO_SPU);
	SOUND_AddLong(IOPAddress);
	SOUND_AddLong(SPUAddress);
	SOUND_AddLong(Size);
	SOUND_EndCommand();
	SOUND_Unlock();
}































































static inline void SOUND_SendCommand(int command)
{
	SOUND_Lock();
	SOUND_StartCommand(command);
	SOUND_EndCommand();
	SOUND_Unlock();
}




















































int SOUND_HandleCDErrors(void)
{
	int a = -1;












	if (SOUND_CD_ERROR == 1)
	{
		SOUND_Lock();



		eerror = SOUND_CD_ERROR;

		SOUND_SendCommand(55);





		while (a < 0)
		{
			a = SOUND_FlushIOPCommand(0);
		}
		if (SOUND_CD_STAT == 0)
		{



			SOUND_SendCommand(53);
			SOUND_FlushIOPCommand(0);
		}
		SOUND_Unlock();
	}
	else
	{
		eerror = 0;
	}

	ierror = SOUND_CD_IERROR;








	if (SOUND_CD_ERROR == 1)
		return -1;

	if (SOUND_CD_IERROR == 1) return -2;

	return SOUND_CD_ERRORCODE;
}































































































































































































































































































































































































































































































































































































































































































































































void SOUND_SetWaitUpdate(void)
{
	SOUND_CurrentMSUpdate = *(int*)((unsigned int)SOUND_MSUpdate | UNCACHED_SEGMENT);
}












int SOUND_CheckForUpdate(void) // MATCH-PENDING: R17, uncached IOP counter is read twice
{
	volatile int* ssp = (int*)((unsigned int)SOUND_MSUpdate | UNCACHED_SEGMENT); // volatile: IOP writes this counter asynchronously

	if (*ssp != SOUND_CurrentMSUpdate)
	{
		SOUND_CurrentMSUpdate = *ssp;
		return 1;
	}
	return 0;
}














void SOUND_InitWaitUpdate(void)
{
	SOUND_Lock();

	SOUND_StartCommand(CMD_WAIT_UPDATE);
	SOUND_AddLong((unsigned int)SOUND_MSUpdate);
	SOUND_EndCommand();
	SOUND_Unlock();
}













































































































































































void SOUND_CloseWaitUpdate(void)
{
	SOUND_Lock();

	SOUND_StartCommand(CMD_WAIT_UPDATE);
	SOUND_AddLong(0);
	SOUND_EndCommand();
	SOUND_Unlock();
}













































































































































































































































































































































































































































































void SOUND_InitFastLoad_RPC(void)
{
	int threadid;

	threadid = GetThreadId();
	sceSifSetRpcQueue(&SOUND_rpcqd, threadid);
	sceSifRegisterRpc(&SOUND_rpcsd, FAST_LOAD_RPC_ID, SOUND_FASTLOAD_RPC, SOUND_rpcarg, 0, 0, &SOUND_rpcqd);

	sceSifRpcLoop(&SOUND_rpcqd);
}





















int SOUND_InitFastLoad(int ThreadPriority, int addr, int size)
{
	ThreadParam param;


	SOUND_INTERNALStack = (char*)addr;

	param.entry = (void (*)(void*))SOUND_InitFastLoad_RPC;
	param.initPriority = ThreadPriority;
	param.stack = SOUND_INTERNALStack;
	param.stackSize = size;
	param.gpReg = &_gp;

	SOUND_FastLoad.EEStatus = 0;
	SOUND_RPC_th = CreateThread(&param);

	if (SOUND_RPC_th > 0)
	{
		SOUND_FastLoad.EEStatus = 1;
		StartThread(SOUND_RPC_th, 0);
		SOUND_FastLoad.IOPStatus = 0;

	SOUND_StartCommand(CMD_FAST_LOAD);
		SOUND_AddData(0);
		SOUND_AddData(0);
		SOUND_EndCommand();
		return 0;
	}


	return -1;
}


























void SOUND_SetFastLoadCallback(int (*callback)(void)) { SOUND_UserRPC_Callback = callback; }






void* SOUND_FASTLOAD_RPC(unsigned int, void* pdata, int)
{
	unsigned int* ptr = pdata;
	int ret;





	SOUND_FLoad = 1;



	SOUND_FastLoad.StreamChannel = *ptr++;
	SOUND_FastLoad.TotalSize = *ptr++;
	SOUND_FastLoad.LoadSize = *ptr++;
	SOUND_FastLoad.Status = *ptr++;
	SOUND_FastLoad.EEAddress = *ptr++;
	SOUND_FastLoad.Counter = *ptr++;
	SOUND_FastLoad.FileID = *ptr++;

	if (SOUND_FastLoad.StreamChannel == FAST_LOAD_INVALIDATE)
	{
		InvalidDCache((void*)SOUND_FastLoad.EEAddress, (void*)(SOUND_FastLoad.EEAddress + SOUND_FastLoad.LoadSize - 1));
		return SOUND_packet;
	}

	if (SOUND_UserRPC_Callback)
	{
		SOUND_FastLoadInCallback = 1;
		SOUND_packet[2] = 0;
		SOUND_packet[6] = 0;
		ret = SOUND_UserRPC_Callback();


		SOUND_packet[1] = ret & ~0xf;
		SOUND_FastLoadInCallback = 0;
		ret &= 0xf;
		if (ret == 2 || ret == 4)
		{
			SOUND_FastLoad.AllowLoad = ret;
		}
	}
	else
		SOUND_packet[1] = 0;


	if (SOUND_FastLoad.AllowLoad == 3)
		SOUND_FastLoad.AllowLoad = 2;

	if (SOUND_FastLoad.AllowLoad != 2)
	{
		SOUND_packet[0] = 1;
	}
	else
	{
		SOUND_packet[0] = 0;
	}

	return SOUND_packet;
}



























































































int SOUND_SetFastLoadMode(int type)
{
	if (type == 0 || type == 1 || type == 7 || type == 6)
	{

		if (SOUND_FastLoad.EEStatus == 1)
		{
			SOUND_FastLoad.IOPStatus = type;
			SOUND_StartCommand(CMD_FAST_LOAD);
			SOUND_AddData(1);
			SOUND_AddData(type);
			SOUND_EndCommand();
			if (type != 7 && type != 6)
				SOUND_FastLoad.AllowLoad = 4;
			return 0;
		}




		return -1;
	}


	if (type != 2 && type != 3 && type != 4)
	{



		return -1;
	}
	SOUND_FastLoad.AllowLoad = type;
	return 0;
}








int SOUND_CloseFastLoad(void)
{
	int ret;
	sceSifServeData* sifret;

	if (SOUND_FastLoad.EEStatus == 1)
	{
		SOUND_Lock();

		SOUND_SetFastLoadMode(0);
		SOUND_FlushIOPCommand(0);
		sifret = sceSifRemoveRpc(&SOUND_rpcsd, &SOUND_rpcqd);

		if (!sifret)
		{


			SOUND_Unlock();
			return -1;
		}

		ret = TerminateThread(SOUND_RPC_th);
		if (ret == -1)
		{


			SOUND_Unlock();
			return -1;
		}
		ret = DeleteThread(SOUND_RPC_th);
		if (ret == -1)
		{


			SOUND_Unlock();
			return -1;
		}
		SOUND_FastLoad.EEStatus = 0;
		SOUND_Unlock();
		return 0;
	}

	return -1;




}

static inline void SOUND_CopyFastLoadInfo(SOUND_FASTLOAD_INFO* info)
{
	info->EEStatus = SOUND_FastLoad.EEStatus;
	info->IOPStatus = SOUND_FastLoad.IOPStatus;
	info->StreamChannel = SOUND_FastLoad.StreamChannel;
	info->TotalSize = SOUND_FastLoad.TotalSize;
	info->LoadSize = SOUND_FastLoad.LoadSize;
	info->Status = SOUND_FastLoad.Status;
	info->LoadStatus = SOUND_FastLoad.AllowLoad; // QUIRK: both RPC paths copy AllowLoad into LoadStatus
	info->EEAddress = SOUND_FastLoad.EEAddress;
	info->Counter = SOUND_FastLoad.Counter;
	info->FileID = SOUND_FastLoad.FileID;
}










int SOUND_GetFastLoadInfo(SOUND_FASTLOAD_INFO* info)
{
	int ret = SOUND_FLoad;
	if (!SOUND_FastLoadInCallback)
	{
		do
		{
			SOUND_FLoad = 0;
			SOUND_CopyFastLoadInfo(info);
		} while (SOUND_FLoad == 1);
	}
	else
		SOUND_CopyFastLoadInfo(info);
	return ret;
}




































































































































































































































int SOUND_SetChannelVolumeSmooth(short i, short voll, short volr) // NONMATCHING: master volume helper emits an extra short conversion
{
	if (i < 0 || i > SPU_VOICES - 1)
	{


		return -1;
	}

	SOUND_Lock();


	SOUND_ApplyMaster(i, voll, volr);
	SOUND_StartCommand(CMD_VOLUME_SMOOTH);
	SOUND_AddData(i);
	SOUND_AddData(SOUND_MasterL);
	SOUND_AddData(SOUND_MasterR);
	SOUND_EndCommand();

	SOUND_Unlock();
	return 0;
}












































































































































































unsigned int SOUND_GetIOPCounter(void) { return SOUND_IOP_COUNTER; }



























































































































































































































































































































































int SOUND_PauseSPUChannels(unsigned int First, unsigned int Last)
{
	if (First > SPU_VOICES - 1)
		return -1;
	if (Last > SPU_VOICES - 1)
		return -2;
	if (First > Last)
		return -3;

	SOUND_Lock();

	SOUND_StartCommand(CMD_PAUSE);
	SOUND_AddData(First);
	SOUND_AddData(Last);
	SOUND_EndCommand();

	SOUND_Unlock();
	return 0;
}



















int SOUND_ResumeSPUChannels(unsigned int First, unsigned int Last)
{
	if (First > SPU_VOICES - 1)
		return -1;
	if (Last > SPU_VOICES - 1)
		return -2;
	if (First > Last)
		return -3;

	SOUND_Lock();

	SOUND_StartCommand(CMD_RESUME);
	SOUND_AddData(First);
	SOUND_AddData(Last);
	SOUND_EndCommand();

	SOUND_Unlock();
	return 0;
}



























































int SOUND_SetEffectBufferAddress(unsigned int address1, unsigned int address2)
{


	if (!address1)
	{
		address1 = 0x1fffff;
		address2 = 0x1dffff;
	}



	if ((address1 & EFFECT_END_MASK) != EFFECT_END_MASK)




		return -1;


	if ((address2 & EFFECT_END_MASK) != EFFECT_END_MASK)




		return -2;

	if (address1 == address2)




		return -3;


	SOUND_Lock();

	SOUND_EffectBuffer[0] = address1;
	SOUND_EffectBuffer[1] = address2;

	SOUND_StartCommand(CMD_EFFECT_BUFFER);
	SOUND_AddLong(address1);
	SOUND_AddLong(address2);
	SOUND_EndCommand();

	SOUND_Unlock();
	return 0;
}
















































































































































































































































































































































































































































int SOUND_MemAllocClose(void)
{
	SOUND_Lock();

	if (SOUND_MemAllocBuffer)
	{
		SOUND_Free((void*)SOUND_MemAllocBuffer);
		SOUND_MemAllocBuffer = 0;
		SOUND_Unlock();
		return 0;
	}
	SOUND_Unlock();
	return -1;
}


































































































































































































































































































































static inline void SOUND_FreeStreamBuffer(int strm)
{
	if (strm < 0 || strm >= SPU_VOICES)
		return;
	SOUND_Lock();
	SOUND_IOPInitialBufferSizes[strm] = 0;
	SOUND_IOPCurrentBufferSizes[strm] = 0;
	SOUND_SPUBufferSizes[strm] = 0;
	SOUND_StreamType[strm] = 0;
	SOUND_StartCommand(CMD_FREE_STREAM);
	SOUND_AddData(strm);
	SOUND_EndCommand();
	SOUND_Unlock();
}

static inline void SOUND_FreeAllFileIDs(void)
{
	SOUND_Lock();
	SOUND_SetFileIDCounter = 0;
	SOUND_StartCommand(CMD_FREE_ALL_FILES);
	SOUND_EndCommand();
	SOUND_Unlock();
}

static inline void SOUND_SetRelease(unsigned int channel, short value)
{
	unsigned short reg;
	if (channel >= SPU_VOICES)
		return;
	reg = 0x400 | channel / SPU_VOICES_PER_CORE | ((channel % SPU_VOICES_PER_CORE) << 1);
	SOUND_Lock();
	SOUND_StartCommand(CMD_SET_SPU_REGISTER);
	SOUND_AddData(reg);
	SOUND_AddData(value);
	SOUND_EndCommand();
	SOUND_Unlock();
}










































void SOUND_CloseEverything(void) // NONMATCHING: SPU register calculation and voice loop scheduling differ
{
	int i;

	SOUND_Lock();

	for (i = 0; i < SOUND_LastStream; i++)
	{
		SOUND_FreeStreamBuffer(i);
	}
	SOUND_FreeAllFileIDs();
	SOUND_SendCommand(38);
	SOUND_SendCommand(79);

	for (i = 0; i < SPU_VOICES; i++)
	{
		SOUND_SetRelease(i, 0x1fc0);
		SOUND_StopSound(i);
	}
	SOUND_SetMaxStreamLimit(0);
	SOUND_MemAllocClose();

	SOUND_Unlock();

}
