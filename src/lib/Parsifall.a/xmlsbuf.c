// compiler: mwcps2-3.0.1b87-031208
// This compiler family emits the archive's block order and integer divide timing.
// Parsifal by Toni Uusitalo. Reconstructed expandable strings.
// The byte loads in Append and ToString are signed.
// flags: -char signed -O4,p
#include "xmlinternal.h"
#include <string.h>

#define STATIC_CAPACITY 128

#define ENSURE_SPACE(buf, n) \
	if ((buf)->useStatic) \
	{ \
		if ((buf)->len + (n) > STATIC_CAPACITY) \
		{ \
			(buf)->useStatic = 0; \
			(buf)->capacity = ROUND_CAPACITY((buf)->len + (n), (buf)->blocksize); \
			(buf)->str = StdMalloc((buf)->capacity); \
			if (!(buf)->str) \
				return 0; \
			memcpy((buf)->str, (buf)->storage, (buf)->len); \
		} \
	} \
	else if ((buf)->len + (n) > (buf)->capacity) \
	{ \
		(buf)->capacity = ROUND_CAPACITY((buf)->len + (n), (buf)->blocksize); \
		(buf)->str = StdRealloc((buf)->str, (buf)->capacity); \
		if (!(buf)->str) \
			return 0; \
	}

char* XMLStringbuf_Append(XMLSTRINGBUF* buf, const char* src, int len)
{
	char* dest;
	ENSURE_SPACE(buf, len);
	dest = buf->str + buf->len;
	buf->len += len;
	while (len--)
		*dest++ = *src++;
	return buf->str;
}

char* XMLStringbuf_AppendCh(XMLSTRINGBUF* buf, char ch)
{
	ENSURE_SPACE(buf, 1);
	buf->str[buf->len] = ch;
	buf->len++;
	return buf->str;
}

char* XMLStringbuf_Init(XMLSTRINGBUF* buf, int blocksize, int capacity)
{
	buf->len = 0;
	buf->blocksize = blocksize;
	if (capacity <= STATIC_CAPACITY)
	{
		buf->capacity = 0;
		buf->useStatic = 1;
		buf->str = buf->storage;
		return buf->str;
	}
	else
	{
		buf->useStatic = 0;
		buf->capacity = capacity;
		buf->str = StdMalloc(buf->capacity);
	}
	return buf->str;
}

void XMLStringbuf_Free(XMLSTRINGBUF* buf)
{
	buf->capacity = 0;
	buf->len = 0;
	if (!buf->useStatic)
	{
		if (buf->str)
			StdFree(buf->str);
		buf->str = 0;
	}
}

int XMLStringbuf_SetLength(XMLSTRINGBUF* buf, int len)
{
	if (buf->useStatic)
	{
		if (len > STATIC_CAPACITY)
			return 0;
		buf->len = len;
	}
	else if (buf->str && len != buf->len)
	{
		int capacity;
		buf->len = len;
		capacity = len ? ROUND_CAPACITY(len, buf->blocksize) : buf->blocksize;
		if (capacity != buf->capacity)
		{
			buf->capacity = capacity;
			buf->str = StdRealloc(buf->str, buf->capacity);
			return buf->str ? -1 : 0;
		}
	}
	return -1;
}

char* XMLStringbuf_ToString(XMLSTRINGBUF* buf)
{
	ENSURE_SPACE(buf, 1);
	if (buf->str[buf->len])
		buf->str[buf->len] = 0;
	return buf->str;
}
