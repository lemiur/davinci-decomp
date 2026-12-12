// compiler: mwcps2-3.0.1b87-031208
// This compiler family emits the archive's block order and integer divide timing.
// Parsifal by Toni Uusitalo. Reconstructed chained hash table.
// hash reads the key with lb and table entries with lbu.
// flags: -char signed -O4,p -inline auto,level=2
#include "xmlinternal.h"
#include <string.h>

static unsigned char rand8[256] =
{
	41, 35, 190, 132, 225, 108, 214, 174, 82, 144, 73, 241, 187, 233, 235, 179,
	166, 219, 60, 135, 12, 62, 153, 36, 94, 13, 28, 6, 183, 71, 222, 18,
	77, 200, 67, 139, 31, 3, 90, 125, 9, 56, 37, 93, 212, 203, 252, 150,
	245, 69, 59, 19, 137, 10, 50, 32, 154, 80, 238, 64, 120, 54, 253, 246,
	158, 220, 173, 79, 20, 242, 68, 102, 208, 107, 196, 48, 161, 34, 145, 157,
	218, 176, 202, 2, 185, 114, 44, 128, 126, 197, 213, 178, 234, 201, 204, 83,
	191, 103, 45, 142, 131, 239, 87, 97, 255, 105, 143, 205, 209, 30, 156, 22,
	230, 29, 240, 74, 119, 215, 232, 57, 51, 116, 244, 159, 164, 89, 53, 207,
	211, 72, 117, 217, 42, 229, 192, 247, 43, 129, 14, 95, 0, 141, 123, 5,
	21, 7, 130, 24, 112, 146, 100, 84, 206, 177, 133, 248, 70, 106, 4, 115,
	47, 104, 118, 250, 17, 136, 121, 254, 216, 40, 11, 96, 61, 151, 39, 138,
	194, 8, 165, 193, 140, 169, 149, 155, 168, 167, 134, 181, 231, 85, 78, 113,
	226, 180, 101, 122, 99, 38, 223, 109, 98, 224, 52, 63, 227, 65, 15, 27,
	243, 160, 127, 170, 91, 184, 58, 16, 76, 236, 49, 66, 124, 228, 33, 147,
	175, 111, 1, 23, 86, 198, 249, 55, 189, 110, 92, 195, 163, 152, 199, 182,
	81, 25, 46, 188, 148, 75, 88, 210, 172, 26, 162, 237, 251, 221, 186, 171
};

unsigned int hash(const char* key, unsigned int size)
{
	unsigned char high, low;
	int first;
	if (size < 256)
	{
		high = 0;
		while (*key)
			high = rand8[high ^ *key++];
		return high % size;
	}
	first = *key;
	if (!first)
		return 0;
	high = first;
	low = first + 1;
	key++;
	while (*key)
	{
		high = rand8[high ^ *key];
		low = rand8[low ^ *key++];
	}
	return ((high << 8) | low) % size;
}

XMLHTABLE* XMLHTable_Create(XMLHTABLE* table, unsigned int size)
{
	unsigned int i;
	XMLHTABLEBUCKET** buckets;
	table->size = size;
	table->table = StdMalloc(size * sizeof(XMLHTABLEBUCKET*));
	buckets = table->table;
	if (buckets)
	{
		for (i = 0; i < size; i++)
			buckets[i] = 0;
		return table;
	}
	else
		table->size = 0;
	return table;
}

void* XMLHTable_Insert(XMLHTABLE* table, const char* key, void* data) // NONMATCHING: empty bucket allocation failure branches to the wrong return block
{
	unsigned int i = hash(key, table->size);
	XMLHTABLEBUCKET* bucket = table->table[i];
	if (bucket)
	{
		for (; bucket; bucket = bucket->next)
		{
			if (!strcmp(key, bucket->key))
			{
				void* old = bucket->data;
				bucket->data = data;
				return old;
			}
		}
		bucket = StdMalloc(sizeof(XMLHTABLEBUCKET));
		if (bucket)
		{
			bucket->key = StdStrDup(key);
			bucket->data = data;
			bucket->next = table->table[i];
			table->table[i] = bucket;
			return data;
		}
	}
	else
	{
		table->table[i] = StdMalloc(sizeof(XMLHTABLEBUCKET));
		if (!table->table[i])
			return 0;
		table->table[i]->key = StdStrDup(key);
		table->table[i]->next = 0;
		table->table[i]->data = data;
		return table->table[i]->data;
	}
	return 0;
}

void* XMLHTable_Lookup(XMLHTABLE* table, const char* key)
{
	unsigned int i = hash(key, table->size);
	XMLHTABLEBUCKET* bucket = table->table[i];
	if (!bucket)
		return 0;
	for (; bucket; bucket = bucket->next)
	{
		if (!strcmp(key, bucket->key))
			return bucket->data;
	}
	return 0;
}

static inline void* UnlinkBucket(XMLHTABLEBUCKET** link, XMLHTABLEBUCKET* bucket)
{
	void* data = bucket->data;
	*link = bucket->next;
	StdFree(bucket->key);
	StdFree(bucket);
	return data;
}

void* XMLHTable_Remove(XMLHTABLE* table, const char* key)
{
	unsigned int i = hash(key, table->size);
	XMLHTABLEBUCKET* bucket = table->table[i];
	XMLHTABLEBUCKET* prev = 0;
	if (!bucket)
		return 0;
	for (; bucket; prev = bucket, bucket = bucket->next)
	{
		if (!strcmp(key, bucket->key))
		{
			if (prev)
				return UnlinkBucket(&prev->next, bucket);
			return UnlinkBucket(&table->table[i], bucket);
		}
	}
	return 0;
}

// A callback can remove the current entry.
int XMLHTable_Enumerate(XMLHTABLE* table, XMLHTABLEPROC proc)
{
	unsigned int i;
	for (i = 0; i < table->size; i++)
	{
		XMLHTABLEBUCKET* bucket = table->table[i];
		if (!bucket)
			continue;
		while (bucket)
		{
			XMLHTABLEBUCKET* next = bucket->next;
			int result = proc(bucket->key, bucket->data, table->userdata);
			if (result)
				return result;
			bucket = next;
		}
	}
	return 0;
}

static inline int RemoveEntry(char* key, void* data, void* userdata)
{
	XMLHTable_Remove(userdata, key);
	return 0;
}

int XMLHTable_Destroy(XMLHTABLE* table, XMLHTABLEPROC proc, int freeTable)
{
	int result;
	table->userdata = table;
	if (proc)
		result = XMLHTable_Enumerate(table, proc);
	else
		result = XMLHTable_Enumerate(table, RemoveEntry);
	table->userdata = 0;
	if (freeTable)
	{
		StdFree(table->table);
		table->table = 0;
		table->size = 0;
	}
	return result;
}
