#ifndef STDHASH_H
#define STDHASH_H
#include "StdDynArray.h"
#include "stdMemory.h"
template <class T> class THash
{
	struct THashNode
	{
		THashNode* pNext;
		unsigned int key;
		T object;
	};
public:
	THashNode** ppNode;
	unsigned int divisor;
	int nCount;
	class iterator
	{
	public:
		THash* pHash;
		THashNode* pNode;
		int nIndex;
		iterator() : pHash(0), pNode(0), nIndex(-1) {}
		iterator(THash* hash) : pHash(hash), pNode(0), nIndex(-1) { if (pHash) ++*this; }
		iterator(THash* hash, THashNode* node, int index);
		iterator(const iterator& i);
		T& second() const;
		iterator& operator++();
		bool operator==(iterator i) const;
		bool operator!=(iterator i) const;
	};
	THash(); explicit THash(unsigned int size) { divisor = 0; nCount = 0; ppNode = 0; SetDivisor(size); }
	~THash();
	iterator FindItem(unsigned int key);
	bool Insert(unsigned int key, T object);
	iterator begin() { return iterator(this); } iterator end();
	T Find(unsigned int key); bool Replace(unsigned int key, T object);
	bool Contains(unsigned int key) { return FindItem(key) != end(); }
	void Remove(unsigned int key);
	void Clear(); void SetDivisor(unsigned int size);
	void AccumulateData(TArray<T>& data) const;
};
template <class T> inline THash<T>::iterator::iterator(THash* hash, THashNode* node, int index) : pHash(hash), pNode(node), nIndex(index) {}
template <class T> inline THash<T>::iterator::iterator(const iterator& i) : pHash(i.pHash), pNode(i.pNode), nIndex(i.nIndex) {}

template <class T> T& THash<T>::iterator::second() const { return pNode->object; }

template <class T> inline typename THash<T>::iterator& THash<T>::iterator::operator++()
{
	if (pNode)
		pNode = pNode->pNext;
	if (!pNode)
	{
		for (++nIndex; nIndex < (int)pHash->divisor; ++nIndex)
		{
			pNode = pHash->ppNode[nIndex];
			if (pNode)
				break;
		}
	}
	if (!pNode)
		pHash = 0;
	return *this;
}












template <class T> bool THash<T>::iterator::operator==(iterator i) const { return pHash == i.pHash && pNode == i.pNode; }
template <class T> bool THash<T>::iterator::operator!=(iterator i) const { return pHash != i.pHash || pNode != i.pNode; }

template <class T> inline void THash<T>::Clear()
{
	for (unsigned int i = 0; i < divisor; ++i)
	{
		THashNode* pNode = ppNode[i];
		if (pNode)
		{
			while (pNode)
			{
				THashNode* pDelete = pNode;
				pNode = pNode->pNext;
				delete pDelete;
			}
			ppNode[i] = 0;
		}
	}
	nCount = 0;
}





template <class T> typename THash<T>::iterator THash<T>::end() { return iterator(0); }


template <class T> inline void THash<T>::AccumulateData(TArray<T>& data) const
{
	for (unsigned int i = 0; i < divisor; ++i)
		for (THashNode* pNode = ppNode[i]; pNode; pNode = pNode->pNext)
			data.Add(pNode->object);
}


template <class T> inline THash<T>::THash()
{
	divisor = 0;
	nCount = 0;
	ppNode = 0;
}

template <class T> inline void THash<T>::SetDivisor(unsigned int size)
{
	divisor = size;
	ppNode = new THashNode*[divisor];
	MemSet(ppNode, 0, divisor * sizeof(THashNode*));
	nCount = 0;
}

template <class T> inline THash<T>::~THash()
{
	for (unsigned int i = 0; i < divisor; ++i)
	{
		THashNode* pNode = ppNode[i];
		while (pNode)
		{
			THashNode* pNext = pNode->pNext;
			delete pNode;
			pNode = pNext;
		}
	}
	delete[] ppNode;
}











template <class T> inline bool THash<T>::Insert(unsigned int key, T object)
{
	unsigned int nIndex = key % divisor;
	THashNode* pNode = new THashNode;
	pNode->key = key;
	pNode->object = object;
	pNode->pNext = ppNode[nIndex];
	ppNode[nIndex] = pNode;
	++nCount;
	return true;
}

template <class T> inline void THash<T>::Remove(unsigned int key)
{
	unsigned int nIndex = key % divisor;
	THashNode* pPrev = 0;
	for (THashNode* pNode = ppNode[nIndex]; pNode; pNode = pNode->pNext)
	{
		if (pNode->key == key)
		{
			if (pPrev)
				pPrev->pNext = pNode->pNext;
			else
				ppNode[nIndex] = pNode->pNext;
			delete pNode;
			--nCount;
			break;
		}
		pPrev = pNode;
	}
}
template <class T> inline T THash<T>::Find(unsigned int key)
{
	iterator i = FindItem(key);
	return i == end() ? 0 : i.second();
}






















template <class T> typename THash<T>::iterator THash<T>::FindItem(unsigned int key)
{
	iterator i;
	unsigned int nIndex = key % divisor;

	for (THashNode* pNode = ppNode[nIndex]; pNode; pNode = pNode->pNext)
	{
		if (pNode->key == key)
		{
			i = iterator(this, pNode, nIndex);
		}
	}

	return i;
}




// Replace -- Store the object under the key, inserting a node if the key is new.
template <class T> inline bool THash<T>::Replace(unsigned int key, T object)
{
	bool bResult = false;
	iterator iItem = FindItem(key);
	if (iItem == end())
	{
		if (Insert(key, object))
			bResult = true;
	}
	else
	{
		iItem.second() = object;
		bResult = true;
	}
	return bResult;
}
#endif
