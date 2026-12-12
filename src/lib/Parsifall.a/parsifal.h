// Parsifal by Toni Uusitalo, public domain. Reconstructed from the PS2 binary.
// The public header, shared by the library's C units and the C++ TSaxParser binding.
#ifndef PARSIFAL_H
#define PARSIFAL_H

typedef struct tagXMLVECTOR
{
	int length;
	int capacity;
	int capacityIncrement;
	int itemSize;
	unsigned char* array;
} XMLVECTOR;

// Runtime attributes own two expandable strings with inline storage.
typedef struct tagXMLSTRINGBUF
{
	int capacity;
	int blocksize;
	int len;
	int useStatic;
	char* str;
	char storage[128];
} XMLSTRINGBUF;

typedef struct tagXMLRUNTIMEATT
{
	char* qname;
	char* value;
	char* uri;
	char* localName;
	char* prefix;
	XMLSTRINGBUF nameBuf;
	XMLSTRINGBUF valBuf;
} XMLRUNTIMEATT;

typedef struct tagXMLPARSER XMLPARSER;
struct tagBUFFEREDISTREAM;
struct tagXMLPARSERRUNTIME;
struct tagXMLPARSER
{
	struct tagBUFFEREDISTREAM* reader;
	struct tagXMLPARSERRUNTIME* prt;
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
	int (*startElementHandler)(void*, const char*, const char*, const char*, XMLVECTOR*);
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
	void (*errorHandler)(XMLPARSER*);
};

typedef int (*XMLINPUTSRC)(unsigned char*, int, int*, void*);

#ifdef __cplusplus
extern "C"
{
#endif
	XMLPARSER* XMLParser_Create(XMLPARSER** parser);
	void XMLParser_Free(XMLPARSER* parser);
	int XMLParser_Parse(XMLPARSER* parser, XMLINPUTSRC input, void* data, const char* encoding);
	void* XMLVector_Get(XMLVECTOR* vector, int index);
#ifdef __cplusplus
}
#endif

#endif
