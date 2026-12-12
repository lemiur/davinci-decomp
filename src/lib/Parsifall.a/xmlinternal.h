// Parsifal by Toni Uusitalo, public domain. Reconstructed from the PS2 binary.
// Parsifal's internal declarations. parsifal.h holds the public types the TSaxParser binding shares.
#ifndef XMLINTERNAL_H
#define XMLINTERNAL_H

void* StdMalloc(unsigned int size);
void* StdRealloc(void* ptr, unsigned int size);
void StdFree(void* ptr);

#include "parsifal.h"

#define ROUND_CAPACITY(n, block) (!(n) ? (block) : ((n) % (block) ? (block) * ((n) / (block) + 1) : (n)))

XMLVECTOR* XMLVector_Create(XMLVECTOR** vector, int capacity, int itemSize);
void XMLVector_Free(XMLVECTOR* vector);
int XMLVector_Resize(XMLVECTOR* vector, int length);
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

#endif
