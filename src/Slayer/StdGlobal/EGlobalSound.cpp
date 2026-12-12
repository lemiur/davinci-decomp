// EGlobalSound.cpp -- PS2 reverb presets and speech timing data
#include "EGlobalSound.h"

char* g_pPS2ReverbPresets[] =
{
	"Off", "Room", "Studio (small)", "Studio (medium)", "Studio (large)",
	"Hall", "Space echo", "Echo", "Delay", "Pipe echo", 0
};






















































char* TAudioReverbParams::GetReverbName()
{

	return g_pPS2ReverbPresets[m_type];



}
























































































































void* TPhonemeData::GetDataStart()
{
	if (*reinterpret_cast<unsigned short*>(this) >= 10000)
		return reinterpret_cast<unsigned int*>(this) + 1;

	return this;
}

TPhonemeWord* TPhonemeData::GetWord(unsigned short index)
{

	return reinterpret_cast<TPhonemeWord*>(static_cast<unsigned short*>(GetDataStart()) + 1) + index;
}

TPhoneme* TPhonemeData::GetPhoneme(unsigned short index)
{

	return reinterpret_cast<TPhoneme*>(static_cast<char*>(GetDataStart()) + GetPhonemeOffset() + sizeof(unsigned short)) + index;
}
