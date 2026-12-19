#ifndef STDSORTEDARRAY_H
#define STDSORTEDARRAY_H

// TArraySorted -- (key, data) pairs kept sorted by key and found by bisection.
template <class T, class Key>
struct TArraySorted
{
	struct TNode
	{
		Key key;
		T data;
	};

	TArraySorted();
	~TArraySorted() { delete[] datNode; }

	T& operator[](int pIdx) { return datNode[pIdx].data; }
	bool Get(const Key& pKey, T& data) const;
	T Get(int pIdx, Key& pKey) const;
	void Clear();
	int Add(const Key& pKey, const T& pData);
	void Add(const TArraySorted<T, Key>& other);
	bool Remove(int pIdx);
	bool RemoveKey(const Key& pKey)
	{
		int idx = SearchItem(pKey);
		if (idx == -1)
			return false;
		Remove(idx);
		return true;
	}
	bool Contains(const Key& pKey) const { return SearchItem(pKey) != -1; }
	int Length() const;
	int SearchItemIndex(const Key& pKey) const;

protected:
	int nNode;
	int maxNode;
	TNode* datNode;
	int SearchItem(const Key& pKey) const;
};










































































template <class T, class Key> inline TArraySorted<T, Key>::TArraySorted()
{
	maxNode = 0; nNode = 0; datNode = 0;

}



















template <class T, class Key> inline bool TArraySorted<T, Key>::Get(const Key& pKey, T& data) const
{
	int idx = SearchItem(pKey);
	if (idx == -1)
		return false;
	data = datNode[idx].data;
	return true;
}


template <class T, class Key> inline T TArraySorted<T, Key>::Get(int pIdx, Key& pKey) const
{
	pKey = datNode[pIdx].key;
	return datNode[pIdx].data;
}











template <class T, class Key> inline void TArraySorted<T, Key>::Clear() { nNode = 0; }


















template <class T, class Key> inline int TArraySorted<T, Key>::Add(const Key& pKey, const T& pData)
{
	if (nNode == maxNode)
	{
		int newMax = maxNode ? maxNode * 2 : 1;
		TNode* tmpNode = new TNode[newMax];
		for (int i = 0; i < nNode; ++i)
		{
			tmpNode[i].key = datNode[i].key;
			tmpNode[i].data = datNode[i].data;
		}
		delete[] datNode;
		datNode = tmpNode;
		maxNode = newMax;
	}

	int idx = SearchItemIndex(pKey);
	int i;
	for (i = nNode; i > idx; --i)
		datNode[i] = datNode[i - 1];

	datNode[i].key = pKey;
	datNode[i].data = pData;
	++nNode;
	return idx;
}


template <class T, class Key> inline void TArraySorted<T, Key>::Add(const TArraySorted<T, Key>& other)
{
	for (int i = other.Length() - 1; i >= 0; --i)
		Add(other.datNode[i].key, other.datNode[i].data);
}












template <class T, class Key> inline bool TArraySorted<T, Key>::Remove(int pIdx)
{
	--nNode;
	for (int i = pIdx; i < nNode; ++i)
		datNode[i] = datNode[i + 1];
	return true;
}








































template <class T, class Key> inline int TArraySorted<T, Key>::Length() const { return nNode; }









template <class T, class Key> inline int TArraySorted<T, Key>::SearchItem(const Key& pKey) const
{
	if (!nNode)
		return -1;
	if (datNode[nNode - 1].key < pKey)
		return -1;
	if (pKey < datNode[0].key)
		return -1;

	int l = 0;
	int r = nNode - 1;
	while (l <= r)
	{
		int m = (l + r) >> 1;

		if (pKey == datNode[m].key)
			return m;

		if (l == r)
			return -1;

		if (pKey < datNode[m].key)
		{
			r = m;
		}
		else if (datNode[m].key < pKey)
		{
			if (l == r - 1)
				++l;
			else
				l = m;
		}
	}

	return -1;
}
template <class T, class Key> inline int TArraySorted<T, Key>::SearchItemIndex(const Key& pKey) const
{
	if (!nNode)
		return 0;
	if (nNode == 1)
	{

		if (pKey < datNode[0].key || !(datNode[0].key < pKey))
			return 0;
		return 1;
	}

	if (pKey < datNode[0].key)
		return 0;
	if (datNode[nNode - 1].key < pKey)
		return nNode;

	int l = 0;
	int r = nNode - 1;
	while (l <= r)
	{
		int m = (l + r) >> 1;
		if (l == r)
			return l;

		if (pKey < datNode[m].key)
		{
			r = m;
		}
		else if (datNode[m].key < pKey)
		{
			if (l == r - 1)
				++l;
			else
				l = m;
		}
		else
		{
			return m;
		}
	}
	return r;
}

#endif
