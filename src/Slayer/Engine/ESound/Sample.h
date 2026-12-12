#ifndef SAMPLE_H
#define SAMPLE_H

#include "StdString.h"

class CSample
{
public:
	TString m_name;
	unsigned char* m_pData;
	int m_iLength;
	unsigned int m_ID;
	unsigned int m_iCheckSum;
	unsigned int m_rate;
	union
	{
		unsigned int m_SPUAddress;
		unsigned int m_offset;
	};
	bool m_bMusic;
	bool m_bSpeech;

	CSample(void* pData, unsigned int ID, const char* name, unsigned int size, unsigned int SPUAddress, unsigned int rate);
	CSample(const char* name, unsigned int fileID, unsigned int size, unsigned int offset, unsigned int rate, bool bMusic);
	virtual ~CSample();
	float GetLength();
	static bool IsValidSample(CSample* pSample);
};

#endif
