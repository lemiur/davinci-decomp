// Array construction and destruction. The allocation cookie occupies one EE alignment unit.
// flags: -lang=c
#include "runtime.h"

typedef struct
{
	unsigned int size;
	unsigned int count;
} ArrayCookie;

#define COOKIE_SIZE 16

typedef struct
{
	char* base;
	unsigned int size;
	unsigned int count;
	Destructor destroy;
	unsigned int constructed;
} ArrayGuard;

static inline void UnwindArray(ArrayGuard* guard)
{
	if (guard->constructed < guard->count && guard->destroy)
	{
		char* end = guard->base + guard->size * guard->constructed;
		while (guard->constructed)
		{
			end -= guard->size;
			guard->destroy(end, -1);
			guard->constructed--;
		}
	}
}

static inline void InitGuard(ArrayGuard* guard, char* base, unsigned int size,
	unsigned int count, Destructor destroy)
{
	guard->base = base;
	guard->size = size;
	guard->count = count;
	guard->destroy = destroy;
	guard->constructed = guard->count; // QUIRK: the construction loop immediately resets this count.
}

static inline void ConstructElements(char* base, void (*construct)(void*, int),
	Destructor destroy, unsigned int size, unsigned int count)
{
	ArrayGuard guard;
	char* element = base;
	InitGuard(&guard, base, size, count, destroy);
	for (guard.constructed = 0; guard.constructed < count; guard.constructed++, element += size)
		construct(element, 1);
	UnwindArray(&guard);
}

void* __construct_new_array(void* allocation, void (*construct)(void*, int),
	Destructor destroy, unsigned int size, unsigned int count) // NONMATCHING: compiler scalarizes the partial construction guard after the cookie writes
{
	if (allocation)
	{
		ArrayCookie* cookie = allocation;
		cookie->size = size;
		cookie->count = count;
		allocation = (char*)allocation + COOKIE_SIZE;
		if (construct)
			ConstructElements(allocation, construct, destroy, size, count);
	}
	return allocation;
}

void __construct_array(void* base, void (*construct)(void*, int),
	Destructor destroy, unsigned int size, unsigned int count) // NONMATCHING: compiler scalarizes the stack guard and its constructed count
{
	ConstructElements(base, construct, destroy, size, count);
}

void __destroy_arr(char* base, Destructor destroy, unsigned int size, unsigned int count)
{
	char* end = base + size * count;
	while (count)
	{
		end -= size;
		destroy(end, -1);
		count--;
	}
}

void __dla__FPv(void* allocation);

void __destroy_new_array(char* base, Destructor destroy)
{
	if (base)
	{
		if (destroy)
		{
			ArrayCookie* cookie = (ArrayCookie*)(base - COOKIE_SIZE);
			unsigned int i, count, size;
			char* end;
			size = cookie->size;
			count = cookie->count;
			end = base + size * count;
			for (i = 0; i < count; i++)
			{
				end -= size;
				destroy(end, -1);
			}
		}
		__dla__FPv(base - COOKIE_SIZE);
	}
}
