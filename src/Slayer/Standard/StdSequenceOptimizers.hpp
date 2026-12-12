#ifndef STDSEQUENCEOPTIMIZERS_HPP
#define STDSEQUENCEOPTIMIZERS_HPP

#include "IsPOD.h"

namespace opt
{
	namespace detail
	{
		// The element type behind a sequence position. Its name is not recorded; ValueOf is invented.
		template <class Iter> struct ValueOf;
		template <class T> struct ValueOf<T*> { typedef T Type; };






































































































		template <class In>
		inline void DestroyOpt(In first, In last, IsPODTag<false>)
		{
			typedef typename ValueOf<In>::Type T;
			for (; first != last; ++first)
				first->~T();
		}

		template <class In>
		inline void DestroyOpt(In, In, IsPODTag<true>)
		{
		}
	}
}

#endif
