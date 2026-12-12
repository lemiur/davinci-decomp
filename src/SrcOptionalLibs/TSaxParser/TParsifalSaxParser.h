#ifndef TPARSIFALSAXPARSER_H
#define TPARSIFALSAXPARSER_H
#include "parsifal.h"

#include "TSaxParser.h"

struct tagXMLPARSER;
struct tagXMLVECTOR;

class TParsifalSaxParser : public TSaxParser
{
public:
	TParsifalSaxParser();
	virtual bool Parse(TSaxXMLHandlerInterface*, const char*, int);
	virtual ~TParsifalSaxParser();
	virtual bool Init();
	virtual bool SetParserParameters();

private:
	bool FreeParser();
	tagXMLPARSER* m_pParsifalParser;
	bool m_bParserRequiresReset;

	static int Parsifal_StartDocument(void*);
	static int Parsifal_EndDocument(void*);
	static int Parsifal_StartElementHandler(void*, const char*, const char*, const char*, tagXMLVECTOR*);
	static int Parsifal_EndElementHandler(void*, const char*, const char*, const char*);
	static int Parsifal_CharactersHandler(void*, const char*, int);
	static void Parsifal_ErrorHandler(tagXMLPARSER*);
	static int Parsifal_CharBufferHandler(unsigned char*, int, int*, void*);
};
// FreeParser
inline bool TParsifalSaxParser::FreeParser()
{
	if (m_pParsifalParser)
	{
		XMLParser_Free(m_pParsifalParser);
		m_pParsifalParser = 0;
		m_bParserRequiresReset = true;
	}
	return true;
}

#endif

