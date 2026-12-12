// compiler: mwcps2-3.0.1b87-031208
// This compiler family emits the archive's block order and integer divide timing.
// flags: -O4,p
// Parsifal by Toni Uusitalo. Reconstructed vector storage.
#include "xmlinternal.h"
#include <string.h>

#define VECTOR_INCREMENT 6
#define ITEM(v, i) ((v)->array + (i) * (v)->itemSize)
#define ALLOCATE(v, n) \
	if (((v)->array = StdRealloc((v)->array, (n) * (v)->itemSize)) != 0) \
		(v)->capacity = (n); \
	else \
		(v) = 0

#define INIT_STORAGE(v, n) \
	(((v)->array = StdRealloc((v)->array, (v)->itemSize * (n))) ? \
		((v)->capacity = (n), (v)) : 0)

#define REALLOCATE(v, n) \
	(v)->capacity = (n); \
	if (!((v)->array = StdRealloc((v)->array, (v)->capacity * (v)->itemSize))) \
		(v) = 0

XMLVECTOR* XMLVector_Create(XMLVECTOR** vector, int capacity, int itemSize)
{
	if (!(*vector = StdMalloc(sizeof(XMLVECTOR))))
		return 0;

	(*vector)->length = 0;
	(*vector)->capacityIncrement = VECTOR_INCREMENT;
	(*vector)->array = 0;
	(*vector)->itemSize = itemSize;
	return INIT_STORAGE(*vector, capacity ? capacity : (*vector)->capacityIncrement);
}

void XMLVector_Free(XMLVECTOR* vector)
{
	if (vector->array)
		StdFree(vector->array);
	StdFree(vector);
}

int XMLVector_Resize(XMLVECTOR* vector, int length)
{
	int capacity;
	if (!length)
	{
		if (vector->capacity > vector->capacityIncrement)
		{
			ALLOCATE(vector, vector->capacityIncrement);
			if (!vector)
				return 0;
		}
		vector->length = 0;
		return 1;
	}
	capacity = ROUND_CAPACITY(length, vector->capacityIncrement);
	if (capacity != vector->capacity)
	{
		ALLOCATE(vector, capacity);
		if (!vector)
			return 0;
	}
	if (vector->length > length)
		vector->length = length;
	return 1;
}

void* XMLVector_Get(XMLVECTOR* vector, int index)
{
	return index < 0 || index > vector->length - 1 ? 0 : ITEM(vector, index);
}

void* XMLVector_Append(XMLVECTOR* vector, const void* item)
{
	unsigned char* dest;
	if (vector->length + 1 > vector->capacity)
	{
		REALLOCATE(vector, ROUND_CAPACITY(vector->length + 1, vector->capacityIncrement));
		if (!vector)
			return 0;
	}
	dest = ITEM(vector, vector->length);
	if (item)
		memcpy(dest, item, vector->itemSize);
	vector->length++;
	return dest;
}

int XMLVector_Remove(XMLVECTOR* vector, int index) // NONMATCHING: shrink and invalid index blocks are ordered differently
{
	int capacity;
	if (index >= 0 && index <= vector->length - 1)
	{
		if (index != --vector->length)
			memmove(ITEM(vector, index), ITEM(vector, index + 1),
				vector->itemSize * (vector->length - index + 1)); // BUG: copies an extra item past the old end.
		capacity = ROUND_CAPACITY(vector->length, vector->capacityIncrement);
		if (capacity == vector->capacity)
			return 1;
		REALLOCATE(vector, capacity);
		if (!vector)
			return 0;
		return 1;
	}
	return 0;
}
