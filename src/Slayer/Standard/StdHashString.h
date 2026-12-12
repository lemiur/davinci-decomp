#ifndef STDHASHSTRING_H
#define STDHASHSTRING_H
#include "stdMemory.h"
template <class T> class THashNode
{
public:
	T m_lpData;
	const char* m_lpszKey;
	THashNode* m_lpNext;
	THashNode* m_lpPrev;
	THashNode();
};
template <class T>
THashNode<T>::THashNode()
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
	void Free(THashNode<T>* node);
};



template <class T, int N> class THashString
{
	typedef THashNode<T> TNode;
	int m_iSize;
	TNode* m_rglpNodes[N];
	bool m_copyStrings;
	bool m_bDeleteAllocator;
	bool m_hashPointersOnly;
	THashAllocator<T>* m_pAllocator;
public:
	THashString(bool copyStrings, THashAllocator<T>* pAllocator);
	virtual ~THashString();
	void Clear();
	unsigned int HashKey(const char* lpszKey) const;
};














template <class T>
THashAllocator<T>::~THashAllocator()
{
	delete[] m_dNodeAlloc;
}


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
template <class T>
inline void THashAllocator<T>::Free(THashNode<T>* node)
{
	node->m_lpPrev = 0;
	node->m_lpNext = m_pFreeList;
	if (m_pFreeList)
		m_pFreeList->m_lpPrev = node;
	m_pFreeList = node;

	--m_nAllocated;
}














template <class T, int N>
THashString<T, N>::THashString(bool copyStrings, THashAllocator<T>* pAllocator)
	: m_iSize(N)
{

	m_copyStrings = copyStrings;
	MemSet(m_rglpNodes, 0, sizeof(m_rglpNodes));

	m_pAllocator = pAllocator;
	m_bDeleteAllocator = false;
	m_hashPointersOnly = false;
}















template <class T, int N>
THashString<T, N>::~THashString()
{
	Clear();

	if (m_bDeleteAllocator)
	{
		delete m_pAllocator;
	}
}























static inline unsigned char HashLower(const unsigned char* p)
{
	return (*p >= 'A' && *p <= 'Z') ? *p + ('a' - 'A') : *p;
}









template <class T, int N>
unsigned int THashString<T, N>::HashKey(const char* lpszKey) const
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
























































































































































template <class T, int N>
inline void THashString<T, N>::Clear()
{
	TNode* node;
	TNode* next;
	for (int i = 0; i < m_iSize; ++i)
	{
		node = m_rglpNodes[i];
		while (node)
		{
			next = node->m_lpNext;
			if (m_copyStrings)
				delete[] node->m_lpszKey;

			if (m_pAllocator)
				m_pAllocator->Free(node);
			else
				delete node;

			node = next;
		}

		m_rglpNodes[i] = 0;
	}


}

#endif
