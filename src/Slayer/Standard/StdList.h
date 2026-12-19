#ifndef STDLIST_H
#define STDLIST_H



































































































































































































































































































































































































































































































































































































// TDList -- doubly linked list with a virtual Serialize (its vptr follows pHead and pTail).
template <class T> struct TNodeD_
{
	TNodeD_<T>* pNext;
	TNodeD_<T>* pPrev;
	T item;
};

template <class T>
class TDList
{
public:
	typedef TNodeD_<T> TNode;
	class iterator
	{
	public:
		TNode* pNode;
		iterator() : pNode(0) {}
		iterator(const iterator& iIterator) : pNode(iIterator.pNode) {}
		iterator(TNode* _pNode) : pNode(_pNode) {}
		T operator*() const { return pNode->item; }
		T* operator&() const { return &pNode->item; }

		iterator operator++() { pNode = pNode->pNext; return *this; }
		iterator operator--() { pNode = pNode->pPrev; return *this; }

		int operator==(iterator iIterator) const { return pNode == iIterator.pNode; }
		int operator!=(iterator iIterator) const { return pNode != iIterator.pNode; }
	};

	TNode* pHead;
	TNode* pTail;

	TDList() { pHead = pTail = 0; }
	TDList(const TDList<T>& aList);
	~TDList() { Clear(); }

	void Clear();
	void ClearAndDelete();
	bool IsEmpty() const { return pHead == 0; }
	const T& GetFirstItem() const { return pHead->item; }
	const T& GetLastItem() const { return pTail->item; }
	T ExtractFirstItem();
	T ExtractLastItem();
	TNode* GetNodeOf(const T& item) const { for (TNode* pNode = pHead; pNode; pNode = pNode->pNext) if (pNode->item == item) return pNode; return 0; }
	int GetIndex(const T& item) const;
	bool Contains(const T& item) const;
	iterator Insert(iterator pos, const T& item);
	iterator Insert(iterator pos, iterator first, iterator last);
	iterator Insert(iterator pos, const TDList<T>& list);
	iterator Remove(iterator pos);
	iterator Remove(const T& item);
	void PushFront(const T& item);
	void PushBack(const T& item);
	void PopFront();
	void PopBack();
	int Length() const { int count = 0; for (TNode* pNode = pHead; pNode; pNode = pNode->pNext) ++count; return count; }

	virtual void Serialize(TArchive& aArchive);







	TDList<T>& operator=(const TDList<T>& aList) { Clear(); Insert(begin(), aList); return *this; }



	iterator Begin() const { return iterator(pHead); }
	iterator Last() const { return iterator(pTail); }
	iterator End() const { return iterator(); }



	iterator begin() const { return iterator(pHead); }
	iterator last() const { return iterator(pTail); }
	iterator end() const { return iterator(); }
};







template <class T> void TDList<T>::Serialize(TArchive& aArchive)
{
	aArchive.LabelBegin("TDList");



	if (aArchive.IsReading())
	{
		Clear();

		int count;
		aArchive << count;

		for (int i = 0; i < count; ++i)
		{
			T item;
			aArchive << item;
			PushBack(item);
		}
	}
	else
	{
		int length = 0;
		for (TNode* pNode = pHead; pNode; pNode = pNode->pNext)
			++length;

		aArchive << length;

		for (TNode* pNode2 = pHead; pNode2; pNode2 = pNode2->pNext)
			aArchive << pNode2->item;
	}

	aArchive.LabelEnd();
}












template <class T>
inline void TDList<T>::Clear()
{
	while (pHead)
	{
		pTail = pHead;
		pHead = pHead->pNext;
		delete pTail;
	}
	pHead = pTail = 0;
}

template <class T>
inline void TDList<T>::PushBack(const T& item)
{
	TNode* pNode = new TNode;
	pNode->pNext = 0;
	pNode->pPrev = pTail;
	pNode->item = item;
	if (pTail)
	{
		pTail->pNext = pNode;
		pTail = pNode;
	}
	else
		pTail = pHead = pNode;
}

template <class T>
inline typename TDList<T>::iterator TDList<T>::Remove(iterator iItem)
{
	if (iItem != end())
	{
		TNode* pNode = iItem.pNode;
		TNode* pNext = pNode->pNext;
		TNode* pPrev = pNode->pPrev;
		if (pNext)
			pNext->pPrev = pPrev;
		if (pPrev)
			pPrev->pNext = pNext;
		if (pHead == pNode)
			pHead = pNext;
		if (pTail == pNode)
			pTail = pPrev;
		delete pNode;
		iItem.pNode = pNext;
	}
	return iItem;
}

template <class T>
inline typename TDList<T>::iterator TDList<T>::Remove(const T& item)
{
	return Remove(iterator(GetNodeOf(item)));
}

template <class T>
inline int TDList<T>::GetIndex(const T& item) const
{
	int index = 0;
	for (TNode* pNode = pHead; pNode; pNode = pNode->pNext, ++index)
		if (pNode->item == item)
			return index;
	return -1;
}













































































template <class T>
inline typename TDList<T>::iterator TDList<T>::Insert(iterator pos, const T& item)
{
	TNode* pReturn = 0;

	if (pos == end())
	{
		PushBack(item);
		pReturn = pTail;
	}
	else
	{
		TNode* pNew = new TNode;
		TNode* pAfter = pos.pNode;

		pNew->pPrev = pAfter->pPrev;
		pNew->pNext = pAfter;
		pNew->item = item;

		pAfter->pPrev = pNew;

		if (pNew->pPrev)
		{
			pNew->pPrev->pNext = pNew;
		}
		else
		{
			pHead = pNew;
		}

		pReturn = pNew;
	}

	return iterator(pReturn);
}
template <class T> inline typename TDList<T>::iterator TDList<T>::Insert(iterator pos, iterator first, iterator last)
{
	for (; first != last; ++first)
	{
		Insert(pos, first.pNode->item);
	}

	return first;
}
template <class T> inline typename TDList<T>::iterator TDList<T>::Insert(iterator pos, const TDList<T>& list)
{
	return Insert(pos, list.begin(), list.end());
}


















































































































// TCircularArray -- A ring buffer that doubles when it fills. m_allocSize counts the elements held.
template <class T>
class TCircularArray
{
public:
	class iterator
	{
	public:
		iterator(const iterator& iter) { m_index = iter.m_index; m_container = iter.m_container; }
		iterator(const TCircularArray<T>* pBase, int index) : m_container(pBase), m_index(index) {}
		T& operator*() const { return m_container->m_buffer[m_index]; }
		T* operator->() const { return &m_container->m_buffer[m_index]; }
		iterator GetNext() const { return iterator(m_container, m_container->_NextIndex(m_index)); }
		bool operator!=(iterator iter) const { return m_index != iter.m_index; }
		iterator GetPrev() const { return iterator(m_container, m_container->_PrevIndex(m_index)); }
		iterator operator++() { m_index = m_container->_NextIndex(m_index); return *this; }
		iterator operator--() { m_index = m_container->_PrevIndex(m_index); return *this; }

		const TCircularArray<T>* m_container;
		int m_index;
	};

	TCircularArray(unsigned int size);
	~TCircularArray();
	bool Push(const T& value);
	void Pop() { if (!IsEmpty()) { m_head = _NextIndex(m_head); m_allocSize--; } }
	bool IsEmpty() const { return m_tail == m_head; }
	bool IsFull() const { return _NextIndex(m_tail) == m_head; }
	int GetSize() const { return m_allocSize; }

	void Expand(int size);
	void Copy(const TCircularArray<T>& source);
	TCircularArray<T>& operator=(const TCircularArray<T>& copy);









	iterator Begin() const { return iterator(this, m_head); }
	iterator End() const { return iterator(this, m_tail); }
	iterator First() const { return iterator(this, m_head); }
	iterator Last() const { return iterator(this, _PrevIndex(m_tail)); }

	unsigned int m_head;
	unsigned int m_tail;
	unsigned int m_size;
	unsigned int m_allocSize;
	T* m_buffer;

	unsigned int _NextIndex(unsigned int _el) const { if (_el >= m_size - 1) return 0; return _el + 1; }
	unsigned int _PrevIndex(unsigned int _el) const { if (_el == 0) return m_size - 1; return _el - 1; }
};








template <class T> inline TCircularArray<T>::TCircularArray(unsigned int size)
{
	m_size = size + 1;
	m_allocSize = 0;

	m_buffer = new T[m_size];

	m_head = 0; m_tail = 0;
}
template <class T> inline void TCircularArray<T>::Copy(const TCircularArray<T>& source)
{
	m_size = source.m_size; m_allocSize = source.m_allocSize; m_head = source.m_head; m_tail = source.m_tail;
	delete[] m_buffer; m_buffer = new T[m_size];
	for (unsigned int i = 0; i < m_size; i++) m_buffer[i] = source.m_buffer[i];
}
template <class T> TCircularArray<T>& TCircularArray<T>::operator=(const TCircularArray<T>& copy)
{
	Copy(copy);
	return *this;
}















template <class T> inline TCircularArray<T>::~TCircularArray()
{
	delete[] m_buffer;
}
template <class T> inline void TCircularArray<T>::Expand(int size)
{
	TCircularArray<T> temp(size);
	int i = 0;
	for (iterator it = Begin(); i < size && it != End(); i++, ++it)
		temp.Push(*it);



	*this = temp;
}
template <class T> bool TCircularArray<T>::Push(const T& value)
{
	if (IsFull())
		Expand(m_size * 2);
	m_buffer[m_tail] = value;
	m_tail = _NextIndex(m_tail);
	m_allocSize++;
	return true;
}




















































































































































































































































































































































































































































































































































































template <class T>
class TParticlePool
{ public:
	T* m_pMasterList;
	T* m_pFreeList;
	int m_nCount;
	int m_nActive;
	int m_nAllocated;
	int m_nFreed;
public:
	void Init(int nCount);
	void Clear();
	void Reset();
	T* GetArray();
	TParticlePool() : m_pMasterList(0), m_pFreeList(0), m_nCount(0), m_nActive(0), m_nAllocated(0), m_nFreed(0) {}
	~TParticlePool();
};
template <class T> TParticlePool<T>::~TParticlePool() { Clear(); }
template <class T> T* TParticlePool<T>::GetArray() { return m_pMasterList; }



template <class T> void TParticlePool<T>::Init(int nCount)
{
	Clear();


	m_nCount = nCount;
	if (!nCount)
	{
		m_pMasterList = 0;
	}
	else
	{
		m_pMasterList = new T[nCount];
		Reset();
	}

	m_pFreeList = m_pMasterList;
}

template <class T> inline void TParticlePool<T>::Clear()
{
	if (m_pMasterList)
		delete[] m_pMasterList;
	m_pMasterList = 0;
	m_pFreeList = 0;
	m_nCount = 0;
	m_nActive = 0;
	m_nAllocated = 0;
	m_nFreed = 0;
}

template <class T> inline void TParticlePool<T>::Reset()
{
	T* pList = m_pMasterList;
	for (int i = 0; i < m_nCount - 1; ++i)
		pList[i].SetNextIndex(i + 1);
	m_nActive = 0;
	m_nAllocated = 0;
	m_nFreed = 0;
	int last = m_nCount - 1;
	pList[last].SetNextIndex(0xffff);
}

#endif
