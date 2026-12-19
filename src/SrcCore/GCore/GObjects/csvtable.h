#ifndef CSVTABLE_H
#define CSVTABLE_H
#include "StdStringTable.h"

class TString;
class TTextReaderParams;
class TTextReader;

// TCSVTable -- A comma-separated table, read row by row from a locked text resource.
class TCSVTable
{
public:
	TCSVTable() { pTableFile = 0; }
	~TCSVTable();
	bool LoadTable(const TString& filename);
	bool ReadRow(TArray<const char*>& dString);
	bool SeekTo(const char* marker);

	unsigned int GetLineNumber() { return row - 1; }
	void Reset() { row = 0; }
	static void GetReaderParams(TTextReaderParams& output);
private:
	unsigned int row;
	TTextReader* pTableFile;
};

// TCSVStringTable -- Unique strings, compared without case, that compact into one block sorted for lookup.
class TCSVStringTable
{
public:
	TCSVStringTable();
	~TCSVStringTable();
	unsigned short Insert(const TString& source, bool);
	unsigned short Insert(const char* pSource, bool toLowercase);
	int GetCompactedLength() const;
	void Compact(void* pWrite);

	int Count() { return m_table.StringCount(); }
	const char* Get(int index) { return m_table[index]; }
protected:
	TStrTable m_table;
};

#endif
