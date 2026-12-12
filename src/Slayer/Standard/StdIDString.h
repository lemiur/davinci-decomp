#ifndef STDIDSTRING_H
#define STDIDSTRING_H

class TIDString
{
public:
	TIDString();
	TIDString(const char* name);
	unsigned int m_CRC;
};

#include "StdIDString.hpp"

#endif
