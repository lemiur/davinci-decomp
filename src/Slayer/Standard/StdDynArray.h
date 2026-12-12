#ifndef STDDYNARRAY_H
#define STDDYNARRAY_H

#include "StdDynArray.hpp"





































template <class T> class TArray : public detail::ArrayBase<T>::Type
{
	typedef typename detail::ArrayBase<T>::Type Base;
public:
	TArray() { }


	TArray(const TArray& other) : Base(other) { }




















	int Add(const T& value) { return Base::Add(value); }
	void Add(const TArray& other) { Base::Add(other); }

	template <class In> void Add(In first, In last)
	{
		for (; first != last; ++first)
			Add(*first);
	}
};















template <class T>
inline bool operator==(const TArray<T>& left, const TArray<T>& right) { if (left.Length() != right.Length()) return false; for (int i = 0; i < left.Length(); ++i) if (left[i] != right[i]) return false; return true; }




template <class Container>
inline void ClearAndDelete(Container& c) { for (int i = 0; i < c.Length(); ++i) delete c[i]; c.Clear(); }




template <class T>
inline TArchive& operator<<(TArchive& archive, TArray<T>& array) // NONMATCHING: needs StdArchive.h serialization slots
{
	if (archive.IsReading())
	{
		array.SetLength(detail::ReadArrayHeader(archive));
		for (int i = 0; i < array.Length(); ++i)
			archive << array[i];
		archive.LabelEnd();
	}
	else
	{
		detail::WriteArrayHeader(archive, array);
		for (int i = 0; i < array.Length(); ++i)
			archive << array[i];
		archive.LabelEnd();
	}
	return archive;
}

#endif
