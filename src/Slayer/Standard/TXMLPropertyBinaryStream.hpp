#ifndef TXMLPROPERTYBINARYSTREAM_HPP
#define TXMLPROPERTYBINARYSTREAM_HPP

#include "StdArchive.h"

class TXMLPropertyBinaryStream
{
public:
	TArchive* m_archive;
};

class TXMLPropertyBinaryStreamReader : public TXMLPropertyBinaryStream
{
public:
	template <class T> bool XML_Attr(const char*, T& data)
	{
		*m_archive << data;
		return true;
	}
	template <class T> void XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, int max);
};
































// Not declared inline: each unit that uses an instance keeps its own local copy of it.
template <class T> void TXMLPropertyBinaryStreamReader::XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, int max)
{
	int num = 0;
	*m_archive << num;
	num = (num < max) ? num : max;
	list.SetLength(num, T());
	for (int i = 0; i < num; i++)
	{
		list[i].XML_Serialize(f);
	}
}


#endif
