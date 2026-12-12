#ifndef STDSEQUENCEOPTIMIZERS_H
#define STDSEQUENCEOPTIMIZERS_H

#include "IsPOD.h"
#include "StdSequenceOptimizers.hpp"

namespace opt
{
	template <class In, class Out> inline void Move(In first, In last, Out where) { detail::MoveOpt(first, last, where, detail::IsPODTag<IsPOD<typename detail::ValueOf<In>::Type>::value>()); }

	template <class In, class Out> inline void MoveBackwards(In first, In last, Out newLast)
	{ detail::MoveBackwardsOpt(first, last, newLast, detail::IsPODTag<IsPOD<typename detail::ValueOf<In>::Type>::value>()); }

	template <class In> inline void Destroy(In first, In last) { detail::DestroyOpt(first, last, detail::IsPODTag<IsPOD<typename detail::ValueOf<In>::Type>::value>()); }

}

#endif
