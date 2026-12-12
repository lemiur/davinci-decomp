#include "StdBitArray.h"

// Fields are stored most significant bit first.
unsigned int GetBits(const unsigned char* pBits, int bitOffs, int bitLength)
{
	unsigned int value = 0;


	pBits += bitOffs >> 3;
	bitOffs &= 7;


	if (bitOffs)
	{
		if (bitLength + bitOffs < 8)
		{

			unsigned char get = *pBits++;


			unsigned char getMask = (1 << bitLength) - 1;
			getMask <<= 8 - bitLength - bitOffs;


			value = get & getMask;

			value >>= 8 - bitLength - bitOffs;
			bitLength = 0;
		}
		else
		{
			int bitCount = 8 - bitOffs;
			bitLength -= bitCount;


			unsigned char get = *pBits++;





			value = get & (unsigned char)((1 << bitCount) - 1);
		}
	}


	while (bitLength >= 8) {
		value <<= 8;
		value |= *pBits++;
		bitLength -= 8;
	}


	if (bitLength)
	{


		unsigned char get = *pBits++;
		get >>= 8 - bitLength;




		value <<= bitLength;
		value |= get & (unsigned char)((1 << bitLength) - 1);
	}

	return value;
}






















void SetBits(unsigned char* pBits, int bitOffs, int bitLength, unsigned int value)
{
	value <<= 32 - bitLength;







	pBits += bitOffs >> 3;
	bitOffs &= 7;



	if (bitOffs)
	{
		if (bitLength + bitOffs < 8)
		{




			unsigned char setMask = (1 << bitLength) - 1;
			setMask <<= 8 - bitLength - bitOffs;


			unsigned char set = value >> (32 - bitLength - (8 - bitLength - bitOffs));

			*pBits = (*pBits & (unsigned char)(setMask ^ 0xff)) | (set & setMask);
			++pBits;
			bitLength = 0;
		}
		else
		{
			int bitCount = 8 - bitOffs;
			bitLength -= bitCount;


			unsigned char set = value >> (32 - bitCount);
			value <<= bitCount;






			unsigned char setMask = (1 << bitCount) - 1;
			*pBits = (*pBits & (unsigned char)(setMask ^ 0xff)) | (set & setMask);
			++pBits;
		}
	}

	while (bitLength >= 8) {
		*pBits++ = value >> 24;
		value <<= 8;
		bitLength -= 8;
	}


	if (bitLength)
	{


		unsigned char set = value >> (32 - bitLength);

		set <<= 8 - bitLength;


		unsigned char setMask = (1 << bitLength) - 1;
		setMask <<= 8 - bitLength;




		*pBits = (*pBits & (unsigned char)(setMask ^ 0xff)) | (set & setMask);
	}


}
