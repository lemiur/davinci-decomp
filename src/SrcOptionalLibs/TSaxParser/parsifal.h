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

// Runtime attributes own two expandable strings with inline storage.
struct tagXMLSTRINGBUF
{
	int capacity;
	int blocksize;
	int len;
	int useStatic;
	char* str;
	char storage[128];
};

struct tagXMLRUNTIMEATT
{
	char* qname;
	char* value;
	char* uri;
	char* localName;
	char* prefix;
	tagXMLSTRINGBUF nameBuf;
	tagXMLSTRINGBUF valBuf;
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
	// Unused callback slots. Their argument lists are absent from the debug types.
	int (*processingInstructionHandler)(...);
	int (*startDTDHandler)(...);
	int (*xmlDeclHandler)(...);
	int (*skippedEntityHandler)(...);
	int (*startEntityHandler)(...);
	int (*endEntityHandler)(...);
	int (*resolveEntityHandler)(...);
	int (*externalEntityParsedHandler)(...);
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
