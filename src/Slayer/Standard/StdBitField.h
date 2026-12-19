#ifndef STDBITFIELD_H
#define STDBITFIELD_H

#include "stdMemory.h"

#define GET_ARRAY_INDEX (bit >> 5)
#define GET_NUMBER_OF_ARRAY_ELEMENTS (sizeof(m_pBits) / sizeof(m_pBits[0]))

// TBitField -- N flags packed 32 to a word: character categories, collision masks. SHH's StdBitField.h has the
// same lines from the bit constructor (37) on; the class and the other constructors are from DVC's debug info.
template <int N> class TBitField
{
public:
	unsigned int m_pBits[(N + 31) / 32];

	TBitField();
	TBitField(const TBitField& src);
	TBitField(unsigned int a);
	TBitField& operator=(const TBitField& src);
	bool IsSet(unsigned int bit) const;
	bool IsSet(const TBitField& category) const;
	bool IsSetAll(const TBitField& category) const;
	void Set(unsigned int bit);
	void Unset(unsigned int bit);
};
template <int N> inline TBitField<N>::TBitField()
{
	MemSet(m_pBits, 0, sizeof(m_pBits));
}

template <int N> inline TBitField<N>::TBitField(const TBitField& src)
{
	for (unsigned int n = 0; n < GET_NUMBER_OF_ARRAY_ELEMENTS; n++)
		m_pBits[n] = src.m_pBits[n];
}
template <int N>
TBitField<N>::TBitField(unsigned int a) { MemSet(m_pBits, 0, sizeof(m_pBits)); Set(a); }









template <int N> inline TBitField<N>& TBitField<N>::operator=(const TBitField& src)
{
	for (unsigned int n = 0; n < GET_NUMBER_OF_ARRAY_ELEMENTS; n++)
		m_pBits[n] = src.m_pBits[n];
	return *this;
}


template <int N>
inline bool TBitField<N>::IsSet(unsigned int bit) const
{
	return (m_pBits[GET_ARRAY_INDEX] & (1 << (bit & 31))) != 0;
}







template <int N>
inline bool TBitField<N>::IsSet(const TBitField& category) const
{
	for (unsigned int i = 0; i < GET_NUMBER_OF_ARRAY_ELEMENTS; ++i)
	{
		if (m_pBits[i] & category.m_pBits[i])
			return true;
	}
	return false;
}


template <int N>
inline bool TBitField<N>::IsSetAll(const TBitField& category) const
{
	for (unsigned int i = 0; i < GET_NUMBER_OF_ARRAY_ELEMENTS; ++i)
	{
		if ((m_pBits[i] & category.m_pBits[i]) != category.m_pBits[i])
			return false;
	}
	return true;
}



template <int N>
inline void TBitField<N>::Set(unsigned int bit)
{
	m_pBits[GET_ARRAY_INDEX] |= (1 << (bit & 31));
}






































template <int N>
inline void TBitField<N>::Unset(unsigned int bit)
{
	m_pBits[GET_ARRAY_INDEX] &= ~(1 << (bit & 31));
}

#undef GET_ARRAY_INDEX
#undef GET_NUMBER_OF_ARRAY_ELEMENTS

#endif
