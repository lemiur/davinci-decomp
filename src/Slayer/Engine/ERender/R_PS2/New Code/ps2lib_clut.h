#ifndef PS2LIB_CLUT_H
#define PS2LIB_CLUT_H

#include "ps2lib_surface.h"

class PS2ClutDesc
{
public:
	unsigned int m_tex0Data;
	unsigned char m_bufferSize;
	unsigned char m_pixelType;
	unsigned char m_allocFlags;
	bool m_bOwnedByTexture;
};

class PS2Clut
{
public:
	PS2SimpleCache* m_pVRAMMem;
	PS2ClutDesc m_desc;
	PS2SurfaceUploadData m_uploadData;
	PS2Clut* m_pNextFree;
	PS2Clut* m_pNextUsed;

	static PS2Clut* s_freeList;
	static PS2Clut* s_pFree;
	static PS2SimpleCacheManager* s_pVRAMManager;
	static unsigned int s_maxCluts;

	void Reset()
	{
		m_pVRAMMem = 0;
		m_desc.m_tex0Data = 0;
		m_desc.m_bufferSize = 0;
		m_desc.m_pixelType = 0;
		m_desc.m_allocFlags = 0;
		m_desc.m_bOwnedByTexture = false;
		m_uploadData.Reset();
	}

	static void CreateHandles()
	{
		PS2Clut* pCluts = new PS2Clut[300];
		if (s_freeList)
			s_freeList[299].m_pNextFree = pCluts;
		s_freeList = pCluts;
		s_maxCluts += 300;
		PS2Clut* p = pCluts;
		unsigned int count = 300;
		while (count--)
		{
			p->Reset();
			p->m_pNextFree = p + 1;
			++p;
		}
		pCluts[299].m_pNextFree = 0;
		s_pFree = pCluts;
	}

	static void Init();
	static PS2Clut* Create(const void*, unsigned int, unsigned int, unsigned int);
	void CreateMe(const void*, unsigned int, unsigned int, unsigned int);
	bool SetExplicitSrcAddress(void* pDataSource);
	void Delete();
	void SetSource(void* source)
	{
		if (SetExplicitSrcAddress(source) && m_pVRAMMem)
			m_pVRAMMem->m_cacheStatus |= 2;
	}
















	PS2Clut()
	{
		m_desc.m_allocFlags = 0;
		m_pVRAMMem = 0;

		m_pNextFree = 0;
		m_pNextUsed = 0;
	}
};

#endif
