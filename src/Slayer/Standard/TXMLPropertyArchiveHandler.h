#ifndef TXMLPROPERTYARCHIVEHANDLER_H
#define TXMLPROPERTYARCHIVEHANDLER_H

#include "TSaxXMLHandlerInterface.h"
#include "TXMLPropertyLinks.h"

class TXMLPropertyArchiveHandler : public TSaxXMLHandlerInterface
{
public:
	TXMLPropertyArchiveHandler();
	virtual ~TXMLPropertyArchiveHandler();
	void Cleanup();
	virtual bool Event_StartDocument();
	virtual bool Event_EndDocument();
	virtual bool Event_StartElement(const TSaxNode& node);
	virtual bool Event_EndElement(const TString&);
	virtual bool Event_StringLiteral(const TString& stringLiteral);
	virtual void Event_Error(ErrorCodes, const TString& errorString);

	bool m_fatalError;
	TXMLPropNodeLink* m_pRoot;
	TArray<TXMLPropNodeLink*> m_nodeStack;
	TString m_debugLastFile;
};
#endif
