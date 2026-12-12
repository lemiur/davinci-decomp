// compiler: mwcps2-3.0.1b87-031208
// This compiler family emits the archive's block order and integer divide timing.
// flags: -O4,p -char signed
// Parsifal by Toni Uusitalo. Reconstructed input encoders.
#include "xmlinternal.h"

#define UTF8_BLOCK 16
#define UTF8_SLACK 256
#define UTF8_CONTINUATION 0x80
#define UTF8_PAYLOAD 0x3f
#define UTF8_LEAD 0xc0

#define ILLEGAL_CHARACTER(r, ch) \
	{ \
		(r)->usererr = XML_ILLEGAL_CHAR; \
		READER_DATA(r)->parser->ErrorCode = (ch); \
		return BIS_USER; \
	}

static inline unsigned char* ResizeOutput(BUFFEREDISTREAM* r, int size)
{
	READER_DATA(r)->utf8Capacity = size;
	r->ubuf = StdRealloc(r->ubuf, READER_DATA(r)->utf8Capacity);
	return r->ubuf;
}

#define GROW_OUTPUT(r, dest, used, n) \
	if (READER_DATA(r)->utf8Capacity < (used) + (n)) \
	{ \
		(dest) = ResizeOutput(r, READER_DATA(r)->utf8Capacity + UTF8_BLOCK); \
		if (!(dest)) \
			return BIS_MEMORY; \
		(dest) += (used); \
	}

int Latin1ToUtf8(BUFFEREDISTREAM* r, unsigned char* src, int* count) // NONMATCHING: output pointer reload and failure branch after buffer growth differ
{
	unsigned char* dest;
	int i, len, converted;
	len = 0;
	converted = 0;
	if (READER_DATA(r)->utf8Capacity < *count || READER_DATA(r)->utf8Capacity - *count > UTF8_SLACK)
	{
		if (!ResizeOutput(r, ROUND_CAPACITY(*count, UTF8_BLOCK)))
			return BIS_MEMORY;
	}
	dest = r->ubuf;
	for (i = 0; i < *count; i++, src++)
	{
		if (*src & UTF8_CONTINUATION)
		{
			if (!converted)
				converted = 1;
			GROW_OUTPUT(r, dest, len, 2);
			dest[0] = UTF8_LEAD | (*src >> 6);
			dest[1] = UTF8_CONTINUATION | (*src & UTF8_PAYLOAD);
			dest += 2;
			len += 2;
		}
		else
		{
			if (ILLEGAL_BYTE(*src))
				ILLEGAL_CHARACTER(r, *src);
			GROW_OUTPUT(r, dest, len, 1);
			*dest++ = *src;
			len++;
		}
	}
	return converted ? len : 0;
}

int Utf8Validator(BUFFEREDISTREAM* r, unsigned char* src, int* count) // NONMATCHING: continuation loop and short input refill branches differ
{
	int ch, extra, minimum, j;
	int i = 0;
	int read = 0;
	while (i < *count)
	{
		ch = *src;
		if (!(ch & UTF8_CONTINUATION))
		{
			if (ILLEGAL_BYTE(ch))
				ILLEGAL_CHARACTER(r, *src);
			src++;
			i++;
			continue;
		}
		if (ch < UTF8_LEAD || ch >= 0xfe)
			return BIS_ENCODING;
		if (ch < 0xe0)
		{
			ch &= 0x1f;
			extra = 1;
			minimum = 0x80;
		}
		else if (ch < 0xf0)
		{
			ch &= 0xf;
			extra = 2;
			minimum = 0x800;
		}
		else if (ch < 0xf8)
		{
			ch &= 7;
			extra = 3;
			minimum = 0x10000;
		}
		else if (ch < 0xfc)
		{
			ch &= 3;
			extra = 4;
			minimum = 0x200000;
		}
		else
		{
			ch &= 1;
			extra = 5;
			minimum = 0x4000000;
		}
		if (i + extra + 1 > *count)
		{
			int missing = i + extra - *count + 1;
			RESIZE_BUFFER(r, missing + (r->bytesavail + *count), read);
			r->eof = r->inputsrc(r->buf + r->bytesavail + *count, missing, &read, r->inputData);
			if (read != missing)
				return BIS_ENCODING;
			*count += read;
			src = r->buf + r->bytesavail + i;
			read = 1;
		}
		src++;
		i++;
		for (j = 0; j < extra; j++, i++, src++)
		{
			if ((*src & UTF8_LEAD) != UTF8_CONTINUATION)
				return BIS_ENCODING;
			ch = (ch << 6) + (*src & UTF8_PAYLOAD);
		}
		if (ch < minimum)
			return BIS_ENCODING;
		if (extra == 2 && ((ch >= 0xd800 && ch < 0xe000) || ch == 0xfffe || ch == 0xffff))
			ILLEGAL_CHARACTER(r, ch);
		if (read)
			return 0;
	}
	return 0;
}
