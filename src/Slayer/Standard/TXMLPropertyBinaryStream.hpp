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
};

#endif
