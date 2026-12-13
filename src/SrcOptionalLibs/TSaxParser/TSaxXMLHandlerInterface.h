#ifndef TSAXXMLHANDLERINTERFACE_H
#define TSAXXMLHANDLERINTERFACE_H

class TString;
class TSaxNode;

class TSaxXMLHandlerInterface
{
public:
	enum ErrorCodes { SAX_ERROR_OTHER = 5 }; // Error names inferred
	virtual ~TSaxXMLHandlerInterface() {}
	virtual bool Event_StartDocument() = 0;
	virtual bool Event_EndDocument() = 0;
	virtual bool Event_StartElement(const TSaxNode& node) = 0;
	virtual bool Event_EndElement(const TString& nodeName) = 0;
	virtual bool Event_StringLiteral(const TString& stringLiteral) = 0;













































	// Event_Error
	virtual void Event_Error(ErrorCodes, const TString&) {}
};

#endif
