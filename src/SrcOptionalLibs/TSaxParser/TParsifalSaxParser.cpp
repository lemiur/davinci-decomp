// TParsifalSaxParser.cpp -- adapt Parsifal callbacks to the engine SAX interface
#include "TParsifalSaxParser.h"
#include "TSaxNode.h"
#include "StdString.h"


void MemCpy(void*, const void*, unsigned int);

class TCharBuffer
{
public:
	TCharBuffer(const char* buffer, int size)
		: m_pBuffer(buffer), m_bufferSize(size), m_currentBufIndex(0) {}

	int Read(unsigned char* buf, int count);

private:
	const char* m_pBuffer;
	int m_bufferSize;
	int m_currentBufIndex;
};






TParsifalSaxParser::TParsifalSaxParser()
	: m_pParsifalParser(0), m_bParserRequiresReset(true)
{


}




TParsifalSaxParser::~TParsifalSaxParser()
{
	FreeParser();
}




bool TParsifalSaxParser::Init()
{
	if (!m_pParsifalParser)
	{

		if (!XMLParser_Create(&m_pParsifalParser))
		{

			return false;
		}



		m_pParsifalParser->startDocumentHandler = Parsifal_StartDocument;
		m_pParsifalParser->endDocumentHandler = Parsifal_EndDocument;
		m_pParsifalParser->startElementHandler = Parsifal_StartElementHandler;
		m_pParsifalParser->endElementHandler = Parsifal_EndElementHandler;
		m_pParsifalParser->charactersHandler = Parsifal_CharactersHandler;
		m_pParsifalParser->errorHandler = Parsifal_ErrorHandler;
		m_pParsifalParser->UserData = this;
		m_bParserRequiresReset = false;
	}

	return true;
}






bool TParsifalSaxParser::Parse(TSaxXMLHandlerInterface* pEventHandler, const char* pDataBuffer, int nDataBufferSize)
{

	if (m_bParserRequiresReset)
	{
		if (!FreeParser())
			return false;

		if (!Init())
			return false;
	}



	if (m_pParsifalParser && nDataBufferSize > 0)
	{
		Set_EventHandler(pEventHandler);


		TCharBuffer inputWrapper(pDataBuffer, nDataBufferSize);



		return XMLParser_Parse(m_pParsifalParser, Parsifal_CharBufferHandler, &inputWrapper, 0) != 0;
	}


	return false;
}


inline int TCharBuffer::Read(unsigned char* buf, int count)
{
	int end = count + m_currentBufIndex;
	const char* src = m_pBuffer + m_currentBufIndex;
	if (end < m_bufferSize)
	{
		MemCpy(buf, src, count);
		m_currentBufIndex = end;
		return count;
	}
	int remaining = m_bufferSize - m_currentBufIndex;
	MemCpy(buf, src, remaining);
	m_currentBufIndex = m_bufferSize;
	return remaining;
}






bool TParsifalSaxParser::SetParserParameters()
{
	return m_pParsifalParser != 0;

}





int TParsifalSaxParser::Parsifal_StartDocument(void* pUserData)
{

	return !static_cast<TParsifalSaxParser*>(pUserData)->Send_StartDocumentEvent();
}





int TParsifalSaxParser::Parsifal_EndDocument(void* pUserData)
{

	return !static_cast<TParsifalSaxParser*>(pUserData)->Send_EndDocumentEvent();
}




/*
int TParsifalSaxParser::Parsifal_StartElementHandler(void* pUserData, const char* pUri, const char* pLocalName, const char* pQName, tagXMLVECTOR* atts) // NONMATCHING: needs Clear and SetAllocLength in StdDynArray.hpp
{
	TParsifalSaxParser* pParser = static_cast<TParsifalSaxParser*>(pUserData);


	TXMLLeafData nodeData(pQName);
	if (*pUri)
	{
		nodeData.m_namespaceURI = pUri;
		nodeData.m_localName = pLocalName;
	}


	TSaxNameAttribMap nodeMap;
	if (atts->length > 0)
	{

		static TArray<TXMLAttribute> attrList;
		attrList.Clear();
		attrList.SetAllocLength(atts->length);


		for (int i = 0; i < atts->length; ++i)
		{

			tagXMLRUNTIMEATT* pThisAttribute = static_cast<tagXMLRUNTIMEATT*>(XMLVector_Get(atts, i));

			TXMLAttribute attr(pThisAttribute->qname, pThisAttribute->value);
			if (*pThisAttribute->uri)
			{
				attr.m_namespaceURI = pThisAttribute->uri;
				attr.m_localName = pThisAttribute->localName;
			}

			attrList.Add(attr);
		}

		nodeMap.m_dataMap = &attrList;
	}


	TSaxNode currentNode(&nodeData, &nodeMap);


	bool bCallBackSuccess = pParser->Send_StartElementEvent(currentNode);

	return !bCallBackSuccess;
}
*/



/*
int TParsifalSaxParser::Parsifal_EndElementHandler(void* pUserData, const char* pQName, const char*, const char*) // NONMATCHING: needs TString constructors and destructor in StdString.h
{



	TString strQName(pQName);
	return !static_cast<TParsifalSaxParser*>(pUserData)->Send_EndElementEvent(strQName);
}
*/



/*
int TParsifalSaxParser::Parsifal_CharactersHandler(void* pUserData, const char* pChars, int cbSize) // NONMATCHING: needs TString constructors and destructor in StdString.h
{

	TParsifalSaxParser* pParser = static_cast<TParsifalSaxParser*>(pUserData);

	if (cbSize > 0)
	{
		TString strChars(cbSize, pChars);
		return !pParser->Send_StringEvent(strChars);
	}
	return 0;
}
*/



/*
void TParsifalSaxParser::Parsifal_ErrorHandler(tagXMLPARSER* parser) // NONMATCHING: needs TString constructors and destructor in StdString.h
{
	TParsifalSaxParser* pParser = static_cast<TParsifalSaxParser*>(parser->UserData);


	TString strErrorString(parser->ErrorString);
	pParser->Send_ErrorEvent(TSaxXMLHandlerInterface::XML_ERROR, strErrorString);
	pParser->m_bParserRequiresReset = true;
}
*/





int TParsifalSaxParser::Parsifal_CharBufferHandler(unsigned char* buf, int cBytes, int* cBytesActual, void* pInputData)
{
	TCharBuffer* pDataBuf = static_cast<TCharBuffer*>(pInputData);
	*cBytesActual = pDataBuf->Read(buf, cBytes);
	return *cBytesActual < cBytes;
}
