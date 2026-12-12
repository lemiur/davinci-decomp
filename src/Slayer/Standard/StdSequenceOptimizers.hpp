#ifndef STDSEQUENCEOPTIMIZERS_HPP
#define STDSEQUENCEOPTIMIZERS_HPP

#include "IsPOD.h"
#include "stdMemory.h"
#include "StdPlacementNew.h"

namespace opt
{
	namespace detail
	{
		// ValueOf is an inferred name for the element type trait.
		template <class Iter> struct ValueOf;
		template <class T> struct ValueOf<T*> { typedef T Type; };

		template <class In, class Out>
		inline void MoveOpt(In first, In last, Out where, IsPODTag<true>)
		{
			MemCpy(where, first, (last - first) * sizeof(*first));
		}





















		template <class In, class Out>
		inline void MoveOpt(In first, In last, Out where, IsPODTag<false>)
		{
			typedef typename ValueOf<In>::Type T;

			for (; first != last; ++first, ++where)
			{
				placement_new<T>(where, *first);
				first->~T();
			}
		}

		template <class In, class Out>
		inline void MoveBackwardsOpt(In first, In last, Out newLast, IsPODTag<true>)
		{
			int count = last - first;
			if (count)
				MemMove(newLast - count, first, count * sizeof(*first));
		}














		template <class In, class Out>
		inline void MoveBackwardsOpt(In first, In last, Out newLast, IsPODTag<false>)
		{
			typedef typename ValueOf<In>::Type T;

			while (first != last)
			{
				--newLast;
				--last;
				placement_new<T>(newLast, *last);
				last->~T();
			}
		}



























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
