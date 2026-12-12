struct Conflicting { float count; }; // expect: R1
struct Inconsistent {}; // expect: R1
struct Same { int /* retained */ n; }; // expect: R1
namespace B { struct Separate { float y; }; }
long gCount; // expect: R2
int gValid;
extern int gElsewhere; // expect: R2
extern void Invoke();
volatile int gFlag; // expect: R17
volatile int gInterrupt; // volatile: interrupt handler
#define REAL_MACRO(x) do { \
	x++; } while (0)

int Pack(unsigned char a, unsigned char b)
{
	union
	{
		unsigned char bytes[2];
		unsigned short word;
	};
	bytes[0] = a;
	bytes[1] = b;
	return word;
}

int Local(int x)
{
	struct TInline
	{
		int scale;
		static int Twice(int v) { return v * 2; }
	};
	return TInline::Twice(x);
}

void Check(int x, void *p)
{
	extern int gLocal; // expect: R2
	volatile int carrier = x; // expect: R17
	volatile int* counter = (int*)p; // volatile: the IOP writes this counter
	volatile int* unexplained = (int*)p; // expect: R17
	int* volatile pinned = (int*)p; // volatile: a pointer object the compiler must reload // expect: R17
	x = *counter + *unexplained + *pinned;
	x = carrier;
	int unused; // expect: R17
	int ignored; // QUIRK: original declares this for debug
	int noted; // NOTE: a plain note is no quirk label // expect: R17
	int debug = x;
#ifdef DEBUG
	Log(debug);
#endif
	*(float *)((char *)p + 0x58) = 1; // expect: R4
	x = *(int *)((unsigned char *)p + 8); // expect: R4
	x = *(int *)((u8 *)p + 4); // expect: R4
	Parse((char *)p + 8);
	Parse((char *)p + x);
	Cookie(this);
	Parse((char *)this + 8); // expect: R4
	if (x) {} // expect: R17
	else {} // expect: R17
	if (x) ; // expect: R17
	; // expect: R17
	while (x--) ;
	for (; x; --x) ;
	switch (x) { case 1: ; default: ; }
	done: ;
	do { Invoke(); } while (0); // expect: R17
	do { Invoke(); } while (x);
	x = x; // expect: R17
	x = x; // BUG: original self-assignment
	x = x + 0; // expect: R17
	x = x * 1; // expect: R17
	x = x + 0x10 + 0.5f + 10 * 11;
	Log("asm { } // volatile", ';');
	/* asm { } */
	asm { nop } // expect: R18
	__asm__("nop"); // expect: R18
	Invoke(); // probe // expect: R17
}

void HandScheduled() // ORIGINAL-ASM
{
	asm { nop }
}

struct Prefix { int a; };
struct Record { int a; int b; };
struct Different { float a; };
void Fields(Record *p)
{
	Read((Prefix *)p); // expect: R1
	Read((Different *)p);
	int values[] = { 1, 2 };
	Read(values);
	{ int count; } // expect: R17
	{ int count = 2; Read(count); }
}

#define BAD_FIELD(p) (*(float *)((char *)(p) + 0x20)) // expect: R4
#define FIELD_OFFSET offsetof(Record, b)

void Review() // MATCH-PENDING: R13, review needed // expect: R13
{
	Invoke();
}

int Fetch(void *p)
{
	return *reinterpret_cast<int *>(reinterpret_cast<char *>(p) + 16); // expect: R4
}

void Syntax(int x)
{
	// These should remain separate tokens.
	if (x) x += 10;
	else x *= 11;
	while (x--) {}
	Log("a quoted \"asm\"", '\'');
}
