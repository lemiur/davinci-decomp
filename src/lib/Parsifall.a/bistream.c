// compiler: mwcps2-3.0.1b87-031208
// This compiler family emits the archive's block order and integer divide timing.
// flags: -O4,p
// Parsifal by Toni Uusitalo. Reconstructed buffered input and encoding.
#include "xmlinternal.h"
#include <string.h>

// An encoder returning zero validated the input in place.
#define ENCODE(r, start, count) \
	{ \
		int encoded = (r)->encode((r), (r)->buf + (start), &(count)); \
		if (!encoded) \
			(r)->bytesavail += (count); \
		else \
		{ \
			if (encoded < 0 || !(r)->ubuf) \
				return (r)->err = encoded; \
			if (encoded > (count)) \
			{ \
				int capacity; \
				RESIZE_BUFFER(r, (r)->bytesavail + encoded, capacity); \
			} \
			memcpy((r)->buf + (start), (r)->ubuf, encoded); \
			(r)->bytesavail += encoded; \
		} \
	}

int BufferedIStream_EncodeBuffer(BUFFEREDISTREAM* r, int offset)
{
	int count;
	if (r->encode && offset <= r->bytesavail && offset >= 0)
	{
		count = r->bytesavail - offset;
		if (count)
		{
			r->bytesavail -= count;
			ENCODE(r, offset, count);
		}
		return 0;
	}
	return BIS_ENCODING;
}

int BufferedIStream_Peek(BUFFEREDISTREAM* r, const unsigned char* text, int len, int offset)
{
	int pos;
	if (r->pos < 0)
		return r->pos;
	pos = r->pos + offset;
	if (pos < 0)
		return r->err = BIS_POSITION;
	if (!r->buf || pos + len > r->bytesavail)
	{
		int capacity, count;
		RESIZE_BUFFER(r, pos + len, capacity);
		r->eof = r->inputsrc(r->buf + r->bytesavail, r->bufsize - r->bytesavail, &count, r->inputData);
		if (count)
		{
			if (r->encode)
			{
				ENCODE(r, r->bytesavail, count);
			}
			else
				r->bytesavail += count;
		}
		if (pos + len > r->bytesavail)
			return BIS_EOF;
	}
	return text ? ((len == 1 ? r->buf[pos] != *text : memcmp(r->buf + pos, text, len)) ? -1 : 0) : 0;
}

int BufferedIStream_ResetBuf(BUFFEREDISTREAM* r, int count) // NONMATCHING: resize failure branch and return blocks differ
{
	int capacity;
	if (!count)
		return 0;
	if (count > r->bytesavail)
		return BIS_POSITION;
	r->pos = 0;
	r->bytesavail -= count;
	memmove(r->buf, r->buf + count, r->bytesavail);
	RESIZE_BUFFER(r, r->bytesavail, capacity);
	return 0;
}

BUFFEREDISTREAM* BufferedIStream_Init(BUFFEREDISTREAM* r, int blocksize)
{
	r->buf = r->ubuf = 0;
	r->bufsize = r->bytesavail = r->pos = r->eof = 0;
	r->err = r->usererr = 0;
	r->inputData = 0;
	r->inputsrc = 0;
	r->encode = 0;
	r->blocksize = blocksize;
	r->maxbufsize = 0x7fffffff;
	return r;
}

void BufferedIStream_Free(BUFFEREDISTREAM* r)
{
	if (r->buf)
	{
		StdFree(r->buf);
		r->buf = 0;
	}
	if (r->ubuf)
	{
		StdFree(r->ubuf);
		r->ubuf = 0;
	}
}
