// TSaxParser.cpp -- dispatch events and share the default parser
#include "TParsifalSaxParser.h"
#include "StdTextReader.h"

TSaxParser* TSaxParser::s_pDefaultParser = 0;
int TSaxParser::s_numParserAllocs = 0;




























TSaxParser::TSaxParser()
	: m_pEventHandler(0)
{

}




TSaxParser::~TSaxParser()
{
}








void TSaxParser::Set_EventHandler(TSaxXMLHandlerInterface* pEventHandler) { m_pEventHandler = pEventHandler; }




bool TSaxParser::Send_StartDocumentEvent()
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_StartDocument();
	return false;
}




bool TSaxParser::Send_EndDocumentEvent()
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_EndDocument();
	return false;
}




bool TSaxParser::Send_StartElementEvent(const TSaxNode& node)
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_StartElement(node);
	return false;
}




bool TSaxParser::Send_EndElementEvent(const TString& nodeName)
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_EndElement(nodeName);
	return false;
}




bool TSaxParser::Send_StringEvent(const TString& stringLiteral)
{
	if (m_pEventHandler)
		return m_pEventHandler->Event_StringLiteral(stringLiteral);
	return false;
}




bool TSaxParser::Send_ErrorEvent(TSaxXMLHandlerInterface::ErrorCodes errorCode, const TString& errorString)
{
	if (m_pEventHandler)
	{
		m_pEventHandler->Event_Error(errorCode, errorString);
		return true;
	}
	return false;
}





bool TSaxParser::Parse(TSaxXMLHandlerInterface* pEventHandler, TTextReader* pDataReader)
{
	return Parse(pEventHandler, pDataReader->pBuffer, pDataReader->nBuffer);
}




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
