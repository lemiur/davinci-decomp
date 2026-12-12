#ifndef PS2REINIT_H
#define PS2REINIT_H

#include <string.h>
#include <stdlib.h>

// Resident executable imports and linker symbols.
extern "C"
{
	int mwLoadOverlay(char* pFilePath, void* pAddress);
	extern void* _overlay_group_addresses[];
	void _mainapplication_sbss_start();
	void _mainapplication_sbss_size();
	void _mainapplication_bss_start();
	void _mainapplication_bss_size();
	void _corec_sdata_start();
	void _corec_sdata_size();
	void _corec_sbss_start();
	void _corec_sbss_size();
	void _corec_bss_start();
	void _corec_bss_size();
	void _cored_segment_end();
	void _end();

	// libg.a imports used during reinitialization.
	void* malloc(unsigned int size);
	void free(void* ptr);
	char* strncpy(char* dst, const char* src, unsigned int size);
	void* memset(void* dst, int value, unsigned int size);
	void* memcpy(void* dst, const void* src, unsigned int size);
}

struct PerOverlayInfo
{
	char* overlayFilename_Code;
	char* overlayFilename_Data;
	int overlayID_Code;
	int overlayID_Data;
	unsigned int bssSize;
	void* p_bss;
	void* p_StartOfSection;
	void* p_EndOfSection;
};

namespace Reinit
{
	extern int m_iActiveOptionalOverlayID;
	void ZeroMainApplicationData(int argc, char** argv);
	bool Init(PerOverlayInfo* pOptionalOverlays, int iNumOptionalOverlays);
	void GetUnloadedOverlayMemory(void*& pPointer, unsigned int& size);
	void GetUsableMemory(void*& pBottomPointer, void*& pTopPointer);
}

void GameSpecificOverlayInit(int, const char**);
void GameSpecificOverlaySelect(int, const char**);
void GameSpecificInitializeOverlayData(int, const char**, unsigned int);

#endif
