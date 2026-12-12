// TSaxParser.cpp -- dispatch events and share the default parser
#include "TParsifalSaxParser.h"
#include "StdTextReader.h"

TSaxParser* TSaxParser::s_pDefaultParser = 0;
int TSaxParser::s_numParserAllocs = 0;



























// TSaxParser::TSaxParser
TSaxParser::TSaxParser()
	: m_pEventHandler(0)
{

}



// TSaxParser::~TSaxParser
TSaxParser::~TSaxParser()
{
}







// TSaxParser::Set_EventHandler -- Store the caller-owned event handler.
void TSaxParser::Set_EventHandler(TSaxXMLHandlerInterface* pEventHandler) { m_pEventHandler = pEventHandler; }



// TSaxParser::Send_StartDocumentEvent -- All event dispatches fail when no handler is installed.
bool TSaxParser::Send_StartDocumentEvent()
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_StartDocument();
	return false;
}



// TSaxParser::Send_EndDocumentEvent
bool TSaxParser::Send_EndDocumentEvent()
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_EndDocument();
	return false;
}



// TSaxParser::Send_StartElementEvent
bool TSaxParser::Send_StartElementEvent(const TSaxNode& node)
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_StartElement(node);
	return false;
}



// TSaxParser::Send_EndElementEvent
bool TSaxParser::Send_EndElementEvent(const TString& nodeName)
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_EndElement(nodeName);
	return false;
}



// TSaxParser::Send_StringEvent
bool TSaxParser::Send_StringEvent(const TString& stringLiteral)
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_StringLiteral(stringLiteral);
	return false;
}



// TSaxParser::Send_ErrorEvent
bool TSaxParser::Send_ErrorEvent(TSaxXMLHandlerInterface::ErrorCodes errorCode, const TString& errorString)
{
	if (m_pEventHandler)
	{
		m_pEventHandler->Event_Error(errorCode, errorString);
		return true;
	}
	return false;
}




// TSaxParser::Parse
bool TSaxParser::Parse(TSaxXMLHandlerInterface* pEventHandler, TTextReader* pDataReader)
{
	return Parse(pEventHandler, pDataReader->pBuffer, pDataReader->nBuffer);
}



// TSaxParser::CreateParser -- Acquire a reference to the shared Parsifal parser.
TSaxParserInterface* TSaxParser::CreateParser(SAX_PARSER_TYPES)
{






	if (!s_pDefaultParser)
	{
		s_pDefaultParser = new TParsifalSaxParser;
		bool bParsifalParserInit = s_pDefaultParser->Init();

		if (!bParsifalParserInit)
		{

			delete s_pDefaultParser;
			s_pDefaultParser = 0;
			s_numParserAllocs = 0;
		}
	}


	if (s_pDefaultParser)
	{
		++s_numParserAllocs;
		return s_pDefaultParser;
	}
	return 0;

}



// TSaxParser::DestroyParser -- Release a parser and update the default instance count.
void TSaxParser::DestroyParser(TSaxParserInterface*)
{
	--s_numParserAllocs;
	if (s_numParserAllocs <= 0)
	{
		delete s_pDefaultParser;
		s_pDefaultParser = 0;
		s_numParserAllocs = 0;
	}
}
