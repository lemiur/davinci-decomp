// PS2 runtime startup and overlay loading.
#include "runtime.h"
#include <string.h>
typedef struct sce_stat sce_stat;
#include <sifdev.h>

void FlushCache(int operation);
enum { INVALIDATE_INSTRUCTIONS = 2 };

// MWo3 file header. Field names inferred from the overlay and loader.
typedef struct
{
	char magic[4];
	unsigned int version;
	void* address;
	unsigned int imageSize;
	unsigned int alignment;
	unsigned int bssSize;
	Initializer* first;
	Initializer* end;
	char name[32];
} OverlayHeader;































































































































void mwInit(void)
{
	__initialize_cpp_rts(__static_init, __static_init_end, __exception_table_start__, __exception_table_end__);
}






void mwExit(void)
{
	__destroy_global_chain();
}
















static inline int ReadOverlay(char* path, void* address)
{
	int size = 0;
	int fd = sceOpen(path, SCE_RDONLY);
	if (fd >= 0)
	{
		size = sceLseek(fd, 0, SCE_SEEK_END);
		sceLseek(fd, 0, SCE_SEEK_SET);
	}
	if (size > 0)
		size = sceRead(fd, address, size);
	if (fd >= 0)
		sceClose(fd);
	return size;
}

static inline void InitOverlay(char* address, int size)
{
	OverlayHeader* header = (OverlayHeader*)address;
	unsigned int bssSize = header->bssSize;
	FlushCache(INVALIDATE_INSTRUCTIONS);
	if (bssSize)
	{
		address += size;
		memset(address, 0, bssSize);
	}
	__initialize_cpp_rts(header->first, header->end, 0, 0);
}












































int mwLoadOverlay(char* pFilePath, void* pAddress)
{
	int size;
	int result = 0;


	size = ReadOverlay(pFilePath, pAddress);
	if (size > 0)
	{



		InitOverlay(pAddress, size);
		result = 1;
	}

	return result;
}
