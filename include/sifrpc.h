#ifndef PS2_SIFRPC_H
#define PS2_SIFRPC_H

typedef struct _sif_queue_data sceSifQueueData;
typedef struct _sif_serve_data sceSifServeData;
typedef struct _sif_client_data sceSifClientData;
typedef void* (*sceSifRpcFunc)(unsigned int, void*, int);
typedef void (*sceSifEndFunc)(void*);

struct _sif_queue_data
{
	int key;
	int active;
	sceSifServeData* link;
	sceSifServeData* start;
	sceSifServeData* end;
	sceSifQueueData* next;
};

struct _sif_serve_data
{
	unsigned int command;
	sceSifRpcFunc func;
	void* buff;
	int size;
	sceSifRpcFunc cfunc;
	void* cbuff;
	int csize;
	sceSifClientData* client;
	void* paddr;
	unsigned int fno;
	void* receive;
	int rsize;
	int rmode;
	unsigned int rid;
	sceSifServeData* link;
	sceSifServeData* next;
	sceSifQueueData* base;
};

typedef struct _sif_rpc_data
{
	void* paddr;
	unsigned int pid;
	int tid;
	unsigned int mode;
} sceSifRpcData;

struct _sif_client_data
{
	sceSifRpcData rpcd;
	unsigned int command;
	void* buff;
	void* gp;
	sceSifEndFunc func;
	void* para;
	sceSifServeData* serve;
};

typedef struct
{
	unsigned int psize : 8;
	unsigned int dsize : 24;
	unsigned int daddr;
	unsigned int fcode;
	unsigned int opt;
} sceSifCmdHdr;

#ifdef __cplusplus
extern "C"
{
#endif
	int sceSifDmaStat(unsigned int);
	void sceSifAddCmdHandler(int, void (*)(void*, void*), void*);
	unsigned int sceSifSendCmd(int, void*, int, void*, void*, int);
	void sceSifSetRpcQueue(sceSifQueueData*, int);
	void sceSifRegisterRpc(sceSifServeData*, unsigned int, sceSifRpcFunc, void*, sceSifRpcFunc, void*, sceSifQueueData*);
	void sceSifRpcLoop(sceSifQueueData*);
	sceSifServeData* sceSifRemoveRpc(sceSifServeData*, sceSifQueueData*);
	int sceSifBindRpc(sceSifClientData*, unsigned int, unsigned int);
	int sceSifCheckStatRpc(sceSifRpcData*);
	int sceSifCallRpc(sceSifClientData*, unsigned int, unsigned int, void*, int, void*, int, sceSifEndFunc, void*);
	void sceSifInitRpc(unsigned int mode);
	unsigned int sceSifGetSreg(int reg);
	int sceSifRebootIop(const char* img);
	int sceSifSyncIop();
	int sceSifInitIopHeap();
	void* sceSifAllocIopHeap(unsigned int size);
	int sceSifFreeIopHeap(void* pointer);
	int sceSifLoadModule(const char* path, int arg_len, const char* args);
	void sceSifLoadFileReset();
#ifdef __cplusplus
}
#endif

#endif
