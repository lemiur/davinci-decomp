#ifndef TMODULATORTABLE_H
#define TMODULATORTABLE_H

#include "TModulator.h"

class TVector;
class TModulatorTableArchive;

enum
{
	MOD_TABLE_SIZE = 64,
	MOD_NAME_SIZE = 16
};
// A sampled curve with a fixed-size name and byte-valued samples.
class TModulatorTable : public TModulator
{
public:
	TModulatorTable();
	virtual ~TModulatorTable();
	virtual float GetValue(float aTime);
	virtual bool SetName(const char* pszName);
	virtual bool SetName(TString aString);
	virtual const char* GetName();
	virtual bool IsName(const char* isname);
	virtual bool Serialize(TArchive& aArchive);


	// TModulatorTable::GenerateTable -- A sampled table has no editable knots.
	virtual void GenerateTable() {}
	virtual void AppendKnot(int, float, float) {}
	virtual int GetKnotCount() { return 0; }
	virtual bool GetKnotPos(int, TVector&) { return false; }
	virtual void ClearKnots() {}
	// TModulatorTable::GetType
	virtual int GetType() { return MODULATOR_TABLE; }
	virtual void SetProgramValue(float) {}





	// TModulatorTable::GetTableEntry
	virtual unsigned char GetTableEntry(int nIndex) { return m_LookupTable[nIndex]; }
	virtual void CopyArchive(TModulatorTableArchive* pSrc);

private:
	unsigned char m_LookupTable[MOD_TABLE_SIZE];
	char m_pszName[MOD_NAME_SIZE];
};
// Archive representation of the samples and name.
class TModulatorTableArchive
{
public:
	unsigned char m_LookupTable[MOD_TABLE_SIZE];
	char m_pszName[MOD_NAME_SIZE];

	virtual bool Serialize(TArchive& aArchive);
};

TArchive& operator<<(TArchive& archive, TModulatorTableArchive& aModulatorTableArchive);

// StdMemory declarations pending integration with stdMemory.h.
unsigned int StrLen(const char* pSrc);
void StrCpy(char* pDst, const char* pSrc);
void StrNCpy(char* pDst, const char* pSrc, unsigned int len);

#endif
