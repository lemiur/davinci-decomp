// Static initialization and reverse-order destruction.
// Both chain accesses use HI16/LO16 instead of GP-relative addressing.
// flags: -lang=c -sdatathreshold 0
#include "runtime.h"

typedef struct DestructorEntry
{
	struct DestructorEntry* next;
	Destructor destroy;
	void* object;
} DestructorEntry;

DestructorEntry* __global_destructor_chain;

void __initialize_cpp_rts(Initializer* first, Initializer* end,
	ExceptionTableIndex* exceptions, ExceptionTableIndex* exceptionsEnd)
{
	Initializer* current;
	for (current = first; current < end; current++)
	{
		(*current)();
	}
}

void* __register_global_object(void* object, Destructor destroy, DestructorEntry* entry)
{
	entry->next = __global_destructor_chain;
	entry->destroy = destroy;
	entry->object = object;
	__global_destructor_chain = entry;
	return object;
}

void __destroy_global_chain(void)
{
	DestructorEntry* entry;
	while ((entry = __global_destructor_chain) != 0)
	{
		__global_destructor_chain = entry->next;
		entry->destroy(entry->object, -1);
	}
}
