#ifndef TSAXPARSER_H
#define TSAXPARSER_H

#include "TSaxXMLHandlerInterface.h"

class TTextReader;
enum SAX_PARSER_TYPES { SAX_PARSIFAL }; // Parser selection is ignored

class TSaxParserInterface
{
public:
	virtual bool Parse(TSaxXMLHandlerInterface*, const char*, int) = 0;
	virtual bool Parse(TSaxXMLHandlerInterface*, TTextReader*) = 0;
};

class TSaxParser : public TSaxParserInterface
{
public:
	TSaxParser();
	virtual bool Parse(TSaxXMLHandlerInterface*, const char*, int) = 0;
	virtual bool Parse(TSaxXMLHandlerInterface*, TTextReader*);
	virtual ~TSaxParser();
	virtual bool Init() = 0;
	virtual bool SetParserParameters() = 0;
	virtual void Set_EventHandler(TSaxXMLHandlerInterface* pEventHandler);

	static TSaxParserInterface* CreateParser(SAX_PARSER_TYPES);
	static void DestroyParser(TSaxParserInterface*);

protected:
	bool Send_StartDocumentEvent();
	bool Send_EndDocumentEvent();
	bool Send_StartElementEvent(const TSaxNode& node);
	bool Send_EndElementEvent(const TString& nodeName);
	bool Send_StringEvent(const TString& stringLiteral);
	bool Send_ErrorEvent(TSaxXMLHandlerInterface::ErrorCodes, const TString&);

private:
	TSaxXMLHandlerInterface* m_pEventHandler;
	static TSaxParser* s_pDefaultParser;
	static int s_numParserAllocs;
};

#endif
