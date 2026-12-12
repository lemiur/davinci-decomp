// StdStringManage.cpp -- shared storage for interned strings
#include "StdStringManage.h"
#include "StdSimple.h"
#include "StdDynArray.h"
#include "stdMemory.h"
#include <stdio.h>

namespace StringsManager
{
namespace
{
	template <int Size> class TStrHashTable
	{
	public:
		TStrHashTable();
		char* Insert(const char* str);
		void Erase(TStrHashNode* n);
		void ClearStringUseCounts();
		void AccumulateNames(TArray<const char*>& dName);
		void AccumulateRefCounts(TArray<int>& dCounter);
		void AccumulateUseCounts(TArray<int>& dCounter);
		void ComputeHashDistribution(TArray<int>& dHashDistribution);

		int m_AllocCounter;

	private:
		unsigned int ComputeHash(const char* str, unsigned int& length) const;
		TStrHashNode** Find(const char* str, unsigned int& length, bool requiredToBeInList) const;
		mutable TStrHashNode* m_EmptyString;
		mutable TStrHashNode* m_Nodes[Size];
	};




































































	template <int Size>
	TStrHashTable<Size>::TStrHashTable() // NONMATCHING: anonymous scope compiled as code.cpp
		: m_AllocCounter(0), m_EmptyString(0)
	{


		for (int i = 0; i < Size; ++i)
			m_Nodes[i] = 0;
	}

























	template <int Size>
	char* TStrHashTable<Size>::Insert(const char* str) // NONMATCHING: anonymous scope compiled as code.cpp
	{
		unsigned int length;

		TStrHashNode** p = Find(str, length, false);
		if (!*p)
		{









			++m_AllocCounter;
			CreateStrHashNode(p, str, length);
		}
		TStrHashNode& n = **p;
		++n.m_RefCount;

		return n.m_Value;
	}

	template <int Size>
	void TStrHashTable<Size>::Erase(TStrHashNode* n) // NONMATCHING: anonymous scope compiled as code.cpp, also four bytes short
	{
		unsigned int length;
		TStrHashNode** p = Find(n->m_Value, length, true);
		if (!*p)
			printf(""); // QUIRK: empty printf survives on the missing-node path at 0032cea0.

		if (--(*p)->m_RefCount == 1)
			DestroyStrHashNode(p);
	}


	template <int Size>
	void TStrHashTable<Size>::ClearStringUseCounts() // NONMATCHING: anonymous scope compiled as code.cpp
	{
		for (int i = 0; i < Size; ++i)
			for (TStrHashNode* n = m_Nodes[i]; n; n = n->m_Next) ; // QUIRK: traversal survives with use tracking disabled.
	}

	template <int Size>
	void TStrHashTable<Size>::AccumulateNames(TArray<const char*>& dName) // NONMATCHING: anonymous scope compiled as code.cpp
	{
		for (int i = 0; i < Size; ++i)
			for (TStrHashNode* n = m_Nodes[i]; n; n = n->m_Next)
				dName.Add(n->m_Value);
	}

	template <int Size>
	void TStrHashTable<Size>::AccumulateRefCounts(TArray<int>& dCounter) // NONMATCHING: anonymous scope compiled as code.cpp
	{
		for (int i = 0; i < Size; ++i)
			for (TStrHashNode* n = m_Nodes[i]; n; n = n->m_Next)
				dCounter.Add(n->m_RefCount - 1);
	}

	template <int Size>
	void TStrHashTable<Size>::AccumulateUseCounts(TArray<int>& dCounter) // NONMATCHING: anonymous scope compiled as code.cpp, also four bytes short
	{
		for (int i = 0; i < Size; ++i)
			for (TStrHashNode* n = m_Nodes[i]; n; n = n->m_Next)
				dCounter.Add(-1);
	}

	template <int Size>
	void TStrHashTable<Size>::ComputeHashDistribution(TArray<int>& dHashDistribution) // NONMATCHING: anonymous scope compiled as code.cpp
	{
		for (int i = 0; i < Size; ++i)
		{
			int numCollisionsInThisSlot = 0;
			for (TStrHashNode* n = m_Nodes[i]; n; n = n->m_Next)
				++numCollisionsInThisSlot;
			dHashDistribution.Add(numCollisionsInThisSlot);
		}
	}





























	template <int Size>
	unsigned int TStrHashTable<Size>::ComputeHash(const char* str, unsigned int& length) const // NONMATCHING: anonymous scope compiled as code.cpp
	{
		length = 1;
		unsigned int hash = *str ^ 0x24955664;

		while (*++str)
		{
			hash += (length + *str) << ((length & 7) * 4);
			++length;
		}
		return hash;
	}

	template <int Size>
	TStrHashNode** TStrHashTable<Size>::Find(const char* str, unsigned int& length, bool requiredToBeInList) const // NONMATCHING: anonymous scope compiled as code.cpp
	{
		if (!*str)
		{
			length = 0;
			return &m_EmptyString;
		}

		const TStrHashNode* strNode;
		if (requiredToBeInList)
			strNode = TStrHashNode::FromString(const_cast<char*>(str));

		unsigned int hash = ComputeHash(str, length);

		TStrHashNode** p = &m_Nodes[hash % Size];


		while (*p)
		{
			if (requiredToBeInList)
			{
				if (strNode == *p)
					return p;
			}
			else
			{




				if (length == (*p)->m_Length && !StrCmp((*p)->m_Value, str))
					return p;
			}
			p = &(*p)->m_Next;
		}




		return p;

	}

	typedef TStrHashTable<7001> TStringTable;

	inline TStringTable* CreateHashTable()
	{
		IStandard->base.MemCat_SetStrings(true);
		TStringTable* table = new TStringTable;
		IStandard->base.MemCat_SetStrings(false);
		return table;
	}

	inline TStringTable& TheHashTable()
	{
		static TStringTable* t = CreateHashTable();
		return *t;
	}
}







void QueryStringAllocs(int& output, bool clear) // NONMATCHING: anonymous hash table guard uses code.cpp scope
{
	TStringTable& table = TheHashTable();
	output = table.m_AllocCounter;
	if (clear)
		table.m_AllocCounter = 0;
}


char* RegisterString(const char* str) // NONMATCHING: anonymous Insert scope and empty string relocation differ
{
	char* result = TheHashTable().Insert(str ? str : "");












	return result;
}




void AddStringRef(char* str) // NONMATCHING: refcount load reused across guard
{
	if (TStrHashNode::FromString(str)->m_RefCount)
		++TStrHashNode::FromString(str)->m_RefCount;
}



void UnregisterString(char* str) // NONMATCHING: anonymous Erase and guard scope differ
{


	if (TStrHashNode::FromString(str)->m_RefCount)
		TheHashTable().Erase(TStrHashNode::FromString(str));
}



void ClearStringUseCounts() // NONMATCHING: anonymous hash table and guard scope differ
{
	TheHashTable().ClearStringUseCounts();
}

struct TStrEntry
{
	int count;
	int useCount;
	const char* pString;

	TStrEntry(int refs, int uses, const char* str)
		: count(refs), useCount(uses), pString(str) { }
};






static int L_CompareEntry(const TStrEntry* p1, const TStrEntry* p2)
{
	if (p1->useCount > p2->useCount)
		return -1;
	if (p1->useCount < p2->useCount)
		return 1;
	if (p1->count > p2->count)
		return -1;
	if (p1->count < p2->count)
		return 1;
	return StrICmp(p1->pString, p2->pString);
}

void LogStrings() // NONMATCHING: anonymous hash methods and logging loop rows differ
{
	TStringTable& table = TheHashTable();

	TArray<const char*> dString;
	table.AccumulateNames(dString);

	TArray<int> dCount;
	table.AccumulateRefCounts(dCount);

	TArray<int> dUseCount;
	table.AccumulateUseCounts(dUseCount);

	TArray<int> dHashDistribution;
	table.ComputeHashDistribution(dHashDistribution);

	TArray<TStrEntry> dEntry;
	for (int i = 0, end = dString.Length(); i != end; ++i)
		dEntry.Add(TStrEntry(dCount[i], dUseCount[i], dString[i]));





	dEntry.Sort(L_CompareEntry);



	for (int i = 0, end = dEntry.Length(); i != end; ++i)
	{
		int len = StrLen(dEntry[i].pString);

		TStrHashNode::ComputeRawMemorySize(len);
	}









	dEntry.Sort(L_CompareEntry); // QUIRK: both sorts and the empty logging loops survive in this build.
	for (int i = 0; i != dEntry.Length(); ++i) ;

	for (int i = 0; i != dHashDistribution.Length(); ++i) ;

}
}
