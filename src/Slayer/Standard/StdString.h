#ifndef STDSTRING_H
#define STDSTRING_H

class TString
{
public:
	bool operator==(const char* pSrc) const;

	char* pData;
};

class TOpCharArray
{
public:
	static int RemoveCharacter(char* buffer, char characterToRemove);
};

#endif
