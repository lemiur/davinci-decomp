#ifndef PS2_SIFRPC_H
#define PS2_SIFRPC_H

extern "C"
{
	void sceSifInitRpc(unsigned int mode);
	unsigned int sceSifGetSreg(int reg);
	int sceSifRebootIop(const char* img);
	int sceSifSyncIop();
	int sceSifInitIopHeap();
	void* sceSifAllocIopHeap(unsigned int size);
	int sceSifFreeIopHeap(void* pointer);
	int sceSifLoadModule(const char* path, int arg_len, const char* args);
	void sceSifLoadFileReset();
}

#endif
