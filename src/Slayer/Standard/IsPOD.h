// Which element types the sequence helpers (StdSequenceOptimizers) may treat as plain memory.
#ifndef ISPOD_H
#define ISPOD_H
class TMatrix4;
class TVector;
class TVector2;
class TRGB;
class TQuat;
namespace opt
{
	namespace detail
	{
		// The overload selector of the ...Opt helpers: retail's symbols name it IsPODTag<0> and IsPODTag<1>.
		template <bool> struct IsPODTag {};
	}

	// IsPOD itself never reaches the binary. The list follows the engine's later version (Silent Hill:
	// Homecoming) and is not yet checked against this build.
	template <class T> struct IsPOD { static const bool value = false; };
	template <class T> struct IsPOD<T*> { static const bool value = true; };
	template <> struct IsPOD<char> { static const bool value = true; };
	template <> struct IsPOD<unsigned char> { static const bool value = true; };
	template <> struct IsPOD<bool> { static const bool value = true; };
	template <> struct IsPOD<short> { static const bool value = true; };
	template <> struct IsPOD<unsigned short> { static const bool value = true; };
	template <> struct IsPOD<int> { static const bool value = true; };
	template <> struct IsPOD<unsigned int> { static const bool value = true; };
	template <> struct IsPOD<float> { static const bool value = true; };
	template <> struct IsPOD<double> { static const bool value = true; };
	// TRGB arrays use MemCpy for relocation and skip destruction.
	template <> struct IsPOD<TRGB> { static const bool value = true; };
	template <> struct IsPOD<TVector> { static const bool value = true; };
	template <> struct IsPOD<TVector2> { static const bool value = true; };
	template <> struct IsPOD<TMatrix4> { static const bool value = true; };
	template <> struct IsPOD<TQuat> { static const bool value = true; };
}

#endif
