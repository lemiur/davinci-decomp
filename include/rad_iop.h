#ifndef RAD_IOP_H
#define RAD_IOP_H

typedef struct RAD_IOP_ASYNC_OPEN_DATA RAD_IOP_ASYNC_OPEN_DATA;
struct RAD_IOP_ASYNC_OPEN_DATA
{
	volatile int status; // volatile: the IOP completion handler updates this during polling.
	int file_handle;
	unsigned int size;
	char* name;
	unsigned int group;
	void (*callback)(RAD_IOP_ASYNC_OPEN_DATA*);
	RAD_IOP_ASYNC_OPEN_DATA* prev;
	RAD_IOP_ASYNC_OPEN_DATA* next;
};

typedef struct RAD_IOP_ASYNC_READ_DATA RAD_IOP_ASYNC_READ_DATA;
struct RAD_IOP_ASYNC_READ_DATA
{
	volatile int status; // volatile: the IOP completion handler updates this during polling.
	unsigned int bytes_read;
	unsigned int offset;
	unsigned int bytes_to_read;
	void* dest;
	unsigned int group;
	int file_handle;
	void (*callback)(RAD_IOP_ASYNC_READ_DATA*);
	RAD_IOP_ASYNC_READ_DATA* prev;
	RAD_IOP_ASYNC_READ_DATA* next;
};

#ifdef __cplusplus
extern "C" {
#endif

unsigned int RAD_IOPMemoryAmount(unsigned int flags);
int RAD_IOPQueueAsyncOpenFile(RAD_IOP_ASYNC_OPEN_DATA* data);
void RAD_IOPCloseFile(int file_handle);
int RAD_IOPQueueAsyncReadAtTop(RAD_IOP_ASYNC_READ_DATA* data);

#ifdef __cplusplus
}
#endif

#endif
