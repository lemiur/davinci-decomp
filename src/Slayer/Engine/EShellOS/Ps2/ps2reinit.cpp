// flags: -inline deferred
// Deferred emission gives Reinit::Init its recorded 312 bytes and puts the overlay loader first.
#include "ps2reinit.h"
#include "ps2TTY_Text.h"
enum { MAX_ARGUMENTS = 64, ARGUMENT_SIZE = 256 };
static char aSDATA_SaveBuffer[32 * 1024];

namespace Reinit
{
int m_iActiveOptionalOverlayID = -1;
PerOverlayInfo* m_pOptionalOverlays;
int m_iNumOptionalOverlays;
unsigned int sdataSize;
void* p_sdata;
void* p_sdata_SaveBuff;
unsigned int sbssSize;
void* p_sbss;
PerOverlayInfo m_CoreOverlay;
// LoadOverlay
static inline bool LoadOverlay(char* filename, int overlayID)
{
	void* address = _overlay_group_addresses[overlayID];
	if (!address)
		return false;
	TTY_Text("Loading Overlay: %s\n", filename);
	if (!mwLoadOverlay(filename, address))
		return false;
	return true;
}
// OptionalOverlaySelected
static inline bool OptionalOverlaySelected()
{
	bool selected = m_iActiveOptionalOverlayID >= 0;
	if (selected)
		selected = m_iActiveOptionalOverlayID < m_iNumOptionalOverlays;
	return selected;
}

































































































































// Reinit::ZeroMainApplicationData -- Preserve the argument pointers and strings while clearing BSS.
void ZeroMainApplicationData(int argc, char** argv) // NONMATCHING: the compiler reuses argv[i] across the pointer save instead of reloading it
{
	char* argv_pointers[MAX_ARGUMENTS];
	char argv_strings[MAX_ARGUMENTS][ARGUMENT_SIZE];

	// The argument strings can live in the memory we are about to clear.



	for (int i = 0; i < argc; ++i)
	{
		argv_pointers[i] = argv[i];
		strncpy(argv_strings[i], argv[i], ARGUMENT_SIZE - 1);
		argv_strings[i][ARGUMENT_SIZE - 1] = 0;
	}


	memset(reinterpret_cast<void*>(_mainapplication_sbss_start), 0, reinterpret_cast<unsigned int>(_mainapplication_sbss_size));
	memset(reinterpret_cast<void*>(_mainapplication_bss_start), 0, reinterpret_cast<unsigned int>(_mainapplication_bss_size));


	for (int i = 0; i < argc; ++i)
	{
		argv[i] = argv_pointers[i];
		strncpy(argv[i], argv_strings[i], ARGUMENT_SIZE - 1);
		argv[i][ARGUMENT_SIZE - 1] = 0;
	}

}


// Reinit::Init
bool Init(PerOverlayInfo* pOptionalOverlays, int iNumOptionalOverlays)
{


	sdataSize = reinterpret_cast<unsigned int>(_corec_sdata_size);
	p_sdata = reinterpret_cast<void*>(_corec_sdata_start);
	p_sdata_SaveBuff = aSDATA_SaveBuffer;
	if (sdataSize >= sizeof(aSDATA_SaveBuffer))
	{

		return false;
	}

	sbssSize = reinterpret_cast<unsigned int>(_corec_sbss_size);
	p_sbss = reinterpret_cast<void*>(_corec_sbss_start);

	m_CoreOverlay.overlayFilename_Code = "cdrom0:\\COREC.BIN;1";
	m_CoreOverlay.overlayFilename_Data = "cdrom0:\\CORED.BIN;1";
	m_CoreOverlay.overlayID_Code = 1;
	m_CoreOverlay.overlayID_Data = 2;
	m_CoreOverlay.bssSize = reinterpret_cast<unsigned int>(_corec_bss_size);
	m_CoreOverlay.p_bss = reinterpret_cast<void*>(_corec_bss_start);

	m_iActiveOptionalOverlayID = -1;
	m_pOptionalOverlays = pOptionalOverlays;
	m_iNumOptionalOverlays = iNumOptionalOverlays;


	memcpy(p_sdata_SaveBuff, p_sdata, sdataSize);



	return LoadOverlay(m_CoreOverlay.overlayFilename_Code, m_CoreOverlay.overlayID_Code);


}

// Reinit::GetUnloadedOverlayMemory -- Return the aligned interval beyond the last loaded overlay.
void GetUnloadedOverlayMemory(void*& pPointer, unsigned int& size)
{
	if (OptionalOverlaySelected())
	{
		pPointer = m_pOptionalOverlays[m_iActiveOptionalOverlayID].p_EndOfSection;
	}
	else
	{
		pPointer = reinterpret_cast<void*>(_cored_segment_end);
	}


	pPointer = reinterpret_cast<void*>((reinterpret_cast<unsigned int>(pPointer) & ~15U) + 16);

	unsigned int aligned_end = reinterpret_cast<unsigned int>(_end);
	aligned_end = (aligned_end - 1) & ~15U;

	if (aligned_end < reinterpret_cast<unsigned int>(pPointer))
	{
		pPointer = 0;
		size = 0;
	}
	else size = aligned_end - reinterpret_cast<unsigned int>(pPointer);
}



































































// Reinit::GetUsableMemory -- Find the largest allocation once and reuse its bounds.
void GetUsableMemory(void*& pBottomPointer, void*& pTopPointer)
{
	static bool bFirstTime = true;
	static void* largestPtr;
	static void* largestPtrTop;





	if (bFirstTime)
	{

















		char* extraMemAlloc = static_cast<char*>(malloc(10 * 1024));










		unsigned int largestSize = 32 * 1024 * 1024;








		bFirstTime = false;
		largestPtr = malloc(largestSize);
		while (!largestPtr)
		{

			largestSize -= 1024;




			largestPtr = malloc(largestSize);
		}


		largestPtrTop = static_cast<char*>(largestPtr) + largestSize;
		if (extraMemAlloc)

			free(extraMemAlloc);
	}





	pBottomPointer = largestPtr;
	pTopPointer = largestPtrTop;


	TTY_Text("Memory Bottom Ptr %10d\n", pBottomPointer);
	TTY_Text("Memory    Top Ptr %10d\n", pTopPointer);
}









// InitializeOverlayData
static inline bool InitializeOverlayData()
{
	memcpy(p_sdata, p_sdata_SaveBuff, sdataSize);
	memset(p_sbss, 0, sbssSize);
	memset(m_CoreOverlay.p_bss, 0, m_CoreOverlay.bssSize);
	if (!LoadOverlay(m_CoreOverlay.overlayFilename_Data, m_CoreOverlay.overlayID_Data))
		return false;

	if (OptionalOverlaySelected())
	{
		memset(m_pOptionalOverlays[m_iActiveOptionalOverlayID].p_bss, 0,
			m_pOptionalOverlays[m_iActiveOptionalOverlayID].bssSize);
		return LoadOverlay(m_pOptionalOverlays[m_iActiveOptionalOverlayID].overlayFilename_Data,
			m_pOptionalOverlays[m_iActiveOptionalOverlayID].overlayID_Data);
	}
	return true;
}
}






















































// GameSpecificOverlayInit
void GameSpecificOverlayInit(int, const char**)
{
	Reinit::Init(0, 0);
}
// GameSpecificOverlaySelect
void GameSpecificOverlaySelect(int, const char**)
{
	Reinit::m_iActiveOptionalOverlayID = -1;
}

// GameSpecificInitializeOverlayData
void GameSpecificInitializeOverlayData(int, const char**, unsigned int)
{

	Reinit::InitializeOverlayData();
}
