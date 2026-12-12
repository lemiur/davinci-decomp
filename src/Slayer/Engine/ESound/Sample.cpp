// Sample.cpp -- resident and streamed PS2 samples
#include "Sample.h"

const unsigned int SAMPLE_CHECKSUM = 0x534d504c; // SMPL








CSample::CSample(void* pData, unsigned int ID, const char* name, unsigned int size, unsigned int SPUAddress, unsigned int rate)
{
	m_pData = static_cast<unsigned char*>(pData);
	m_iLength = size;
	m_iCheckSum = SAMPLE_CHECKSUM;
	m_bMusic = m_bSpeech = false;
	m_name = name;
	m_ID = ID;
	m_SPUAddress = SPUAddress;
	m_rate = rate;
}




CSample::CSample(const char* name, unsigned int fileID, unsigned int size, unsigned int offset, unsigned int rate, bool bMusic)
{
	m_pData = 0;
	m_iLength = size;
	m_iCheckSum = SAMPLE_CHECKSUM;
	m_bMusic = bMusic;
	m_bSpeech = !bMusic;
	m_name = name;
	m_ID = fileID;
	m_offset = offset;
	m_rate = rate;
}









CSample::~CSample()
{
	m_iCheckSum = 0;
}




// Each 16-byte ADPCM frame decodes to 28 samples.
float CSample::GetLength()
{
	float duration = 28.0f * (m_iLength / 16.0f) / m_rate;

	return m_bMusic ? duration / 2.0f : duration;
}





























































































































































































































































































bool CSample::IsValidSample(CSample* pSample)
{
	if (!pSample)
		return false;

	if (pSample->m_iCheckSum != SAMPLE_CHECKSUM)
		return false;


	return true;



}
