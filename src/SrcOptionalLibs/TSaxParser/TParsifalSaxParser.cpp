// TParsifalSaxParser.cpp -- adapt Parsifal callbacks to the engine SAX interface
#include "TParsifalSaxParser.h"
#include "TSaxNode.h"
#include "StdString.h"
#include "TXMLAttribute.h"
#include "stdMemory.h"
// Bottom-up inlining keeps SetAllocLength out of Expand for TXMLAttribute.
// flags: -inline bottomup
class TCharBuffer
{
public:
	// TCharBuffer -- The caller retains ownership of the source.
	TCharBuffer(const char* buffer, int size)
		: m_pBuffer(buffer), m_bufferSize(size), m_currentBufIndex(0) {}

	int Read(unsigned char* buf, int count);

private:
	const char* m_pBuffer;
	int m_bufferSize;
	int m_currentBufIndex;
};




// TParsifalSaxParser::TParsifalSaxParser
TParsifalSaxParser::TParsifalSaxParser()
	: m_pParsifalParser(0), m_bParserRequiresReset(true)
{


}



// TParsifalSaxParser::~TParsifalSaxParser
TParsifalSaxParser::~TParsifalSaxParser()
{
	FreeParser();
}



// TParsifalSaxParser::Init -- Create the Parsifal parser and install the SAX callbacks.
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





// TParsifalSaxParser::Parse -- Reset the parser when required and parse a borrowed buffer synchronously.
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

// Read -- Copy at most the remaining bytes and advance the read position.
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





// TParsifalSaxParser::SetParserParameters
bool TParsifalSaxParser::SetParserParameters()
{
	return m_pParsifalParser != 0;

}




// TParsifalSaxParser::Parsifal_StartDocument -- Translate engine success to the Parsifal zero return code.
int TParsifalSaxParser::Parsifal_StartDocument(void* pUserData)
{

	return !static_cast<TParsifalSaxParser*>(pUserData)->Send_StartDocumentEvent();
}




// TParsifalSaxParser::Parsifal_EndDocument
int TParsifalSaxParser::Parsifal_EndDocument(void* pUserData)
{

	return !static_cast<TParsifalSaxParser*>(pUserData)->Send_EndDocumentEvent();
}




// TParsifalSaxParser::Parsifal_StartElementHandler -- Build a temporary SAX node using the shared attribute array.
int TParsifalSaxParser::Parsifal_StartElementHandler(void* pUserData, const char* pUri, const char* pLocalName, const char* pQName, tagXMLVECTOR* atts) // NONMATCHING: namespace test row starts at +0x134 instead of +0x130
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
		attrList.Reserve(atts->length);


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




// TParsifalSaxParser::Parsifal_EndElementHandler
int TParsifalSaxParser::Parsifal_EndElementHandler(void* pUserData, const char*, const char*, const char* pQName)
{



	TString strQName(pQName);
	return !static_cast<TParsifalSaxParser*>(pUserData)->Send_EndElementEvent(strQName);
}




// TParsifalSaxParser::Parsifal_CharactersHandler -- Copy the counted text before dispatching the event.
int TParsifalSaxParser::Parsifal_CharactersHandler(void* pUserData, const char* pChars, int cbSize)
{

	TParsifalSaxParser* pParser = static_cast<TParsifalSaxParser*>(pUserData);

	if (cbSize > 0)
	{
		TString strChars(cbSize, pChars);
		return !pParser->Send_StringEvent(strChars);
	}
	return 0;
}




// TParsifalSaxParser::Parsifal_ErrorHandler
void TParsifalSaxParser::Parsifal_ErrorHandler(tagXMLPARSER* parser)
{
	TParsifalSaxParser* pParser = static_cast<TParsifalSaxParser*>(parser->UserData);


	TString strErrorString(parser->ErrorString);
	pParser->Send_ErrorEvent(TSaxXMLHandlerInterface::SAX_ERROR_OTHER, strErrorString);
	pParser->m_bParserRequiresReset = true;
}





// TParsifalSaxParser::Parsifal_CharBufferHandler -- Supply bytes from the caller's input buffer.
int TParsifalSaxParser::Parsifal_CharBufferHandler(unsigned char* buf, int cBytes, int* cBytesActual, void* pInputData)
{
	TCharBuffer* pDataBuf = static_cast<TCharBuffer*>(pInputData);
	*cBytesActual = pDataBuf->Read(buf, cBytes);
	return *cBytesActual < cBytes;
}
