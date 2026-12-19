#ifndef STDHASHSTRING_H
#define STDHASHSTRING_H
#include "stdMemory.h"
#include "StdDynArray.h"
template <class T> class THashNode
{
public:
	T m_lpData;
	const char* m_lpszKey;
	THashNode* m_lpNext;
	THashNode* m_lpPrev;
	THashNode();
};
template <class T> THashNode<T>::THashNode()
	: m_lpszKey(0), m_lpNext(0), m_lpPrev(0)
{


}
template <class T> class THashAllocator
{
	THashNode<T>* m_dNodeAlloc;
	THashNode<T>* m_pFreeList;
	int m_preallocCount;
	int m_nAllocated;
public:
	~THashAllocator();
	THashNode<T>* Allocate();
	THashNode<T>* Free(THashNode<T>* pNode);
	THashAllocator(int count)
	{

		m_preallocCount = count > 0 ? count : 1;
		m_nAllocated = 0;

		m_dNodeAlloc = new THashNode<T>[m_preallocCount];
		m_pFreeList = m_dNodeAlloc;









		int listEnd = m_preallocCount - 1;


		m_pFreeList[0].m_lpPrev = 0;
		m_pFreeList[0].m_lpNext = &m_pFreeList[1];


		for (int i = 1; i < listEnd; ++i)
		{
			m_pFreeList[i].m_lpPrev = &m_pFreeList[i - 1];
			m_pFreeList[i].m_lpNext = &m_pFreeList[i + 1];
		}


		m_pFreeList[listEnd].m_lpPrev = &m_pFreeList[listEnd - 1]; // QUIRK: a one-node list links back to the slot before the allocation.
		m_pFreeList[listEnd].m_lpNext = 0;
	}
};
template <class T> inline THashAllocator<T>::~THashAllocator()
{
	delete[] m_dNodeAlloc;
}

// Allocate -- Take a node from the allocator free list.
template <class T>
THashNode<T>* THashAllocator<T>::Allocate()
{
	++m_nAllocated;
	THashNode<T>* pRet = m_pFreeList;

	m_pFreeList = m_pFreeList->m_lpNext;
	if (m_pFreeList)
		m_pFreeList->m_lpPrev = 0;
	pRet->m_lpNext = 0;


	return pRet;
}
// Free -- Return a node to the free list and give the caller its former successor.
template <class T> inline THashNode<T>* THashAllocator<T>::Free(THashNode<T>* pNode)
{
	THashNode<T>* pNext = pNode->m_lpNext;
	pNode->m_lpPrev = 0;
	pNode->m_lpNext = m_pFreeList;
	if (m_pFreeList) m_pFreeList->m_lpPrev = pNode;
	m_pFreeList = pNode;
	--m_nAllocated;
	return pNext;
}
template <class T, int N = 37> class THashString
{
public:
	int m_iSize;
private:
	THashNode<T>* m_rglpNodes[N];
	bool m_copyStrings, m_bDeleteAllocator, m_hashPointersOnly; THashAllocator<T>* m_pAllocator;
public:
	THashString(bool copyStrings = true, THashAllocator<T>* pAllocator = 0); virtual ~THashString();
	THashString(bool copyStrings, int preallocCount); void SetHashPointersOnly(bool enabled);
	unsigned int HashKey(const char* key) const; bool Compare(const char* val1, const char* val2) const;
	T Find(const char* key) const; bool Find(T*& outData, const char* key) const; bool Find(T& outData, const char* key) const;
	void Insert(const char* key, T data); void Remove(const char* key); inline void Clear(); void ClearAndDelete();
	void AccumulateNames(TArray<const char*>& names) const; void AccumulateData(TArray<T>& values) const;
};
template <class T, int N> inline THashString<T, N>::THashString(bool copyStrings, THashAllocator<T>* pAllocator)
	: m_iSize(N)
{

	m_copyStrings = copyStrings;
	MemSet(m_rglpNodes, 0, sizeof(m_rglpNodes));

	m_pAllocator = pAllocator;
	m_bDeleteAllocator = false;
	m_hashPointersOnly = false;
}

template <class T, int N> inline THashString<T, N>::THashString(bool copyStrings, int preallocCount) : m_iSize(N)
{
	m_copyStrings = copyStrings;
	MemSet(m_rglpNodes, 0, sizeof(m_rglpNodes));
	if (!preallocCount)
		m_pAllocator = 0;
	else
		m_pAllocator = new THashAllocator<T>(preallocCount);
	m_bDeleteAllocator = true;
	m_hashPointersOnly = false;
}
template <class T, int N> inline void THashString<T, N>::SetHashPointersOnly(bool enabled) { m_hashPointersOnly = enabled; }

// ~THashString -- Clear the buckets and release the allocator if owned.
template <class T, int N>
inline THashString<T, N>::~THashString()
{
	Clear();

	if (m_bDeleteAllocator)
	{
		delete m_pAllocator;
	}
}














// The profiler instantiates the whole table. Integer IDs have no pointees.
template <> inline void THashString<int, 101>::ClearAndDelete() { Clear(); }






// HashLower -- Fold an ASCII uppercase byte for case-insensitive hashing.
static inline unsigned char HashLower(const unsigned char* p)
{
	return (*p >= 'A' && *p <= 'Z') ? *p + ('a' - 'A') : *p;
}








// HashKey
template <class T, int N>
inline unsigned int THashString<T, N>::HashKey(const char* lpszKey) const
{
	if (m_hashPointersOnly)
		return reinterpret_cast<unsigned int>(lpszKey) % N;


	int iHash;
	const unsigned char* lpszTmp = reinterpret_cast<const unsigned char*>(lpszKey);


	for (iHash = 0; *lpszTmp != 0; ++lpszTmp)
	{

		iHash = ((iHash << 5) + HashLower(lpszTmp)) % N;
	}

	return iHash;
}
// Compare
template <class T, int N> inline bool THashString<T, N>::Compare(const char* val1, const char* val2) const
{
	if (m_hashPointersOnly) return val1 == val2;

	return StrICmp(val1, val2) == 0;
}

// Find -- Return the value associated with the first matching key.
template <class T, int N> inline T THashString<T, N>::Find(const char* lpszKey) const
{
	THashNode<T>* lpNode = m_rglpNodes[HashKey(lpszKey)];
	while (lpNode)
	{
		if (Compare(lpNode->m_lpszKey, lpszKey))
			return lpNode->m_lpData;
		lpNode = lpNode->m_lpNext;
	}
	return T();
}








// Find -- Expose the stored value by address for in-place updates.
template <class T, int N> inline bool THashString<T, N>::Find(T*& outData, const char* lpszKey) const
{



	THashNode<T>* lpNode = m_rglpNodes[HashKey(lpszKey)];
	while (lpNode)
	{

		if (Compare(lpNode->m_lpszKey, lpszKey))
		{
			outData = &lpNode->m_lpData;
			return true;
		}

		lpNode = lpNode->m_lpNext;
	}
	return false;


}

// Remove -- Unlink the first matching node from its bucket.
template <class T, int N> inline void THashString<T, N>::Remove(const char* lpszKey)
{
	int iHash = HashKey(lpszKey);
	THashNode<T>* lpNode = m_rglpNodes[iHash];
	while (lpNode)
	{
		if (Compare(lpNode->m_lpszKey, lpszKey))
		{
			if (lpNode->m_lpPrev)
				lpNode->m_lpPrev->m_lpNext = lpNode->m_lpNext;
			if (lpNode->m_lpNext)
				lpNode->m_lpNext->m_lpPrev = lpNode->m_lpPrev;
			if (m_rglpNodes[iHash] == lpNode)
				m_rglpNodes[iHash] = lpNode->m_lpNext;
			if (m_copyStrings)
				delete[] lpNode->m_lpszKey;
			delete lpNode;
			return;
		}
		lpNode = lpNode->m_lpNext;
	}
}





















// Insert -- Append a node to its bucket and copy the key if requested.
template <class T, int N> inline void THashString<T, N>::Insert(const char* lpszKey, T lpData)
{
	THashNode<T>* lpNode;



	int iHash = HashKey(lpszKey);
	THashNode<T>* pNewNode;

	if (m_pAllocator)
		pNewNode = m_pAllocator->Allocate();
	else
		pNewNode = new THashNode<T>;

	if (!m_rglpNodes[iHash])
	{

		m_rglpNodes[iHash] = pNewNode;
		lpNode = m_rglpNodes[iHash];
	}
	else
	{


		lpNode = m_rglpNodes[iHash];
		while (lpNode->m_lpNext)
		{
			lpNode = lpNode->m_lpNext;
		}


		lpNode->m_lpNext = pNewNode;
		lpNode->m_lpNext->m_lpPrev = lpNode;
		lpNode = lpNode->m_lpNext;
	}

	lpNode->m_lpData = lpData;
	if (m_copyStrings)
	{
		lpNode->m_lpszKey = new char[StrLen(lpszKey) + 1];
		StrCpy(const_cast<char*>(lpNode->m_lpszKey), lpszKey);
	}
	else
		lpNode->m_lpszKey = lpszKey;
}











// Clear -- Release nodes and owned key strings.
template <class T, int N> inline void THashString<T, N>::Clear()
{
	THashNode<T>* lpNode;
	THashNode<T>* lpTemp;
	for (int i = 0; i < m_iSize; ++i)
	{
		lpNode = m_rglpNodes[i];

		while (lpNode)
		{
			lpTemp = lpNode->m_lpNext;

			if (m_copyStrings)
				delete[] lpNode->m_lpszKey;

			if (m_pAllocator)
				m_pAllocator->Free(lpNode);
			else
				delete lpNode;

			lpNode = lpTemp;
		}

		m_rglpNodes[i] = 0;
	}
}
// ClearAndDelete -- Delete each pointed-to value before releasing its node.
template <class T, int N> inline void THashString<T, N>::ClearAndDelete()
{
	THashNode<T>* lpNode;
	THashNode<T>* lpTemp;
	for (int i = 0; i < m_iSize; ++i)
	{
		lpNode = m_rglpNodes[i];

		while (lpNode)
		{
			lpTemp = lpNode->m_lpNext;

			delete lpNode->m_lpData;

			if (m_copyStrings)
				delete[] lpNode->m_lpszKey;

			if (m_pAllocator)
				m_pAllocator->Free(lpNode);
			else
				delete lpNode;

			lpNode = lpTemp;
		}

		m_rglpNodes[i] = 0;
	}
}

// AccumulateNames -- Append borrowed keys in bucket order.
template <class T, int N> inline void THashString<T, N>::AccumulateNames(TArray<const char*>& names) const
{
	for (int i = 0; i < N; ++i)
		for (THashNode<T>* lpNode = m_rglpNodes[i]; lpNode; lpNode = lpNode->m_lpNext)
			names.Add(lpNode->m_lpszKey);
}

// AccumulateData
template <class T, int N> inline void THashString<T, N>::AccumulateData(TArray<T>& values) const
{
	for (int i = 0; i < N; ++i)
		for (THashNode<T>* lpNode = m_rglpNodes[i]; lpNode; lpNode = lpNode->m_lpNext)
			values.Add(lpNode->m_lpData);
}


// Find -- Copy out the value stored under the first matching key.
template <class T, int N> inline bool THashString<T, N>::Find(T& outData, const char* lpszKey) const
{
	THashNode<T>* lpNode = m_rglpNodes[HashKey(lpszKey)];
	while (lpNode)
	{
		if (Compare(lpNode->m_lpszKey, lpszKey))
		{
			outData = lpNode->m_lpData;
			return true;
		}
		lpNode = lpNode->m_lpNext;
	}
	return false;
}

#endif
