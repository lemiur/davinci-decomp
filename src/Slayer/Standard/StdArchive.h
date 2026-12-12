#ifndef STDARCHIVE_H
#define STDARCHIVE_H

class TString;
unsigned int Version_GetTech();
class TArchive
{
public:
	unsigned int version;
	unsigned int minRequiredVersion;
	bool m_bArchiveDefaults;
	TString* errorMessage;
	TArchive() : version(-1), m_bArchiveDefaults(false)
	{
		minRequiredVersion = 0;
		errorMessage = 0;
	}

























	virtual ~TArchive() {}
	virtual bool IsReading() = 0;
	virtual TArchive& operator<<(bool& v) = 0;
	virtual TArchive& operator<<(int& v) = 0;
	virtual TArchive& operator<<(unsigned int& v) = 0;
	virtual TArchive& operator<<(char& v) = 0;
	virtual TArchive& operator<<(unsigned char& v) = 0;
	virtual TArchive& operator<<(short& v) = 0;
	virtual TArchive& operator<<(unsigned short& v) = 0;
	virtual TArchive& operator<<(float& v) = 0;
	virtual TArchive& operator<<(double& v) = 0;
	virtual TArchive& operator<<(char*& v) = 0;
	virtual void Serialize(void* pBuffer, int len) = 0;
	virtual bool Tag(const char* value) = 0;
	virtual void LabelBegin(const char*) = 0;
	virtual void LabelEnd() = 0;
	virtual void Flush() = 0;
	virtual unsigned int Pos() = 0;
	virtual unsigned int Length() = 0;
	virtual bool SeekPosition(int offset) = 0;
	virtual const char* GetName() = 0;
	virtual int SizePush() = 0;
	virtual int SizePop() = 0;
	virtual void MarkPushLocation() = 0;
	virtual void MarkPopLocation() = 0;
	virtual void MarkSkip(bool ignore) = 0;
};

#endif
