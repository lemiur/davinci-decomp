#ifndef STDSEQUENCEOPTIMIZERS_H
#define STDSEQUENCEOPTIMIZERS_H

#include "IsPOD.h"
#include "StdSequenceOptimizers.hpp"

namespace opt
{






	template <class In> inline void Destroy(In first, In last) { detail::DestroyOpt(first, last, detail::IsPODTag<IsPOD<typename detail::ValueOf<In>::Type>::value>()); }

}

#endif
