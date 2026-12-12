// Parsifal by Toni Uusitalo, public domain. Reconstructed from the PS2 binary.
// The read-only TSaxParser binding is C++ only. The C layouts follow its DWARF types.
#ifndef XMLINTERNAL_H
#define XMLINTERNAL_H

void* StdMalloc(unsigned int size);
void* StdRealloc(void* ptr, unsigned int size);
void StdFree(void* ptr);

typedef struct tagXMLVECTOR
{
	int length;
	int capacity;
	int capacityIncrement;
	int itemSize;
	unsigned char* array;
} XMLVECTOR;

typedef struct tagXMLSTRINGBUF
{
	int capacity;
	int blocksize;
	int len;
	int useStatic;
	char* str;
	char storage[128];
} XMLSTRINGBUF;

#define ROUND_CAPACITY(n, block) (!(n) ? (block) : ((n) % (block) ? (block) * ((n) / (block) + 1) : (n)))

XMLVECTOR* XMLVector_Create(XMLVECTOR** vector, int capacity, int itemSize);
void XMLVector_Free(XMLVECTOR* vector);
int XMLVector_Resize(XMLVECTOR* vector, int length);
void* XMLVector_Get(XMLVECTOR* vector, int index);
void* XMLVector_Append(XMLVECTOR* vector, const void* item);
int XMLVector_Remove(XMLVECTOR* vector, int index);

char* StdStrDup(const char* str);

typedef struct tagXMLHTABLEBUCKET
{
	char* key;
	void* data;
	struct tagXMLHTABLEBUCKET* next;
} XMLHTABLEBUCKET;

typedef struct tagXMLHTABLE
{
	unsigned int size;
	XMLHTABLEBUCKET** table;
	void* userdata;
} XMLHTABLE;

typedef int (*XMLHTABLEPROC)(char*, void*, void*);
XMLHTABLE* XMLHTable_Create(XMLHTABLE* table, unsigned int size);
void* XMLHTable_Insert(XMLHTABLE* table, const char* key, void* data);
void* XMLHTable_Lookup(XMLHTABLE* table, const char* key);
void* XMLHTable_Remove(XMLHTABLE* table, const char* key);
int XMLHTable_Destroy(XMLHTABLE* table, XMLHTABLEPROC proc, int freeTable);
int XMLHTable_Enumerate(XMLHTABLE* table, XMLHTABLEPROC proc);

char* XMLStringbuf_Append(XMLSTRINGBUF* buf, const char* src, int len);
char* XMLStringbuf_AppendCh(XMLSTRINGBUF* buf, char ch);
char* XMLStringbuf_Init(XMLSTRINGBUF* buf, int blocksize, int capacity);
void XMLStringbuf_Free(XMLSTRINGBUF* buf);
int XMLStringbuf_SetLength(XMLSTRINGBUF* buf, int len);
char* XMLStringbuf_ToString(XMLSTRINGBUF* buf);

typedef struct tagBUFFEREDISTREAM BUFFEREDISTREAM;
typedef int (*XMLINPUTSRC)(unsigned char*, int, int*, void*);
typedef int (*XMLENCODER)(BUFFEREDISTREAM*, unsigned char*, int*);

struct tagBUFFEREDISTREAM
{
	unsigned char* buf;
	unsigned char* ubuf;
	int bufsize;
	int maxbufsize;
	int blocksize;
	int bytesavail;
	int pos;
	int eof;
	int err;
	int usererr;
	void* userdata;
	void* inputData;
	XMLINPUTSRC inputsrc;
	XMLENCODER encode;
};

enum
{
	BIS_MEMORY = -40,
	BIS_LIMIT,
	BIS_POSITION,
	BIS_ENCODING,
	BIS_USER,
	BIS_EOF = -1
};

#define RESIZE_BUFFER(r, n, capacity) \
	if (!(r)->buf) \
	{ \
		(r)->bytesavail = 0; \
		if (((r)->buf = StdMalloc((r)->blocksize)) != 0) \
			(r)->bufsize = (r)->blocksize; \
		else \
			return BIS_MEMORY; \
	} \
	else \
	{ \
		if ((r)->bufsize != ((capacity) = ROUND_CAPACITY(n, (r)->blocksize))) \
		{ \
			if ((capacity) > (r)->maxbufsize) \
				return BIS_LIMIT; \
			if (((r)->buf = StdRealloc((r)->buf, (capacity))) != 0) \
				(r)->bufsize = (capacity); \
			else \
			{ \
				(r)->bytesavail = 0; \
				return BIS_MEMORY; \
			} \
		} \
	}

int BufferedIStream_EncodeBuffer(BUFFEREDISTREAM* r, int offset);
int BufferedIStream_Peek(BUFFEREDISTREAM* r, const unsigned char* text, int len, int offset);
int BufferedIStream_ResetBuf(BUFFEREDISTREAM* r, int count);
BUFFEREDISTREAM* BufferedIStream_Init(BUFFEREDISTREAM* r, int blocksize);
void BufferedIStream_Free(BUFFEREDISTREAM* r);

typedef struct tagXMLSTRINGBUF tagXMLSTRINGBUF;
typedef struct tagXMLRUNTIMEATT
{
	char* qname;
	char* value;
	char* uri;
	char* localName;
	char* prefix;
	tagXMLSTRINGBUF nameBuf;
	tagXMLSTRINGBUF valBuf;
} XMLRUNTIMEATT;

typedef struct tagXMLPARSERRUNTIME
{
	XMLHTABLE* nsScope;
	XMLHTABLE* namedAtts;
	XMLHTABLE* entitiesTable;
	XMLVECTOR* atts;
	XMLVECTOR* tagstack;
	XMLVECTOR* entities;
	BUFFEREDISTREAM* refReader;
	char* doctypeName;
	XMLSTRINGBUF charsBuf;
} XMLPARSERRUNTIME;

typedef struct tagXMLPARSER XMLPARSER;
typedef struct tagBUFFEREDISTREAM tagBUFFEREDISTREAM;
typedef struct tagXMLPARSERRUNTIME tagXMLPARSERRUNTIME;
typedef struct tagXMLVECTOR tagXMLVECTOR;
typedef struct tagXMLPARSER tagXMLPARSER;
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
	// The debug types omit these callback signatures. Keep the TSaxParser declarations.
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

// Internal names inferred from the reader callbacks.
typedef struct
{
	XMLPARSER* parser;
	void* entity;
	int line;
	int column;
	int suppressPosition;
	int utf8Capacity;
	int depth;
} ReaderData;

#define READER_DATA(r) ((ReaderData*)(r)->userdata)
extern const signed char illByte[32];
#define ILLEGAL_BYTE(c) (illByte[(c) >> 3] & (1 << ((c) & 7)))
#define XML_ILLEGAL_CHAR 21

int Latin1ToUtf8(BUFFEREDISTREAM* r, unsigned char* src, int* count);
int Utf8Validator(BUFFEREDISTREAM* r, unsigned char* src, int* count);
XMLPARSER* XMLParser_Create(XMLPARSER** parser);
void XMLParser_Free(XMLPARSER* parser);
int XMLParser_Parse(XMLPARSER* parser, XMLINPUTSRC input, void* data, const char* encoding);

#endif
