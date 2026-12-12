// compiler: mwcps2-3.0.1b87-031208
// This compiler family emits the archive's block order and integer divide timing.
// flags: -O4,p -char signed -inline auto,level=2
// Parsifal by Toni Uusitalo, public domain. Reconstructed from the PS2 binary.
#include "xmlinternal.h"
#include <string.h>

typedef struct
{
	char* qname;
	char* uri;
	char* localName;
	char* prefix;
	XMLHTABLE* scope;
	XMLHTABLE* previous;
	XMLSTRINGBUF nameBuf;
} XMLTag;

enum
{
	XML_MEMORY = 1,
	XML_IO = 2,
	XML_INVALID = 3,
	XML_NAME = 4,
	XML_UNEXPECTED_END = 5,
	XML_SPACE = 7,
	XML_MISSING_SPACE = 8,
	XML_UNCLOSED = 9,
	XML_MISMATCH = 10,
	XML_EXPECTED = 11,
	XML_MULTIPLE_ROOTS = 12,
	XML_OUTSIDE = 13,
	XML_PREFIX = 14,
	XML_ENCODING = 16,
	XML_UNSUPPORTED = 17,
	XML_DECLARATION = 18,
	XML_ABORT = 20
};

#define XML_NAMESPACES 0x01
#define POSITION(p) READER_DATA((p)->reader)
#define INPUT(p) ((char*)(p)->reader->buf)
#define CURRENT(p) ((char*)(p)->reader->buf + (p)->reader->pos)
#define IN_SET(bits, c) ((bits)[(c) >> 3] & (1 << ((c) & 7)))
#define SPACE(c) IN_SET(whitespace, c)
#define ADVANCE(p, n) \
	(p)->reader->pos += (n); \
	if (!POSITION(p)->suppressPosition) \
		POSITION(p)->column += (n)

#define BACKUP(p, n) \
	if (n) \
		(p)->reader->pos -= (n); \
	if (!POSITION(p)->suppressPosition) \
		POSITION(p)->column -= (n)

#define REWIND_CHAR(p, n) \
	(p)->reader->pos -= (n); \
	if (!POSITION(p)->suppressPosition) \
		POSITION(p)->column -= (n)

#define UNREAD(p, n) \
	REWIND_CHAR(p, n); \
	if (POSITION(p)->column < 0) \
		POSITION(p)->column = 0

char EmptyStr[1];

const signed char nameStartAscii[32] =
{
	0, 0, 0, 0, 0, 0, 0, 4, -2, -1, -1, -121, -2, -1, -1, 7,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

const signed char nameAscii[32] =
{
	0, 0, 0, 0, 0, 96, -1, 7, -2, -1, -1, -121, -2, -1, -1, 7,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

const signed char whitespace[32] =
{
	0, 38, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

const signed char illByte[32] =
{
	-1, -39, -1, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

const unsigned int namingBitmap[320] =
{
	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
	0x00000000, 0x04000000, 0x87fffffe, 0x07fffffe, 0x00000000, 0x00000000, 0xff7fffff, 0xff7fffff,
	0xffffffff, 0x7ff3ffff, 0xfffffdfe, 0x7fffffff, 0xffffffff, 0xffffffff, 0xffffe00f, 0xfc31ffff,
	0x00ffffff, 0x00000000, 0xffff0000, 0xffffffff, 0xffffffff, 0xf80001ff, 0x00000003, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xffffd740, 0xfffffffb, 0x547f7fff, 0x000ffffd,
	0xffffdffe, 0xffffffff, 0xdffeffff, 0xffffffff, 0xffff0003, 0xffffffff, 0xffff199f, 0x033fcfff,
	0x00000000, 0xfffe0000, 0x027fffff, 0xfffffffe, 0x0000007f, 0x00000000, 0xffff0000, 0x000707ff,
	0x00000000, 0x07fffffe, 0x000007fe, 0xfffe0000, 0xffffffff, 0x7cffffff, 0x002f7fff, 0x00000060,
	0xffffffe0, 0x23ffffff, 0xff000000, 0x00000003, 0xfff99fe0, 0x03c5fdff, 0xb0000000, 0x00030003,
	0xfff987e0, 0x036dfdff, 0x5e000000, 0x001c0000, 0xfffbafe0, 0x23edfdff, 0x00000000, 0x00000001,
	0xfff99fe0, 0x23cdfdff, 0xb0000000, 0x00000003, 0xd63dc7e0, 0x03bfc718, 0x00000000, 0x00000000,
	0xfffddfe0, 0x03effdff, 0x00000000, 0x00000003, 0xfffddfe0, 0x03effdff, 0x40000000, 0x00000003,
	0xfffddfe0, 0x03fffdff, 0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	0xfffffffe, 0x000d7fff, 0x0000003f, 0x00000000, 0xfef02596, 0x200d6cae, 0x0000001f, 0x00000000,
	0x00000000, 0x00000000, 0xfffffeff, 0x000003ff, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xffffffff, 0xffff003f, 0x007fffff,
	0x0007daed, 0x50000000, 0x82315001, 0x002c62ab, 0x40000000, 0xf580c900, 0x00000007, 0x02010800,
	0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0x0fffffff, 0xffffffff, 0xffffffff, 0x03ffffff,
	0x3f3fffff, 0xffffffff, 0xaaff3f3f, 0x3fffffff, 0xffffffff, 0x5fdfffff, 0x0fcf1fdc, 0x1fdc1fff,
	0x00000000, 0x00004c40, 0x00000000, 0x00000000, 0x00000007, 0x00000000, 0x00000000, 0x00000000,
	0x00000080, 0x000003fe, 0xfffffffe, 0xffffffff, 0x001fffff, 0xfffffffe, 0xffffffff, 0x07ffffff,
	0xffffffe0, 0x00001fff, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0x0000003f, 0x00000000, 0x00000000,
	0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0x0000000f, 0x00000000, 0x00000000,
	0x00000000, 0x07ff6000, 0x87fffffe, 0x07fffffe, 0x00000000, 0x00800000, 0xff7fffff, 0xff7fffff,
	0x00ffffff, 0x00000000, 0xffff0000, 0xffffffff, 0xffffffff, 0xf80001ff, 0x00030003, 0x00000000,
	0xffffffff, 0xffffffff, 0x0000003f, 0x00000003, 0xffffd7c0, 0xfffffffb, 0x547f7fff, 0x000ffffd,
	0xffffdffe, 0xffffffff, 0xdffeffff, 0xffffffff, 0xffff007b, 0xffffffff, 0xffff199f, 0x033fcfff,
	0x00000000, 0xfffe0000, 0x027fffff, 0xfffffffe, 0xfffe007f, 0xbbfffffb, 0xffff0016, 0x000707ff,
	0x00000000, 0x07fffffe, 0x0007ffff, 0xffff03ff, 0xffffffff, 0x7cffffff, 0xffef7fff, 0x03ff3dff,
	0xffffffee, 0xf3ffffff, 0xff1e3fff, 0x0000ffcf, 0xfff99fee, 0xd3c5fdff, 0xb080399f, 0x0003ffcf,
	0xfff987e4, 0xd36dfdff, 0x5e003987, 0x001fffc0, 0xfffbafee, 0xf3edfdff, 0x00003bbf, 0x0000ffc1,
	0xfff99fee, 0xf3cdfdff, 0xb0c0398f, 0x0000ffc3, 0xd63dc7ec, 0xc3bfc718, 0x00803dc7, 0x0000ff80,
	0xfffddfee, 0xc3effdff, 0x00603ddf, 0x0000ffc3, 0xfffddfec, 0xc3effdff, 0x40603ddf, 0x0000ffc3,
	0xfffddfec, 0xc3fffdff, 0x00803dcf, 0x0000ffc3, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
	0xfffffffe, 0x07ff7fff, 0x03ff7fff, 0x00000000, 0xfef02596, 0x3bff6cae, 0x03ff3f5f, 0x00000000,
	0x03000000, 0xc2a003ff, 0xfffffeff, 0xfffe03ff, 0xfebf0fdf, 0x02fe3fff, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x1fff0000, 0x00000002,
	0x000000a0, 0x003efffe, 0xfffffffe, 0xffffffff, 0x661fffff, 0xfffffffe, 0xffffffff, 0x77ffffff
};

const unsigned char nmstrtPages[256] =
{
	2, 3, 4, 5, 6, 7, 8, 0, 0, 9, 10, 11, 12, 13, 14, 15,
	16, 17, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 18, 19,
	0, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	21, 22, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 23,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 24, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

const unsigned char namePages[256] =
{
	25, 3, 26, 27, 28, 29, 30, 0, 0, 31, 32, 33, 34, 35, 36, 37,
	16, 17, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 18, 19,
	38, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	39, 22, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 23,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 24, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

// This build reports the same text for every parser error.
static int Err(XMLPARSER* p, int code, ...) // QUIRK: the PS2 handler ignores the code and formatting arguments.
{
	strcpy(p->ErrorString, "Parsifal error!\n");
	return 0;
}

static inline void ReportStreamError(XMLPARSER* p, int result)
{
	switch (result)
	{
	case BIS_MEMORY:
		Err(p, XML_MEMORY);
		break;
	case BIS_ENCODING:
		Err(p, XML_ENCODING);
		break;
	case BIS_USER:
		Err(p, XML_ILLEGAL_CHAR, p->ErrorCode);
		break;
	default:
		Err(p, XML_IO, result);
		break;
	}
}

static inline int StreamError(XMLPARSER* p, int result)
{
	if (result < -2)
	{
		ReportStreamError(p, result);
		return 1;
	}
	return 0;
}

// QUIRK: the reset expression runs again to obtain the error code.
#define RESET_ERROR(p, n) (BufferedIStream_ResetBuf((p)->reader, (n)) < -2 && \
	StreamError((p), BufferedIStream_ResetBuf((p)->reader, (n))))

typedef struct
{
	const char* name;
	char value;
	int length;
} StandardEntity;

const StandardEntity stdEntities[] =
{
	{ "gt", '>', 2 },
	{ "lt", '<', 2 },
	{ "amp", '&', 3 },
	{ "apos", '\'', 4 },
	{ "quot", '"', 4 },
	{ 0, 0, 0 }
};

static char* ReadCh(XMLPARSER* p, int* len);
static int ParseNameTok(XMLPARSER* p, int* length, int* prefix, const char* ends, int* count);

#define DIGIT(c) ((c) >= '0' && (c) <= '9')
#define UPPER_HEX(c) ((c) >= 'A' && (c) <= 'F')
#define LOWER_HEX(c) ((c) >= 'a' && (c) <= 'f')
#define CONTINUATION(c) (0x80 | ((c) & 0x3f))

static int ParseCharRef(XMLPARSER* p, char* dest) // NONMATCHING: digit accumulation and UTF-8 emission branches differ
{
	int len, base;
	int digits = 0;
	unsigned int value = 0;
	char* ch = ReadCh(p, &len);
	if (!ch)
		goto invalid;
	if (*ch == 'x')
		base = 16;
	else
	{
		REWIND_CHAR(p, len);
		base = 10;
	}
	while ((ch = ReadCh(p, &len)) != 0)
	{
		if (len != 1)
			goto invalid;
		if (*ch == ';')
		{
			if (!digits)
				goto invalid;
			break;
		}
		if (!DIGIT(*ch) && (base != 16 || (!UPPER_HEX(*ch) && !LOWER_HEX(*ch))))
			goto invalid;
		digits++;
	}
	if (!ch)
		return Err(p, XML_EXPECTED, ";");
	ch = CURRENT(p) - (digits + 1);
	while (digits--)
	{
		char c = *ch++;
		if (DIGIT(c))
			value = (c - '0') + value * base;
		else if (UPPER_HEX(c))
			value = (c - 'A') + 10 + value * base;
		else
			value = (c - 'a') + 10 + value * base;
	}
	if (value < 0x80)
	{
		if (ILLEGAL_BYTE(value))
			return Err(p, XML_ILLEGAL_CHAR, value);
		dest[0] = value;
		return 1;
	}
	if (value < 0x800)
	{
		if ((value >= 0xd800 && value < 0xe000) || value == 0xfffe || value == 0xffff) // BUG: the surrogate check is in the two-byte branch.
			return Err(p, XML_ILLEGAL_CHAR, value);
		dest[0] = 0xc0 | (value >> 6);
		dest[1] = CONTINUATION(value);
		return 2;
	}
	if (value < 0x10000)
	{
		dest[0] = 0xe0 | (value >> 12);
		dest[1] = CONTINUATION(value >> 6);
		dest[2] = CONTINUATION(value);
		return 3;
	}
	if (value < 0x110000)
	{
		dest[0] = 0xf0 | (value >> 18);
		dest[1] = CONTINUATION(value >> 12);
		dest[2] = CONTINUATION(value >> 6);
		dest[3] = CONTINUATION(value);
		return 4;
	}
	return Err(p, XML_ILLEGAL_CHAR, value);

invalid:
	if (!p->ErrorCode)
	{
		int back = len ? len : 1;
		UNREAD(p, back);
		Err(p, XML_INVALID);
	}
	return 0;
}

static int ParseEntityRef(XMLPARSER* p, XMLSTRINGBUF* buf, XMLRUNTIMEATT* attribute, int mode) // NONMATCHING: entity dispatch and buffer append blocks differ
{
	int len, start, length, count;
	char encoded[4];
	char* ch = ReadCh(p, &len);
	const StandardEntity* entity;
	if (!ch)
	{
		if (!p->ErrorCode)
		{
			UNREAD(p, 1);
			Err(p, XML_INVALID);
		}
		return 0;
	}
	if (*ch == '#')
	{
		start = p->reader->pos - 2;
		length = ParseCharRef(p, encoded);
		if (!length)
			return 0;
		if (mode == 1 && length == 1 && (*encoded == '\n' || *encoded == '\r'))
		{
			if (!XMLStringbuf_Append(buf, INPUT(p) + start, p->reader->pos - start))
				return Err(p, XML_MEMORY);
		}
		else if (!XMLStringbuf_Append(buf, encoded, length))
			return Err(p, XML_MEMORY);
		return p->ErrorCode == 0;
	}
	count = 1;
	REWIND_CHAR(p, len);
	start = ParseNameTok(p, &length, 0, ";", &count);
	if (start == -1)
		return 0;
	if (!count)
	{
		UNREAD(p, 1);
		return Err(p, XML_SPACE);
	}
	if (mode == 1)
		return XMLStringbuf_Append(buf, INPUT(p) + (start - 1), length + 2) ? 1 : Err(p, XML_MEMORY);
	INPUT(p)[length + start] = 0;
	ch = start ? INPUT(p) + start : INPUT(p);
	if (length < 5)
	{
		for (entity = stdEntities; entity->name; entity++)
		{
			if (length == entity->length && !memcmp(ch, entity->name, length))
				return XMLStringbuf_AppendCh(buf, entity->value) ? 1 : Err(p, XML_MEMORY);
		}
	}
	ch = INPUT(p) + (start - 1);
	ch[length + 1] = ';';
	return XMLStringbuf_Append(buf, ch, length + 2) ? 1 : Err(p, XML_MEMORY);
}

#define CHARS(p) ((p)->prt->charsBuf)
#define STACK(p) ((p)->prt->tagstack)

static int ParseContent(XMLPARSER* p) // NONMATCHING: text scan and reference handling loop differs
{
	int retained = 0;
	int lineStart = 0;
	int spaces = 1;
	int len;
	char* ch;
	while ((ch = ReadCh(p, &len)) != 0)
	{
		if (len == 1)
		{
			if (*ch == '\n')
				lineStart = p->reader->pos;
			else if (*ch == '<')
			{
				if (lineStart)
					retained = p->reader->pos - lineStart;
				else if (p->reader->pos > 4096)
				{
					lineStart = p->reader->pos - 1;
					retained = 1;
				}
				break;
			}
			else
			{
				if (spaces && !SPACE(*ch))
				{
					spaces = 0;
					if (!STACK(p)->length)
					{
						UNREAD(p, 1);
						return Err(p, XML_OUTSIDE);
					}
				}
				if (*ch == '&')
				{
					if (!ParseEntityRef(p, &CHARS(p), 0, 2))
						return 0;
					continue;
				}
				if (*ch == '>' && CHARS(p).len >= 2 && ch[-2] == ']' && ch[-1] == ']')
				{
					UNREAD(p, 3);
					return Err(p, XML_INVALID);
				}
			}
		}
		else if (spaces)
		{
			spaces = 0;
			if (!STACK(p)->length)
			{
				UNREAD(p, len);
				return Err(p, XML_OUTSIDE);
			}
		}
		if (!XMLStringbuf_Append(&CHARS(p), ch, len))
			return Err(p, XML_MEMORY);
	}
	if (p->ErrorCode)
		return 0;
	if (CHARS(p).len)
	{
		if (spaces)
		{
			if (p->ignorableWhitespaceHandler && STACK(p)->length &&
				p->ignorableWhitespaceHandler(p->UserData, CHARS(p).str, CHARS(p).len) == 1)
				return Err(p, XML_ABORT);
		}
		else if (p->charactersHandler && p->charactersHandler(p->UserData, CHARS(p).str, CHARS(p).len) == 1)
			return Err(p, XML_ABORT);
		if (!XMLStringbuf_SetLength(&CHARS(p), 0))
			return Err(p, XML_MEMORY);
	}
	if (retained)
	{
		if (RESET_ERROR(p, lineStart))
			return 0;
		p->reader->pos += retained;
	}
	return ch != 0;
}

static inline int SkipSpace(XMLPARSER* p, const char* expected)
{
	int len, spaces = 0;
	char* ch;
	while ((ch = ReadCh(p, &len)) != 0)
	{
		if (len != 1 || !SPACE(*ch))
		{
			BACKUP(p, len);
			break;
		}
		spaces++;
	}
	if (!ch)
	{
		if (expected && !p->ErrorCode)
			Err(p, XML_EXPECTED, expected);
		return -1;
	}
	return spaces;
}

static char* ParseString(XMLPARSER* p, XMLSTRINGBUF* buf, XMLRUNTIMEATT* attribute, int normalize, int mode) // NONMATCHING: entity expansion and normalization branches differ
{
	int len;
	int start = buf->len;
	char quote;
	char* ch;
	if (SkipSpace(p, "String") == -1)
		return 0;
	quote = *CURRENT(p);
	if (quote == '"' || quote == '\'')
	{
		ADVANCE(p, 1);
		while ((ch = ReadCh(p, &len)) != 0)
		{
			if (len == 1)
			{
				if (normalize && SPACE(*ch))
				{
					if (buf->len == start)
						continue;
					if (!XMLStringbuf_AppendCh(buf, ' '))
						{
							Err(p, XML_MEMORY);
							return 0;
						}
					ch = ReadCh(p, &len);
					while (ch && len == 1 && SPACE(*ch))
						ch = ReadCh(p, &len);
					if (!ch)
						break;
					if (len != 1)
					{
						if (!XMLStringbuf_Append(buf, ch, len))
							{
								Err(p, XML_MEMORY);
								return 0;
							}
						continue;
					}
				}
				if (*ch == quote)
				{
					if (normalize && buf->len && buf->str[buf->len - 1] == ' ')
						buf->len--;
					if (!XMLStringbuf_ToString(buf))
						{
							Err(p, XML_MEMORY);
							return 0;
						}
					return buf->str;
				}
				if (mode && *ch == '&')
				{
					if (!ParseEntityRef(p, buf, attribute, mode))
						return 0;
					continue;
				}
				if (*ch == '<' && attribute)
				{
					UNREAD(p, 1);
					Err(p, XML_INVALID);
					return 0;
				}
			}
			if (!XMLStringbuf_Append(buf, ch, len))
				{
					Err(p, XML_MEMORY);
					return 0;
				}
		}
	}
	if (!p->ErrorCode)
		Err(p, XML_EXPECTED, "String");
	return 0;
}

static char* ReadCh(XMLPARSER* p, int* len)
{
	char* ch;
	int result;
	if (!p->reader->buf || p->reader->pos >= p->reader->bytesavail)
	{
		result = BufferedIStream_Peek(p->reader, 0, 1, 0);
		if (StreamError(p, result) || result)
		{
			*len = 0;
			return 0;
		}
	}
	ch = CURRENT(p);
	// BUG: signed input bytes compare as unsigned, so high bytes select length six.
	if (!(*ch & 0x80))
		*len = 1;
	else if (*ch <= 0xdfU)
		*len = 2;
	else if (*ch <= 0xefU)
		*len = 3;
	else if (*ch <= 0xf7U)
		*len = 4;
	else if (*ch <= 0xfbU)
		*len = 5;
	else
		*len = 6;
	if (*len == 1)
	{
		p->reader->pos++;
		if (*ch == '\r')
		{
			if (!POSITION(p)->suppressPosition)
			{
				POSITION(p)->line++;
				POSITION(p)->column = 0;
			}
			*(p->reader->buf + p->reader->pos - 1) = '\n';
			if (p->reader->pos >= p->reader->bytesavail)
			{
				result = BufferedIStream_Peek(p->reader, 0, 1, 0);
				if (StreamError(p, result))
				{
					*len = 0;
					return 0;
				}
				ch = INPUT(p) + (p->reader->pos - 1);
				if (result)
					return ch;
			}
			if (p->reader->buf[p->reader->pos] == '\n')
				p->reader->pos++;
		}
		else if (*ch == '\n' && !POSITION(p)->suppressPosition)
		{
			POSITION(p)->line++;
			POSITION(p)->column = 0;
		}
		else if (!POSITION(p)->suppressPosition)
			POSITION(p)->column++;
	}
	else
	{
		ADVANCE(p, *len);
	}
	return ch;
}

static int RequireCh(XMLPARSER* p, char expected, int allowSpace)
{
	int len;
	char* ch;
	while ((ch = ReadCh(p, &len)) != 0)
	{
		if (len != 1)
			break;
		if (*ch == expected)
			return 1;
		if (!SPACE(*ch))
			break;
		if (!allowSpace)
		{
			UNREAD(p, 1);
			return Err(p, XML_SPACE);
		}
	}
	if (!p->ErrorCode)
	{
		char text[2];
		text[0] = expected;
		text[1] = 0;
		BACKUP(p, len);
		Err(p, XML_EXPECTED, text);
	}
	return 0;
}

#define FIND_TERMINATOR(ch, choices, count) \
	while (*(count)) \
	{ \
		if ((ch) == (choices)[--*(count)]) \
		{ \
			(*(count))++; \
			break; \
		} \
	}

#define NAME_BIT(page, mid, last) \
	(namingBitmap[((page) << 3) + (((mid) & 3) << 1) + (((last) >> 5) & 1)] & (1 << ((last) & 31)))
#define NAME_TWO(pages, s) NAME_BIT((pages)[((s)[0] >> 2) & 7], (s)[0], (s)[1])
#define NAME_THREE(pages, s) NAME_BIT((pages)[(((s)[0] & 15) << 4) + (((s)[1] >> 2) & 15)], (s)[1], (s)[2])

static int ParseNameTok(XMLPARSER* p, int* length, int* prefix, const char* ends, int* count) // NONMATCHING: name scan and delimiter exit branches differ
{
	int start = p->reader->pos;
	int local = prefix ? 0 : -1;
	int len;
	char* ch;
	*length = 0;
	while ((ch = ReadCh(p, &len)) != 0)
	{
		if (!*length || local == *length)
		{
			if (!(len == 1 ? IN_SET(nameStartAscii, *ch) :
				len == 2 ? NAME_TWO(nmstrtPages, ch) : len == 3 && NAME_THREE(nmstrtPages, ch)))
				break;
		}
		else if (len == 1)
		{
			if (!IN_SET(nameAscii, *ch))
				break;
			if (!local && *ch == ':')
				local = *length + 1;
		}
		else if (!(len == 2 ? NAME_TWO(namePages, ch) : len == 3 && NAME_THREE(namePages, ch)))
			break;
		*length += len;
	}
	if (!ch)
	{
		if (!p->ErrorCode)
		{
			char expected[] = "Name";
			if (*count && *length)
			{
				expected[0] = ends[*count - 1];
				expected[1] = 0;
			}
			Err(p, XML_EXPECTED, expected);
		}
		return -1;
	}
	FIND_TERMINATOR(*ch, ends, count);
	if (*count && !*length)
	{
		Err(p, XML_EXPECTED, "Name");
		return -1;
	}
	if (!*count && !SPACE(*ch))
	{
		UNREAD(p, len);
		Err(p, XML_NAME);
		return -1;
	}
	if (prefix)
		*prefix = local > 0 ? local - 1 : 0;
	return start;
}

static int Require(XMLPARSER* p, const char* text, const char* ends, int* count) // NONMATCHING: first token byte load scheduled at +0x04 instead of +0x34
{
	int consumed = 0;
	const char* start;
	int len;
	char* ch;
	for (start = text; *text; text++)
	{
		ch = ReadCh(p, &len);
		if (!ch)
			goto failed;
		consumed += len;
		if (len > 1)
			goto failed;
		if (*ch != *text)
			break;
	}
	if (!*text && (ch = ReadCh(p, &len)) != 0)
	{
		consumed += len;
		if (len > 1)
			goto failed;
		FIND_TERMINATOR(*ch, ends, count);
		if (!*count && !SPACE(*ch))
			goto failed;
		return 1;
	}
failed:
	BACKUP(p, consumed);
	if (!p->ErrorCode)
		Err(p, XML_EXPECTED, start);
	return 0;
}

static int DestroyUriTableProc(char* key, void* value, void* userdata);
static int ParseAttributes(XMLPARSER* p, XMLTag* tag, int* empty);

static inline void FreeTag(XMLTag* tag)
{
	XMLStringbuf_Free(&tag->nameBuf);
	if (tag->scope)
	{
		XMLHTable_Destroy(tag->scope, DestroyUriTableProc, 1);
		StdFree(tag->scope);
	}
}

static inline void PopTag(XMLPARSER* p, XMLTag* tag)
{
	FreeTag(tag);
	p->prt->nsScope = tag->previous;
	XMLVector_Remove(STACK(p), STACK(p)->length - 1);
}

static inline void FreeAttributes(XMLPARSER* p)
{
	if (p->prt->atts->length)
	{
		int i;
		for (i = 0; i < p->prt->atts->length; i++)
		{
			XMLRUNTIMEATT* att = XMLVector_Get(p->prt->atts, i);
			XMLHTable_Remove(p->prt->namedAtts, att->qname);
			if (!att->nameBuf.useStatic)
				XMLStringbuf_Free(&att->nameBuf);
			if (!att->valBuf.useStatic)
				XMLStringbuf_Free(&att->valBuf);
		}
		XMLVector_Resize(p->prt->atts, 0);
	}
}

static inline char* TerminateName(XMLPARSER* p, int start, int len)
{
	INPUT(p)[len + start] = 0;
	return start ? INPUT(p) + start : INPUT(p);
}

static int ParseEndTag(XMLPARSER* p) // NONMATCHING: tag comparison and namespace cleanup blocks differ
{
	int len, start, index;
	int count = 1;
	char* name;
	XMLTag* tag;
	ADVANCE(p, 1);
	start = ParseNameTok(p, &len, 0, ">", &count);
	if (start == -1)
		return 0;
	if (!count)
	{
		if (!len)
		{
			UNREAD(p, 1);
			return Err(p, XML_SPACE);
		}
		if (!RequireCh(p, '>', 1))
			return 0;
	}
	name = TerminateName(p, start, len);
	index = STACK(p)->length - 1;
	if (index < POSITION(p)->depth)
		return Err(p, XML_UNEXPECTED_END, name);
	tag = XMLVector_Get(STACK(p), index);
	if (!tag)
		return Err(p, XML_EXPECTED, name);
	if (strcmp(tag->qname, name))
		Err(p, XML_MISMATCH, tag->qname, name);
	else if (p->endElementHandler &&
		p->endElementHandler(p->UserData, tag->uri, tag->localName, tag->qname) == 1)
		Err(p, XML_ABORT);
	PopTag(p, tag);
	return p->ErrorCode == 0;
}

static int ParseTagNS(XMLPARSER* p, XMLTag* tag, int len, int prefix)
{
	tag->qname = XMLStringbuf_Append(&tag->nameBuf, tag->qname, len + 1);
	if (!tag->qname)
		return Err(p, XML_MEMORY);
	tag->prefix = tag->qname + len + 1;
	if (prefix == 3 && tag->prefix[0] == 'x' && tag->prefix[1] == 'm' && tag->prefix[2] == 'l')
	{
		UNREAD(p, 3);
		return Err(p, XML_NAME);
	}
	tag->prefix[prefix] = 0;
	tag->localName = tag->prefix + prefix + 1;
	if (p->prt->nsScope && (tag->uri = XMLHTable_Lookup(p->prt->nsScope, tag->prefix)) != 0)
		return 1;
	tag->uri = EmptyStr;
	return Err(p, XML_PREFIX, tag->prefix);
}

static inline char* CopyName(const char* name, int size)
{
	char* copy = StdMalloc(size);
	if (copy)
		memcpy(copy, name, size);
	return copy;
}

static int ParseStartTag(XMLPARSER* p) // NONMATCHING: tag stack and empty element branch order differs
{
	int len, prefix, empty;
	int count = 2;
	int start = ParseNameTok(p, &len, &prefix, "/>", &count);
	XMLTag* tag;
	if (start == -1)
		return 0;
	if (!count && !len)
	{
		UNREAD(p, 1);
		return Err(p, XML_SPACE);
	}
	empty = 0;
	if (count == 1)
	{
		if (!RequireCh(p, '>', 0))
			return 0;
		empty = 1;
	}
	tag = XMLVector_Append(STACK(p), 0);
	if (!tag)
		return Err(p, XML_MEMORY);
	if (!XMLStringbuf_Init(&tag->nameBuf, 64, 0))
		return Err(p, XML_MEMORY);
	tag->localName = tag->prefix = EmptyStr;
	tag->previous = p->prt->nsScope;
	tag->scope = 0;
	tag->qname = XMLStringbuf_Append(&tag->nameBuf, INPUT(p) + start, len + 1);
	if (!tag->qname)
		return Err(p, XML_MEMORY);
	tag->qname[len] = 0;
	if (!p->DocumentElement)
	{
		if (p->prt->doctypeName)
		{
			if (strcmp(tag->qname, p->prt->doctypeName))
				return Err(p, XML_MISMATCH, p->prt->doctypeName, tag->qname);
			p->DocumentElement = p->prt->doctypeName;
		}
		else
		{
			p->DocumentElement = CopyName(tag->qname, len + 1);
			if (!p->DocumentElement)
				return Err(p, XML_MEMORY);
		}
	}
	else if (STACK(p)->length == 1)
		return Err(p, XML_MULTIPLE_ROOTS);
	if ((p->XMLFlags & XML_NAMESPACES) == XML_NAMESPACES)
	{
		if (!count && !ParseAttributes(p, tag, &empty))
			return 0;
		if (prefix)
		{
			if (!ParseTagNS(p, tag, len, prefix))
				return 0;
		}
		else if (!p->prt->nsScope || !(tag->uri = XMLHTable_Lookup(p->prt->nsScope, "xmlns")))
			tag->uri = EmptyStr;
	}
	else
	{
		if (!count && !ParseAttributes(p, 0, &empty))
			return 0;
		tag->uri = EmptyStr;
	}
	if (p->startElementHandler &&
		p->startElementHandler(p->UserData, tag->uri, tag->localName, tag->qname, p->prt->atts) == 1)
		return Err(p, XML_ABORT);
	if (empty)
	{
		if (p->endElementHandler &&
			p->endElementHandler(p->UserData, tag->uri, tag->localName, tag->qname) == 1)
			return Err(p, XML_ABORT);
		PopTag(p, tag);
	}
	FreeAttributes(p);
	return 1;
}

char* uriXMLNS = "http://www.w3.org/2000/xmlns/";
char* uriXML = "http://www.w3.org/XML/1998/namespace";

#define XML_REPORT_NS 0x02
#define XML_PRESERVE_SPACE 0x20
#define XML_DUPLICATE 15
#define XML_BAD_VALUE 19

static int CopyUriTableProc(char* key, void* value, void* userdata);

// Each URI has a leading byte indicating whether this scope declared it.
static inline char* CopyUri(const char* uri, char declared)
{
	int len = strlen(uri);
	char* storage = StdMalloc(len + 2);
	char* copy;
	if (storage)
	{
		*storage = declared;
		copy = storage + 1;
		memcpy(copy, uri, len + 1);
	}
	else
		copy = 0;
	return copy;
}

static inline int CreateScope(XMLPARSER* p, XMLTag* tag)
{
	if (!tag->scope)
	{
		if (!(tag->scope = StdMalloc(sizeof(XMLHTABLE))))
			return Err(p, XML_MEMORY);
		XMLHTable_Create(tag->scope, 64);
		if (!tag->scope->size)
			return Err(p, XML_MEMORY);
		if (tag->previous)
		{
			tag->previous->userdata = tag->scope;
			if (XMLHTable_Enumerate(tag->previous, CopyUriTableProc))
				return Err(p, XML_MEMORY);
		}
		p->prt->nsScope = tag->scope;
	}
	return 1;
}

static inline void FreeUri(char* uri)
{
	if (uri)
		StdFree(uri - 1);
}

static inline int StoreUri(XMLPARSER* p, XMLRUNTIMEATT* att, char* key, int checkDuplicate)
{
	char* old;
	char* uri = CopyUri(att->value, 1);
	if (!uri)
		return Err(p, XML_MEMORY);
	old = XMLHTable_Insert(p->prt->nsScope, key, uri);
	if (!old)
		return Err(p, XML_MEMORY);
	if (old != uri)
	{
		if (checkDuplicate && old[-1])
		{
			FreeUri(old);
			return Err(p, XML_DUPLICATE, att->qname);
		}
		FreeUri(old);
	}
	return 1;
}

#define IS_XML(s) ((s)[0] == 'x' && (s)[1] == 'm' && (s)[2] == 'l')
#define IS_XMLNS(s) (IS_XML(s) && (s)[3] == 'n' && (s)[4] == 's')

enum { ATTR_PLAIN, ATTR_PREFIX, ATTR_NS, ATTR_DEFAULT_NS, ATTR_XML };

static inline unsigned char AttributeKind(const char* name, int len, int prefix)
{
	if (prefix)
	{
		if (prefix == 5 && IS_XMLNS(name))
			return ATTR_NS;
		if (prefix == 3 && IS_XML(name))
			return ATTR_XML;
		return ATTR_PREFIX;
	}
	return len == 5 && IS_XMLNS(name) ? ATTR_DEFAULT_NS : ATTR_PLAIN;
}

static inline void DropAttribute(XMLPARSER* p, XMLRUNTIMEATT* att)
{
	XMLStringbuf_Free(&att->nameBuf);
	XMLStringbuf_Free(&att->valBuf);
	XMLVector_Remove(p->prt->atts, p->prt->atts->length - 1);
}

static int ParseAttributes(XMLPARSER* p, XMLTag* tag, int* empty) // NONMATCHING: attribute scanning and namespace helper inlining differ
{
	int defaultNS = 0;
	int seen = 0;
	int namespaces = tag != 0;
	int report = (p->XMLFlags & XML_REPORT_NS) == XML_REPORT_NS;
	int len, prefix, count, start, i;
	XMLRUNTIMEATT* att;
	*empty = 0;
	for (;;)
	{
		unsigned char kind;
		void* previous;
		int spaces = SkipSpace(p, ">");
		if (spaces == -1)
			return 0;
		if (*CURRENT(p) == '>')
		{
			ADVANCE(p, 1);
			break;
		}
		if (*CURRENT(p) == '/')
		{
			ADVANCE(p, 1);
			if (!RequireCh(p, '>', 0))
				return 0;
			*empty = 1;
			break;
		}
		if (seen++ && !spaces)
		{
			if (POSITION(p)->column < 0)
				POSITION(p)->column = 0;
			return Err(p, XML_MISSING_SPACE);
		}
		count = 1;
		start = ParseNameTok(p, &len, &prefix, "=", &count);
		if (start == -1)
			return 0;
		if (!count && !len)
			return Err(p, XML_EXPECTED, ">");
		att = XMLVector_Append(p->prt->atts, 0);
		if (!att)
			return Err(p, XML_MEMORY);
		att->localName = att->prefix = att->uri = EmptyStr;
		if (!XMLStringbuf_Init(&att->nameBuf, 64, 0))
			return Err(p, XML_MEMORY);
		att->qname = XMLStringbuf_Append(&att->nameBuf, INPUT(p) + start, len + 1);
		if (!att->qname)
			return Err(p, XML_MEMORY);
		att->qname[len] = 0;
		if (!count && !RequireCh(p, '=', 1))
			return 0;
		if (!XMLStringbuf_Init(&att->valBuf, 64, 0))
			return Err(p, XML_MEMORY);
		att->value = ParseString(p, &att->valBuf, att, !(p->XMLFlags & XML_PRESERVE_SPACE), 2);
		if (!att->value)
			return 0;
		kind = namespaces ? AttributeKind(att->qname, len, prefix) : ATTR_PLAIN;
		if (namespaces)
		{
			if (kind == ATTR_NS)
			{
				if (!att->valBuf.len)
					return Err(p, XML_BAD_VALUE, att->qname);
				if (!CreateScope(p, tag) || !StoreUri(p, att, att->qname + prefix + 1, 1))
					return 0;
				if (!report)
				{
					DropAttribute(p, att);
					continue;
				}
				att->uri = uriXMLNS;
			}
			else if (kind == ATTR_XML)
			{
				att->localName = att->qname + prefix + 1;
				if (!strcmp(att->localName, "space") && strcmp(att->value, "default") && strcmp(att->value, "preserve"))
					return Err(p, XML_BAD_VALUE, att->qname);
				if (!CreateScope(p, tag) || !StoreUri(p, att, att->qname, 0))
					return 0;
				att->uri = uriXML;
			}
			else if (kind == ATTR_PREFIX)
			{
				att->qname = XMLStringbuf_Append(&att->nameBuf, att->qname, len + 1);
				if (!att->qname)
					return Err(p, XML_MEMORY);
				att->prefix = att->qname + len + 1;
				att->prefix[prefix] = 0;
				att->localName = att->prefix + prefix + 1;
			}
			else if (kind == ATTR_DEFAULT_NS)
			{
				if (defaultNS)
					return Err(p, XML_DUPLICATE, att->qname);
				defaultNS = 1;
				if (!CreateScope(p, tag))
					return 0;
				if (att->valBuf.len)
				{
					if (!StoreUri(p, att, "xmlns", 0))
						return 0;
				}
				else
				{
					char* old = XMLHTable_Remove(p->prt->nsScope, "xmlns");
					if (old)
						FreeUri(old);
				}
				if (!report)
				{
					DropAttribute(p, att);
					continue;
				}
				att->uri = uriXMLNS;
			}
		}
		previous = XMLHTable_Insert(p->prt->namedAtts, att->qname, (void*)p->prt->atts->length);
		if (previous != (void*)p->prt->atts->length)
			return previous ? Err(p, XML_DUPLICATE, att->qname) : Err(p, XML_MEMORY);
	}
	if (namespaces && p->prt->atts->length)
	{
		for (i = 0; i < p->prt->atts->length; i++)
		{
			att = XMLVector_Get(p->prt->atts, i);
			if (att->prefix != EmptyStr)
			{
				if (!p->prt->nsScope || !(att->uri = XMLHTable_Lookup(p->prt->nsScope, att->prefix)))
				{
					att->uri = EmptyStr;
					return Err(p, XML_PREFIX, att->prefix);
				}
			}
		}
	}
	return 1;
}

static int ParseComment(XMLPARSER* p, int skip)
{
	int enabled = !skip;
	int report = 0;
	int len, start;
	char* ch;
	if (enabled && p->commentHandler)
		report = 1;
	ADVANCE(p, 3);
	start = p->reader->pos + 1;
	while ((ch = ReadCh(p, &len)) != 0)
	{
		if (len == 1 && *ch == '-' && p->reader->pos > start && ch[-1] == '-')
		{
			if (!RequireCh(p, '>', 0))
				break;
			if (report)
			{
				if (p->commentHandler(p->UserData, CHARS(p).str, CHARS(p).len - 1) == 1)
					return Err(p, XML_ABORT);
				if (!XMLStringbuf_SetLength(&CHARS(p), 0))
					return Err(p, XML_MEMORY);
			}
			return 1;
		}
		if (report && !XMLStringbuf_Append(&CHARS(p), ch, len))
			return Err(p, XML_MEMORY);
	}
	if (!p->ErrorCode)
		Err(p, XML_EXPECTED, "-->");
	return 0;
}

static int ParseCData(XMLPARSER* p)
{
	int len, start;
	char* ch;
	if (!STACK(p)->length)
	{
		UNREAD(p, 1);
		return Err(p, XML_OUTSIDE);
	}
	ADVANCE(p, 8);
	start = p->reader->pos + 2;
	while ((ch = ReadCh(p, &len)) != 0)
	{
		if (len == 1 && *ch == '>' && p->reader->pos > start && ch[-1] == ']' && ch[-2] == ']')
		{
			if (p->startCDATAHandler)
			{
				if (p->startCDATAHandler(p->UserData) == 1)
					return Err(p, XML_ABORT);
				if (p->charactersHandler && CHARS(p).len - 2 > 0 &&
					p->charactersHandler(p->UserData, CHARS(p).str, CHARS(p).len - 2) == 1)
					return Err(p, XML_ABORT);
			}
			if (p->endCDATAHandler && p->endCDATAHandler(p->UserData) == 1)
				return Err(p, XML_ABORT);
			if (!XMLStringbuf_SetLength(&CHARS(p), 0))
				return Err(p, XML_MEMORY);
			return 1;
		}
		if (!XMLStringbuf_Append(&CHARS(p), ch, len))
			return Err(p, XML_MEMORY);
	}
	if (!p->ErrorCode)
		Err(p, XML_EXPECTED, "]]>");
	return 0;
}

static int ParsePI(XMLPARSER* p, int skip) // NONMATCHING: instruction scanning and callback exit blocks differ
{
	int count = 1;
	int enabled = !skip;
	int report = 0;
	int length, start, spaces, len;
	char* target;
	char* data;
	char* ch;
	if (enabled && p->processingInstructionHandler)
		report = 1;
	ADVANCE(p, 1);
	data = EmptyStr;
	spaces = SkipSpace(p, "?>");
	if (spaces == -1)
		return 0;
	if (spaces)
	{
		UNREAD(p, 1);
		return Err(p, XML_SPACE);
	}
	start = ParseNameTok(p, &length, 0, "?", &count);
	if (start == -1)
		return 0;
	target = TerminateName(p, start, length);
	if (length == 3 && !strcasecmp(target, "xml"))
		return Err(p, XML_DECLARATION, "xml");
	if (count)
	{
		if (!RequireCh(p, '>', 0))
			return 0;
	}
	else
	{
		if (SkipSpace(p, "?>") == -1)
			return 0;
		start = p->reader->pos + 1;
		while ((ch = ReadCh(p, &len)) != 0)
		{
			if (len == 1 && *ch == '>' && p->reader->pos > start && ch[-1] == '?')
			{
				if (report && CHARS(p).len - 1 > 0)
				{
					data = CHARS(p).str;
					data[CHARS(p).len - 1] = 0;
				}
				break;
			}
			if (report && !XMLStringbuf_Append(&CHARS(p), ch, len))
				return Err(p, XML_MEMORY);
		}
		if (p->ErrorCode)
			return 0;
		if (!ch)
			return Err(p, XML_EXPECTED, "?>");
	}
	if (report)
	{
		if (p->processingInstructionHandler(p->UserData, target, data) == 1)
			return Err(p, XML_ABORT);
		if (!XMLStringbuf_SetLength(&CHARS(p), 0))
			return Err(p, XML_MEMORY);
	}
	return 1;
}

static inline int SetEncoding(XMLPARSER* p, const char* name)
{
	XMLENCODER encoder;
	if (!strcasecmp(name, "UTF-8"))
		encoder = Utf8Validator;
	else if (!strcasecmp(name, "ISO-8859-1"))
		encoder = Latin1ToUtf8;
	else if (!strcasecmp(name, "US-ASCII"))
		encoder = Latin1ToUtf8;
	else
		return Err(p, XML_UNSUPPORTED, name);
	if (!p->reader->encode)
		p->reader->encode = encoder;
	return 1;
}

static int ParseXmlDecl(XMLPARSER* p, int external) // NONMATCHING: declaration scanning and encoding checks differ
{
	int standaloneAt = -1;
	int versionAt = -1;
	int encodingAt = -1;
	int fields = 0;
	int count;
	char* version;
	char* encoding;
	char* standalone;
	ADVANCE(p, 5);
	for (;;)
	{
		count = SkipSpace(p, 0);
		if (count == -1)
			return 0;
		if (*CURRENT(p) == '?')
		{
			ADVANCE(p, 1);
			if (!RequireCh(p, '>', 0))
				return 0;
			break;
		}
		if (!count)
		{
			if (POSITION(p)->column < 0)
				POSITION(p)->column = 0;
			return Err(p, XML_MISSING_SPACE);
		}
		count = 1;
		switch (*CURRENT(p))
		{
		case 'v':
			if (versionAt != -1 || fields)
				return 0;
			if (!Require(p, "version", "=", &count))
				return 0;
			versionAt = CHARS(p).len;
			break;
		case 'e':
			if ((!external && fields != 1) || encodingAt != -1)
				return 0;
			if (!Require(p, "encoding", "=", &count))
				return 0;
			encodingAt = CHARS(p).len;
			break;
		case 's':
			if (versionAt == -1 || standaloneAt != -1 || external)
				return 0;
			if (!Require(p, "standalone", "=", &count))
				return 0;
			standaloneAt = CHARS(p).len;
			break;
		default:
			return 0;
		}
		if (!count && !RequireCh(p, '=', 1))
			return 0;
		if (!ParseString(p, &CHARS(p), 0, 0, 0))
			return 0;
		CHARS(p).len++;
		fields++;
	}
	if (!fields)
		return 0;
	version = versionAt == -1 ? 0 : CHARS(p).str + versionAt;
	encoding = encodingAt == -1 ? 0 : CHARS(p).str + encodingAt;
	standalone = standaloneAt == -1 ? 0 : CHARS(p).str + standaloneAt;
	if (version ? strcmp(version, "1.0") : !external)
		return 0;
	if (encoding && !SetEncoding(p, encoding))
		return 0;
	if (standalone && strcmp(standalone, "no") && strcmp(standalone, "yes"))
		return 0;
	if (!external && p->xmlDeclHandler && p->xmlDeclHandler(p->UserData, version, encoding, standalone) == 1)
		return Err(p, XML_ABORT);
	return 1;
}

#define PEEK(p, text) BufferedIStream_Peek((p)->reader, (const unsigned char*)(text), sizeof(text) - 1, 0)

static int DetectEncoding(XMLPARSER* p, int external, XMLENCODER fallback) // NONMATCHING: encoding probes and failure branches differ
{
	int result = BufferedIStream_Peek(p->reader, 0, 4, 0);
	if (!result)
	{
		unsigned char* buf = p->reader->buf;
		if (buf[0] == 0xef && buf[1] == 0xbb && buf[2] == 0xbf)
		{
			if (!p->reader->encode)
				p->reader->encode = Utf8Validator;
			if (RESET_ERROR(p, 3))
				return 0;
		}
		else if (!buf[0] || buf[0] == 0xfe || buf[0] == 0xff)
			return Err(p, XML_UNSUPPORTED, "UNKNOWN");
	}
	if (StreamError(p, result))
		return 0;
	result = PEEK(p, "<?xml");
	if (!result)
	{
		if (!ParseXmlDecl(p, external))
		{
			if (!p->ErrorCode)
				Err(p, XML_DECLARATION, "xml");
			return 0;
		}
		if (!XMLStringbuf_SetLength(&CHARS(p), 0))
			return Err(p, XML_MEMORY);
	}
	if (StreamError(p, result))
		return 0;
	if (!p->reader->encode)
		p->reader->encode = fallback;
	if (p->reader->pos && RESET_ERROR(p, p->reader->pos))
		return 0;
	result = BufferedIStream_EncodeBuffer(p->reader, 0);
	if (result)
	{
		ReportStreamError(p, result);
		return 0;
	}
	return 1;
}

static int DestroyUriTableProc(char* key, void* value, void* userdata) // NONMATCHING: conditional free joins the return block differently
{
	char* uri = value;
	XMLHTable_Remove(userdata, key);
	FreeUri(uri);
	return 0;
}

static int CopyUriTableProc(char* key, void* value, void* userdata)
{
	char* copy = CopyUri(value, 0);
	if (!copy)
		return 1;
	return !XMLHTable_Insert(userdata, key, copy);
}

#define XML_VECTOR_BLOCK 16
#define XML_DEFAULT_FLAGS 0x45
#define CHECK_CREATE(expr) \
	if (!(expr)) \
	{ \
		*parser = 0; \
		return 0; \
	}

XMLPARSER* XMLParser_Create(XMLPARSER** parser) // BUG: failed allocations leave earlier allocations unreleased.
{
	CHECK_CREATE(*parser = StdMalloc(sizeof(XMLPARSER)));
	memset(*parser, 0, sizeof(XMLPARSER));
	CHECK_CREATE((*parser)->reader = StdMalloc(sizeof(BUFFEREDISTREAM)));
	(*parser)->reader->buf = (*parser)->reader->ubuf = 0;
	CHECK_CREATE((*parser)->reader->userdata = StdMalloc(sizeof(ReaderData)));
	CHECK_CREATE((*parser)->prt = StdMalloc(sizeof(XMLPARSERRUNTIME)));
	(*parser)->XMLFlags = XML_DEFAULT_FLAGS;
	CHECK_CREATE((*parser)->prt->atts = XMLVector_Create(&(*parser)->prt->atts, XML_VECTOR_BLOCK, sizeof(XMLRUNTIMEATT)));
	(*parser)->prt->atts->capacityIncrement = XML_VECTOR_BLOCK;
	CHECK_CREATE((*parser)->prt->tagstack = XMLVector_Create(&(*parser)->prt->tagstack, XML_VECTOR_BLOCK, sizeof(XMLTag)));
	(*parser)->prt->tagstack->capacityIncrement = XML_VECTOR_BLOCK;
	CHECK_CREATE((*parser)->prt->namedAtts = StdMalloc(sizeof(XMLHTABLE)));
	XMLHTable_Create((*parser)->prt->namedAtts, 255);
	CHECK_CREATE((*parser)->prt->namedAtts->size);
	CHECK_CREATE(XMLStringbuf_Init(&(*parser)->prt->charsBuf, 256, 0));
	return *parser;
}

void XMLParser_Free(XMLPARSER* p)
{
	StdFree(p->reader->userdata);
	StdFree(p->reader);
	XMLVector_Free(p->prt->atts);
	XMLVector_Free(p->prt->tagstack);
	StdFree(p->prt->namedAtts->table);
	StdFree(p->prt->namedAtts);
	if (p->DocumentElement)
	{
		StdFree(p->DocumentElement);
		p->DocumentElement = 0;
	}
	XMLStringbuf_Free(&CHARS(p));
	StdFree(p->prt);
	StdFree(p);
}

static void ParseInput(XMLPARSER* p);

int XMLParser_Parse(XMLPARSER* p, XMLINPUTSRC input, void* data, const char* encoding)
{
	BufferedIStream_Init(p->reader, 512);
	p->reader->inputsrc = input;
	p->reader->inputData = data;
	POSITION(p)->line = POSITION(p)->column = POSITION(p)->suppressPosition = 0;
	POSITION(p)->utf8Capacity = POSITION(p)->depth = 0;
	POSITION(p)->parser = p;
	POSITION(p)->entity = 0;
	p->prt->refReader = p->reader;
	p->prt->nsScope = 0;
	p->prt->doctypeName = 0;
	if (p->DocumentElement)
	{
		StdFree(p->DocumentElement);
		p->DocumentElement = 0;
	}
	if (p->ErrorString[0])
		p->ErrorString[0] = 0;
	p->ErrorCode = p->ErrorLine = p->ErrorColumn = 0;
	if (encoding && !SetEncoding(p, encoding))
		return p->ErrorCode == 0;
	if (p->startDocumentHandler && p->startDocumentHandler(p->UserData) == 1)
	{
		Err(p, XML_ABORT);
		return p->ErrorCode == 0;
	}
	if (DetectEncoding(p, 0, Utf8Validator))
		ParseInput(p);
	while (STACK(p)->length)
	{
		XMLTag* tag = XMLVector_Get(STACK(p), STACK(p)->length - 1);
		if (!p->ErrorCode)
			Err(p, XML_UNCLOSED, tag->qname);
		FreeTag(tag);
		XMLVector_Remove(STACK(p), STACK(p)->length - 1);
	}
	if (p->ErrorCode)
	{
		FreeAttributes(p);
		XMLStringbuf_SetLength(&CHARS(p), 0);
	}
	else if (!p->DocumentElement)
		Err(p, XML_EXPECTED, "document element");
	else if (p->endDocumentHandler)
		p->endDocumentHandler(p->UserData);
	BufferedIStream_Free(p->reader);
	return p->ErrorCode == 0;
}

static void ParseInput(XMLPARSER* p) // NONMATCHING: document dispatch and cleanup branches differ
{
	int result;
	while (ParseContent(p))
	{
		if (!(result = PEEK(p, "![CDATA[")))
		{
			if (!ParseCData(p))
				break;
		}
		else if (StreamError(p, result))
			break;
		else if (!(result = PEEK(p, "?")))
		{
			if (!ParsePI(p, 0))
				break;
		}
		else if (StreamError(p, result))
			break;
		else if (!(result = PEEK(p, "!--")))
		{
			if (!ParseComment(p, 0))
				break;
		}
		else if (StreamError(p, result))
			break;
		else if (!(result = PEEK(p, "/")))
		{
			if (!ParseEndTag(p))
				break;
		}
		else if (StreamError(p, result))
			break;
		else if (!p->prt->doctypeName && !(result = PEEK(p, "!DOCTYPE")))
		{
			UNREAD(p, 1);
			if (!Err(p, XML_INVALID))
				break;
		}
		else if (StreamError(p, result) || !ParseStartTag(p))
			break;
	}
}
