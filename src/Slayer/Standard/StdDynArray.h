#ifndef STDDYNARRAY_H
#define STDDYNARRAY_H

#include "StdDynArray.hpp"





































template <class T> class TArray : public detail::ArrayBase<T>::Type
{
	typedef typename detail::ArrayBase<T>::Type Base;
public:
	TArray() { }


	TArray(const TArray& other) : Base(other) { }












	bool RemoveItem(const T& value) { return Base::Remove(Base::Idx(value)); }







	using Base::Add;


	template <class In> void Add(In first, In last)
	{
		for (; first != last; ++first)
			Add(*first);
	}
};















template <class T>
inline bool operator==(const TArray<T>& left, const TArray<T>& right) { if (left.Length() != right.Length()) return false; for (int i = 0; i < left.Length(); ++i) if (left[i] != right[i]) return false; return true; }




template <class Container>
void ClearAndDelete(Container& c) { for (int i = 0; i < c.Length(); ++i) delete c[i]; c.Clear(); }



// Each archive direction closes its own array label after visiting the elements.
template <class T>
TArchive& operator<<(TArchive& ar, TArray<T>& a) { if (ar.IsReading()) { a.SetLength(detail::ReadArrayHeader(ar)); for (int i = 0; i < a.Length(); ++i) ar << a[i]; ar.LabelEnd(); } else { detail::WriteArrayHeader(ar, a); for (int i = 0; i < a.Length(); ++i) ar << a[i]; ar.LabelEnd(); } return ar; }

#endif
