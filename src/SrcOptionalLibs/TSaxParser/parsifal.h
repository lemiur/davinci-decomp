#ifndef PARSIFAL_H
#define PARSIFAL_H

struct tagXMLVECTOR
{
	int length;
	int capacity;
	int capacityIncrement;
	int itemSize;
	unsigned char* array;
};

struct tagXMLRUNTIMEATT
{
	char* qname;
	char* value;
	char* uri;
	char* localName;
	char* prefix;
	// nameBuf and valBuf not yet declared.
};

struct tagBUFFEREDISTREAM;
struct tagXMLPARSERRUNTIME;
struct tagXMLPARSER
{
	tagBUFFEREDISTREAM* reader;
	tagXMLPARSERRUNTIME* prt;
	char* DocumentElement;
	char ErrorString[128];
	int ErrorCode;
	int ErrorLine;
	int ErrorColumn;
	void* UserData;
	unsigned long XMLFlags;
	int (*startDocumentHandler)(void*);
	int (*endDocumentHandler)(void*);
	int (*startCDATAHandler)(void*);
	int (*endCDATAHandler)(void*);
	int (*endDTDHandler)(void*);
	int (*charactersHandler)(void*, const char*, int);
	int (*ignorableWhitespaceHandler)(void*, const char*, int);
	int (*commentHandler)(void*, const char*, int);
	int (*defaultHandler)(void*, const char*, int);
	int (*startElementHandler)(void*, const char*, const char*, const char*, tagXMLVECTOR*);
	int (*endElementHandler)(void*, const char*, const char*, const char*);
	// processingInstructionHandler, startDTDHandler, xmlDeclHandler, skippedEntityHandler,
	// startEntityHandler, endEntityHandler, resolveEntityHandler, externalEntityParsedHandler
	unsigned char unkD4[32];
	void (*errorHandler)(tagXMLPARSER*);
};

extern "C"
{
	tagXMLPARSER* XMLParser_Create(tagXMLPARSER**);
	void XMLParser_Free(tagXMLPARSER*);
	int XMLParser_Parse(tagXMLPARSER*, int (*)(unsigned char*, int, int*, void*), void*, const char*);
	void* XMLVector_Get(tagXMLVECTOR*, int);
}

#endif
