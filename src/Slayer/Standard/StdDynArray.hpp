#ifndef STDDYNARRAY_HPP
#define STDDYNARRAY_HPP

#include "StdSequenceOptimizers.h"

#include <stdlib.h>

#include "StdArchive.h"
template <class T> class TArray;

namespace detail
{
	template <class T> class TArrayImpl
	{
	public:
		TArrayImpl() : maxItem(0), nItem(0), pData(0) {}
		~TArrayImpl();
		TArrayImpl(const TArrayImpl& srcArray);
		TArrayImpl& operator=(const TArrayImpl& srcArray);

		void Clear();
		void Reset();
		bool IsEmpty() const;
		int Length() const;
		int AllocLength() const { return maxItem; }
		void SetLength(int nElement, const T& value = T());
		void Reserve(int lengthToReserve);
		void Compact();
		T* Begin();
		const T* Begin() const { return pData; }
		T* End();
		const T* End() const { return pData + nItem; }
		T& Front();
		const T& operator[](int _idx) const;
		T& operator[](int _idx);
		T* Data() { return pData; }
		const T* Data() const { return pData; }
		T& Back() { return pData[nItem - 1]; }
		int Add(const T& value);
		void Add(const TArrayImpl& other);
		template <class In> void Add(In first, In last);
		T* Insert(T* where, const T& value);
		void Erase(T* first, T* last);
		void InsertAtIndex(int slot, const T& value);
		bool Remove(int i);
		bool Remove(int i, int count);
		int Idx(const T& value) const;
		bool Contains(const T& value) const;
		bool FindItem(const T& value, int& index) const;
		void Sort(int (*proc)(const T*, const T*));
		void SetAllocLength(int nElement);
		void Push(T value) { Add(value); }
		T Pop();
	private:
		void Expand(int newCount = -1);
		static T* Allocate(int numElements);
		int maxItem;
		int nItem;
		T* pData;
	};









































































































































































	template <class T> inline TArrayImpl<T>::~TArrayImpl()
	{
		opt::Destroy(pData, pData + Length());
		operator delete[](pData);
	}



	template <class T> TArrayImpl<T>::TArrayImpl(const TArrayImpl& srcArray)
		: maxItem(0), nItem(0), pData(0)
	{






		Add(srcArray);



	}





	template <class T> TArrayImpl<T>& TArrayImpl<T>::operator=(const TArrayImpl& srcArray) // NONMATCHING: TBumpSphere and TString assignments inline nested array operations
	{

		if (maxItem >= srcArray.Length())
		{


			Erase(Begin(), End());
			for (const T* walk = srcArray.Begin(), *end = srcArray.End(); walk != end; ++walk)
				Add(*walk);
		}
		else
		{
			Reset();
			Add(srcArray);
		}

		return *this;
	}






	template <class T> inline void TArrayImpl<T>::Clear()
	{
		opt::Destroy(Begin(), End());
		nItem = 0;
	}






	template <class T> inline void TArrayImpl<T>::Reset()
	{
		opt::Destroy(Begin(), End());
		operator delete[](pData);
		nItem = maxItem = 0;
		pData = 0;
	}






























	template <class T> inline bool TArrayImpl<T>::IsEmpty() const
	{
		return nItem == 0;
	}









	template <class T> inline int TArrayImpl<T>::Length() const { return nItem; }




	template <class T> void TArrayImpl<T>::SetLength(int nElement, const T& value) // NONMATCHING: the StdRPE TString instance inlines nested array operations
	{

		if (nElement < Length())
			Erase(Begin() + nElement, End());
		else if (nElement > Length())
		{
			if (nElement > maxItem)
				Expand(nElement);
			for (int i = nItem; i < nElement; ++i)
				placement_new<T>(pData + i, value);
			nItem = nElement;
		}
	}






	template <class T> inline void TArrayImpl<T>::Reserve(int lengthToReserve)
	{
		if (lengthToReserve > maxItem)
			SetAllocLength(lengthToReserve);
	}

















































	template <class T> inline T* TArrayImpl<T>::Begin() { return pData; }






	template <class T> inline T* TArrayImpl<T>::End()
	{
		return pData + Length();
	}





























	template <class T> inline T& TArrayImpl<T>::Front() { return *pData; }

















	template <class T> inline const T& TArrayImpl<T>::operator[](int _idx) const
	{
		return pData[_idx];
	}







	template <class T> inline T& TArrayImpl<T>::operator[](int _idx)
	{
		return pData[_idx];
	}





	template <class T> int TArrayImpl<T>::Add(const T& value)
	{
		if (nItem == maxItem)
		{
			T tmpData(value);
			Expand();
			placement_new<T>(Begin() + nItem, tmpData);
		}
		else
		{
			placement_new<T>(Begin() + nItem, value);
		}
		return nItem++;
	}















	template <class T> void TArrayImpl<T>::Add(const TArrayImpl& other) // NONMATCHING: the StdRPE TString instance inlines nested array operations
	{
		Reserve(Length() + other.Length());
		Add(other.Begin(), other.End());
	}




	template <class T> template <class In>
	void TArrayImpl<T>::Add(In first, In last) // NONMATCHING: TString inlines the single-element Add
	{
		for (; first != last; ++first)
			Add(*first);
	}





	template <class T> T* TArrayImpl<T>::Insert(T* where, const T& value)
	{

		T copy(value);

		int diff = where - Begin();
		if (nItem == maxItem)
			Expand();
		where = Begin() + diff;

		opt::MoveBackwards(where, End(), End() + 1);
		placement_new<T>(where, copy);
		++nItem;
		return where;
	}



































	template <class T> void TArrayImpl<T>::Erase(T* first, T* last)
	{
		if (first != last)
		{
			for (; last != End(); ++first, ++last)
				*first = *last;
			opt::Destroy(first, End());
			nItem = first - Begin();
		}
	}





	template <class T> void TArrayImpl<T>::Expand(int newCount) // NONMATCHING: SetAllocLength inlines for TBumpSphere
	{
		if (newCount == -1)
			maxItem = int(maxItem ? 1.0f + 1.5f * maxItem : 4.0f);
		else
			maxItem = newCount;
		SetAllocLength(maxItem);
	}





	template <class T> T* TArrayImpl<T>::Allocate(int numElements)
	{








		return numElements ? static_cast<T*>(operator new[](numElements * sizeof(T))) : 0;
	}



























	template <class T> inline void TArrayImpl<T>::InsertAtIndex(int slot, const T& value) { Insert(Begin() + slot, value); }






	template <class T> bool TArrayImpl<T>::Remove(int i) // NONMATCHING: the StdRPE TString instance inlines nested array operations
	{
		if (i < 0 || i >= nItem)
			return false;


		T* first = Begin() + i;

		Erase(first, first + 1);

		return true;
	}





	template <class T> bool TArrayImpl<T>::Remove(int i, int count)
	{
		if (i < 0 || i >= nItem)
			return false;
		if (i + count > nItem)
			count = nItem - i;


		T* first = Begin() + i;

		Erase(first, first + count);

		return true;
	}


	template <class T> inline T TArrayImpl<T>::Pop()
	{
		T* pEnd = End();
		T item = *(pEnd - 1);
		Erase(pEnd - 1, pEnd);
		return item;
	}






	template <class T> int TArrayImpl<T>::Idx(const T& value) const
	{
		for (int i = 0; i < nItem; ++i)
			if (pData[i] == value)
				return i;
		return -1;
	}





	template <class T> bool TArrayImpl<T>::Contains(const T& value) const
	{
		for (int i = 0; i < nItem; ++i)
			if (value == pData[i])
				return true;
		return false;
	}






	template <class T> bool TArrayImpl<T>::FindItem(const T& value, int& index) const
	{
		for (index = 0; index < nItem; ++index)
			if (value == pData[index]) return true;
		return false;
	}





	template <class T> void TArrayImpl<T>::SetAllocLength(int nElement) // NONMATCHING: TPropertyInstanceInfo inlines Allocate, TString and bump instances differ in move and erase inlining
	{
		if (nElement < nItem)
			Erase(Begin() + nElement, End());

		maxItem = nElement;
		T* pDst = Allocate(maxItem);
		opt::Move(Begin(), End(), pDst);
		operator delete[](pData);
		pData = pDst;
	}


	template <class T> inline void TArrayImpl<T>::Compact()
	{
		SetAllocLength(Length());
	}




















































	template <class T> void TArrayImpl<T>::Sort(int (*proc)(const T*, const T*))
	{
		qsort(pData, nItem, sizeof(T), reinterpret_cast<int (*)(const void*, const void*)>(proc));
	}

























































































	// The shared implementation uses signed storage of the same width.
	template <class T, int Size = sizeof(T)> struct PODStorage { typedef T Type; };
	template <class T> struct PODStorage<T, 1> { typedef char Type; };
	template <class T> struct PODStorage<T, 2> { typedef short Type; };
	template <class T> struct PODStorage<T, 4> { typedef int Type; };
	template <class T> struct PODStorage<T, 8> { typedef double Type; };








	template <class T> class TArrayImplPOD : public TArrayImpl<typename PODStorage<T>::Type>
	{
		typedef typename PODStorage<T>::Type Storage;
		typedef TArrayImpl<Storage> Base;

	public:
		TArrayImplPOD() { }


		TArrayImplPOD(const TArrayImplPOD& other) : Base(other) { }
		TArrayImplPOD& operator=(const TArrayImplPOD& other) { Base::operator=(other); return *this; }

		void Sort(int (*proc)(const T*, const T*))
		{
			qsort(Begin(), Length(), sizeof(T), reinterpret_cast<int (*)(const void*, const void*)>(proc));
		}


		void SetLength(int nElement, const T& value = T()) { Base::SetLength(nElement, reinterpret_cast<const Storage&>(value)); }

		T* Begin() { return reinterpret_cast<T*>(Base::Begin()); }
		const T* Begin() const { return reinterpret_cast<const T*>(Base::Begin()); }
		T* End() { return reinterpret_cast<T*>(Base::End()); }
		const T* End() const { return reinterpret_cast<const T*>(Base::End()); }
		T& Front() { return *Begin(); }
		T& Back() { return reinterpret_cast<T&>(Base::Back()); }

		T Pop()
		{
			Storage value = Base::Pop();
			return reinterpret_cast<const T&>(value);
		}
		const T& operator[](int i) const { return reinterpret_cast<const T&>(Base::operator[](i)); }
		T& operator[](int i) { return reinterpret_cast<T&>(Base::operator[](i)); }

		int Add(const T& value) { return Base::Add(reinterpret_cast<const Storage&>(value)); }

		void Add(const TArrayImplPOD& other) { Base::Add(other); }

		void Erase(T* first, T* last)
		{
			Base::Erase(reinterpret_cast<Storage*>(first), reinterpret_cast<Storage*>(last));
		}




		const T* Data() const { return reinterpret_cast<const T*>(Base::Data()); }
		T* Data() { return reinterpret_cast<T*>(Base::Data()); }

		void InsertAtIndex(int slot, const T& value) { Base::InsertAtIndex(slot, reinterpret_cast<const Storage&>(value)); }

		int Idx(const T& value) const { return Base::Idx(reinterpret_cast<const Storage&>(value)); }
		bool FindItem(const T& value, int& index) const { return Base::FindItem(reinterpret_cast<const Storage&>(value), index); }
		bool Contains(const T& value) const { return Base::Contains(reinterpret_cast<const Storage&>(value)); }
	};


	// The selector's name does not appear in the debug info.
	template <class T, bool = opt::IsPOD<T>::value> struct UsePODStorage { static const bool value = false; };
	template <class T> struct UsePODStorage<T, true> { static const bool value = true; };
	template <class T, bool = UsePODStorage<T>::value> struct ArrayBase { typedef TArrayImpl<T> Type; };
	template <class T> struct ArrayBase<T, true> { typedef TArrayImplPOD<T> Type; };

	inline int ReadArrayHeader(TArchive& archive);
	template <class T> void WriteArrayHeader(TArchive& archive, const TArray<T>& array);
}








































































































































































template <class T> void TrivialSerialize(TArchive& archive, TArray<T>& array) {
	if (archive.IsReading())
	{
		array.SetLength(detail::ReadArrayHeader(archive));
		if (array.Length() > 0)
			archive.Serialize(array.Data(), array.Length() * sizeof(T));
		archive.LabelEnd();
	}
	else
	{
		detail::WriteArrayHeader(archive, array);
		if (array.Length() > 0)
			archive.Serialize(array.Data(), array.Length() * sizeof(T));
		archive.LabelEnd();
	}
}









namespace detail
{
	inline int ReadArrayHeader(TArchive& archive)
	{
		archive.LabelBegin("TArray");
		int maxItem, nItem;
		archive << maxItem;
		archive << nItem;
		return nItem;
	}
}



namespace detail
{
	template <class T> void WriteArrayHeader(TArchive& archive, const TArray<T>& array)
	{

		archive.LabelBegin("TArray");
		int maxItem = array.AllocLength(); archive << maxItem;
		int nItem = array.Length(); archive << nItem;
	}
}

#endif
