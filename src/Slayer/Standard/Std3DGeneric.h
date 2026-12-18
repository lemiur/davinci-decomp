#ifndef STD3DGENERIC_H
#define STD3DGENERIC_H

#include "StdMathBound.h"
#include "StdMathQuat.h"
#include "StdBitArray.h"
#include "StdIDString.h"
#include "StdDynArray.h"
const TIDString& BONE_GROUP_NAMES(int index);
void GetThresholdsFromQuality(unsigned char quality, float& tranErrorThreshold, float& rotErrorThreshold);
void PreLoadBoneScaleTable();

extern const unsigned char RotTable[14];
class TQuatRange;
typedef void (*TDecodeRot)(TQuat&, const TQuatRange&, const unsigned char*, int);
typedef void (*TDecodeTran)(TVector&, const TBoundBox&, const unsigned char*, int);

extern TDecodeRot g_DecodeRot[16];
extern TDecodeTran g_DecodeTran[16];
// Translation key strides indexed by precision minus two. Zero marks an unsupported format.
static const unsigned char ByteTable[] = { 2, 3, 0, 5, 0, 0, 8, 9, 0, 0, 0, 0, 0, 14 };
class TCompVector
{
public:
	unsigned char bits[4];
	void Set(TVector& v, TBoundBox& range);
};
// TCompVector::Set

inline TArchive& operator<<(TArchive& archive, TCompVector& V)
{
	archive.Serialize(&V, sizeof(V));
	return archive;
}












































void TCompVector::Set(TVector& v, TBoundBox& range)
{
	int val;



	val = (range.m_vMax.x != range.m_vMin.x) ? (int)((v.x - range.m_vMin.x) * 2047.0f / (range.m_vMax.x - range.m_vMin.x)) : 0;

	val = (val < 0) ? 0 : val;

	SetBits(bits, 0, 11, val > 2047 ? 2047 : val);




	val = (range.m_vMax.y != range.m_vMin.y) ? (int)((v.y - range.m_vMin.y) * 1023.0f / (range.m_vMax.y - range.m_vMin.y)) : 0;

	val = (val < 0) ? 0 : val;

	SetBits(bits, 11, 10, val > 1023 ? 1023 : val);




	val = (range.m_vMax.z != range.m_vMin.z) ? (int)((v.z - range.m_vMin.z) * 2047.0f / (range.m_vMax.z - range.m_vMin.z)) : 0;

	val = (val < 0) ? 0 : val;

	SetBits(bits, 21, 11, val > 2047 ? 2047 : val);
}






































































































































































































































































































































































































































































































// Rotation precision selects a key stride and a decoder.
class TRotPrecision
{
	unsigned char p;
public:
	TRotPrecision(unsigned char precision) { p = precision; }
	unsigned char Get() { return p; } // NONMATCHING: inline method not emitted without its callers
};













// Translation and rotation use separate precision tables.
class TTranPrecision
{
	unsigned char p;
public:
	TTranPrecision(unsigned char precision) { p = precision; }
	unsigned char Get() { return p; } // NONMATCHING: inline method not emitted without its callers
};






class TPrecisionInfo
{
public:
	unsigned char p;




	operator TRotPrecision() const
	{
		return TRotPrecision(p & 0x0f);
	}




	operator TTranPrecision() const
	{
		return TTranPrecision((p & 0xf0) >> 4);
	}
};






































// Each pair of bytes gives a base and span for one of x, y and z.
class TQuatRange
{
public:
	unsigned char r[6];






	// TQuatRange::ExpandFromRange -- Expand the first three components in place.
	void ExpandFromRange(TQuat& q) const
	{
		float base = (2.0f / 255.0f) * (unsigned int)r[0] - 1.0f;
		float range = (2.0f / 255.0f) * (unsigned int)r[1];
		q.x = base + 0.5f * (1.0f + q.x) * range;


		base = (2.0f / 255.0f) * (unsigned int)r[2] - 1.0f;
		range = (2.0f / 255.0f) * (unsigned int)r[3];
		q.y = base + 0.5f * (1.0f + q.y) * range;


		base = (2.0f / 255.0f) * (unsigned int)r[4] - 1.0f;
		range = (2.0f / 255.0f) * (unsigned int)r[5];
		q.z = base + 0.5f * (1.0f + q.z) * range;

	}
};
















































































































































































































































// Variable-length rotation record. Use the precision to advance between keys.
class TCompRotKey
{
public:
	unsigned char bits[1];
	// GetKeySize
	static int GetKeySize(TRotPrecision rotPrecision)
	{

		return RotTable[rotPrecision.Get() - 2];
	}

















	// CIN1 rotation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_FCIN1() const { return GetBits(bits, 0, 13); }
	unsigned int GetY_FCIN1() const { return GetBits(bits, 13, 13); }
	unsigned int GetZ_FCIN1() const { return GetBits(bits, 26, 14); }



	// CIN2 rotation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_FCIN2() const { return GetBits(bits, 0, 24); }
	unsigned int GetY_FCIN2() const { return GetBits(bits, 24, 24); }
	unsigned int GetZ_FCIN2() const { return GetBits(bits, 48, 24); }




























	// 11-byte rotation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_F11() const { return (((bits[0] << 8) | bits[1]) << 8) | bits[2]; }
	unsigned int GetY_F11() const { return (((bits[3] << 8) | bits[4]) << 8) | bits[5]; }
	unsigned int GetZ_F11() const { return (((bits[6] << 8) | bits[7]) << 8) | bits[8]; }

	// 10-byte rotation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_F10() const { return (((bits[0] << 8) | bits[1]) << 7) | ((unsigned int)bits[2] >> 1); }
	unsigned int GetY_F10() const { return ((((((bits[2] & 1) << 8) | bits[3]) << 8) | bits[4]) << 6) | (((unsigned int)bits[5] >> 2) & 0x3f); }
	unsigned int GetZ_F10() const { return ((((((bits[5] & 3) << 8) | bits[6]) << 8) | bits[7]) << 6) | (((unsigned int)bits[8] >> 2) & 0x3f); }



	// 8-byte rotation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_F8() const { return (bits[0] << 10) + (bits[1] << 2) + ((unsigned int)bits[2] >> 6); }
	unsigned int GetY_F8() const { return ((bits[2] & 0x3f) << 12) + (bits[3] << 4) + ((unsigned int)bits[4] >> 4); }
	unsigned int GetZ_F8() const { return ((bits[4] & 0x0f) << 14) + (bits[5] << 6) + ((unsigned int)bits[6] >> 2); }







	// 7-byte rotation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_F7() const { return (bits[0] << 7) + ((unsigned int)bits[1] >> 1); }
	unsigned int GetY_F7() const { return ((bits[1] & 1) << 14) + (bits[2] << 6) + ((unsigned int)bits[3] >> 2); }
	unsigned int GetZ_F7() const { return ((bits[3] & 3) << 14) + (bits[4] << 6) + ((unsigned int)bits[5] >> 2); }







	// 6-byte rotation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_F6() const { return (bits[0] << 4) + ((unsigned int)bits[1] >> 4); }
	unsigned int GetY_F6() const { return ((bits[1] & 0x0f) << 9) + (bits[2] << 1) + ((unsigned int)bits[3] >> 7); }
	unsigned int GetZ_F6() const { return ((bits[3] & 0x7f) << 6) + ((unsigned int)bits[4] >> 2); }







	// 4-byte rotation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_F4() const { return (unsigned int)bits[0] >> 1; }
	unsigned int GetY_F4() const { return ((bits[0] & 1) << 6) + ((unsigned int)bits[1] >> 2); }
	unsigned int GetZ_F4() const { return ((bits[1] & 3) << 6) + ((unsigned int)bits[2] >> 2); }







	// 3-byte rotation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_F3() const { return (unsigned int)bits[0] >> 4; }
	unsigned int GetY_F3() const { return ((bits[0] & 0x0f) << 1) + ((unsigned int)bits[1] >> 7); }
	unsigned int GetZ_F3() const { return ((unsigned int)bits[1] >> 2) & 0x1f; }













	// 2-byte rotation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_F2() const { return ((unsigned int)bits[0] >> 6) & 3; }
	unsigned int GetY_F2() const { return (bits[0] & 0x30u) >> 4; }
	unsigned int GetZ_F2() const { return (bits[0] & 0x0cu) >> 2; }















































































































































































































































































































































































	// TCompRotKey::GetRot -- Decode the rotation in the channel range.
	TQuat GetRot(TRotPrecision rotPrecision, const TQuatRange& range) // NONMATCHING: inline callers missing and range expansion differs
	{
		TQuat q;

		switch (rotPrecision.Get())
		{
		case 15:
			reinterpret_cast<unsigned char*>(&q)[0] = bits[0];
			reinterpret_cast<unsigned char*>(&q)[1] = bits[1];
			reinterpret_cast<unsigned char*>(&q)[2] = bits[2];
			reinterpret_cast<unsigned char*>(&q)[3] = bits[3];

			reinterpret_cast<unsigned char*>(&q)[4] = bits[4];
			reinterpret_cast<unsigned char*>(&q)[5] = bits[5];
			reinterpret_cast<unsigned char*>(&q)[6] = bits[6];
			reinterpret_cast<unsigned char*>(&q)[7] = bits[7];

			reinterpret_cast<unsigned char*>(&q)[8] = bits[8];
			reinterpret_cast<unsigned char*>(&q)[9] = bits[9];
			reinterpret_cast<unsigned char*>(&q)[10] = bits[10];
			reinterpret_cast<unsigned char*>(&q)[11] = bits[11];

			reinterpret_cast<unsigned char*>(&q)[12] = bits[12];
			reinterpret_cast<unsigned char*>(&q)[13] = bits[13];
			reinterpret_cast<unsigned char*>(&q)[14] = bits[14];
			reinterpret_cast<unsigned char*>(&q)[15] = bits[15];
			break;

		case 14:
			q.x = (2.0f / 8191.0f) * GetX_FCIN1() - 1.0f;
			q.y = (2.0f / 8191.0f) * GetY_FCIN1() - 1.0f;
			q.z = (2.0f / 16383.0f) * GetZ_FCIN1() - 1.0f;
			break;

		case 13:
			q.x = (2.0f / 16777215.0f) * GetX_FCIN2() - 1.0f;
			q.y = (2.0f / 16777215.0f) * GetY_FCIN2() - 1.0f;
			q.z = (2.0f / 16777215.0f) * GetZ_FCIN2() - 1.0f;
			break;

		case 11:
			q.x = (2.0f / 16777215.0f) * GetX_F11() - 1.0f;
			q.y = (2.0f / 16777215.0f) * GetY_F11() - 1.0f;
			q.z = (2.0f / 16777215.0f) * GetZ_F11() - 1.0f;
			break;

		case 10:
			q.x = (2.0f / 8388607.0f) * GetX_F10() - 1.0f;
			q.y = (2.0f / 8388607.0f) * GetY_F10() - 1.0f;
			q.z = (2.0f / 16777215.0f) * GetZ_F10() - 1.0f;
			break;

		case 8:
			q.x = (2.0f / 262143.0f) * GetX_F8() - 1.0f;
			q.y = (2.0f / 262143.0f) * GetY_F8() - 1.0f;
			q.z = (2.0f / 262143.0f) * GetZ_F8() - 1.0f;
			break;

		case 7:
			q.x = (2.0f / 32767.0f) * GetX_F7() - 1.0f;
			q.y = (2.0f / 32767.0f) * GetY_F7() - 1.0f;
			q.z = (2.0f / 65535.0f) * GetZ_F7() - 1.0f;
			break;

		case 6:
			q.x = (2.0f / 4095.0f) * GetX_F6() - 1.0f;
			q.y = (2.0f / 8191.0f) * GetY_F6() - 1.0f;
			q.z = (2.0f / 8191.0f) * GetZ_F6() - 1.0f;
			break;

		case 4:
			q.x = (2.0f / 127.0f) * GetX_F4() - 1.0f;
			q.y = (2.0f / 127.0f) * GetY_F4() - 1.0f;
			q.z = (2.0f / 255.0f) * GetZ_F4() - 1.0f;
			break;

		case 3:
			q.x = (2.0f / 15.0f) * GetX_F3() - 1.0f;
			q.y = (2.0f / 31.0f) * GetY_F3() - 1.0f;
			q.z = (2.0f / 31.0f) * GetZ_F3() - 1.0f;
			break;

		case 2:
			q.x = (2.0f / 3.0f) * GetX_F2() - 1.0f;
			q.y = (2.0f / 3.0f) * GetY_F2() - 1.0f;
			q.z = (2.0f / 3.0f) * GetZ_F2() - 1.0f;
			break;

		}

		// Expand the stored xyz and recover the positive root for w.

		range.ExpandFromRange(q);

		float a = 1.0f - q.x * q.x - q.y * q.y - q.z * q.z;
		if (a <= 0.0f)
			q.w = 0.0f;
		else
			q.w = MSqrt(a);

		return q;
	}

	unsigned short GetTime(TRotPrecision rotPrecision) const // NONMATCHING: inline method not emitted without its callers
	{



		if (rotPrecision.Get() == 15) return *reinterpret_cast<const unsigned short*>(&bits[16]);
		if (rotPrecision.Get() == 11) return (bits[rotPrecision.Get() - 2] << 8) + bits[rotPrecision.Get() - 1]; else return ((bits[rotPrecision.Get() - 2] & 3) << 8) + bits[rotPrecision.Get() - 1];


	}









































	static const TCompRotKey* GetKey(unsigned short i, const TCompRotKey* pKeys, TRotPrecision rotPrecision) // NONMATCHING: inline method not emitted without its callers
	{
		return pKeys + i * GetKeySize(rotPrecision);
	}
};



























































































































































































































// Variable-length translation record. Each component occupies a format-specific bit range.
class TCompTranKey
{
public:
	unsigned char bits[1];
	// GetKeySize
	static int GetKeySize(TTranPrecision tranPrecision)
	{

		return ByteTable[tranPrecision.Get() - 2];
	}












	// CIN translation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_FCIN() const { return GetBits(bits, 0, 19); }
	unsigned int GetY_FCIN() const { return GetBits(bits, 19, 19); }
	unsigned int GetZ_FCIN() const { return GetBits(bits, 38, 18); }





	// 9-byte translation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_F9() const { return (bits[0] << 11) + (bits[1] << 3) + ((unsigned int)bits[2] >> 5); }
	unsigned int GetY_F9() const { return ((bits[2] & 0x1f) << 14) + (bits[3] << 6) + ((unsigned int)bits[4] >> 2); }
	unsigned int GetZ_F9() const { return ((bits[4] & 3) << 16) + (bits[5] << 8) + bits[6]; }







	// 8-byte translation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_F8() const { return (bits[0] << 10) + (bits[1] << 2) + ((unsigned int)bits[2] >> 6); }
	unsigned int GetY_F8() const { return ((bits[2] & 0x3f) << 12) + (bits[3] << 4) + ((unsigned int)bits[4] >> 4); }
	unsigned int GetZ_F8() const { return ((bits[4] & 0x0f) << 14) + (bits[5] << 6) + ((unsigned int)bits[6] >> 2); }







	// 5-byte translation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_F5() const { return (bits[0] << 2) + ((unsigned int)bits[1] >> 6); }
	unsigned int GetY_F5() const { return ((bits[1] & 0x3f) << 4) + ((unsigned int)bits[2] >> 4); }
	unsigned int GetZ_F5() const { return ((bits[2] & 0x0f) << 6) + ((unsigned int)bits[3] >> 2); }







	// 3-byte translation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_F3() const { return (unsigned int)bits[0] >> 4; }
	unsigned int GetY_F3() const { return ((bits[0] & 0x0f) << 1) + ((unsigned int)bits[1] >> 7); }
	unsigned int GetZ_F3() const { return ((unsigned int)bits[1] >> 2) & 0x1f; }













	// 2-byte translation keys -- X, Y and Z fields in stream order.
	unsigned int GetX_F2() const { return ((unsigned int)bits[0] >> 6) & 3; }
	unsigned int GetY_F2() const { return (bits[0] & 0x30u) >> 4; }
	unsigned int GetZ_F2() const { return (bits[0] & 0x0cu) >> 2; }

































































































































































































	// TCompTranKey::GetTran -- Decode a position in the channel bounding box.
	TVector GetTran(TTranPrecision tranPrecision, const TBoundBox& range) // NONMATCHING: inline method not emitted without its callers
	{
		TVector res;

		switch (tranPrecision.Get())
		{
		case 15:

			reinterpret_cast<unsigned char*>(&res.x)[0] = bits[0];
			reinterpret_cast<unsigned char*>(&res.x)[1] = bits[1];
			reinterpret_cast<unsigned char*>(&res.x)[2] = bits[2];
			reinterpret_cast<unsigned char*>(&res.x)[3] = bits[3];

			reinterpret_cast<unsigned char*>(&res.y)[0] = bits[4];
			reinterpret_cast<unsigned char*>(&res.y)[1] = bits[5];
			reinterpret_cast<unsigned char*>(&res.y)[2] = bits[6];
			reinterpret_cast<unsigned char*>(&res.y)[3] = bits[7];

			reinterpret_cast<unsigned char*>(&res.z)[0] = bits[8];
			reinterpret_cast<unsigned char*>(&res.z)[1] = bits[9];
			reinterpret_cast<unsigned char*>(&res.z)[2] = bits[10];
			reinterpret_cast<unsigned char*>(&res.z)[3] = bits[11];
			break;

		case 14:
		{
			float coef;
			coef = (1.0f / 524287.0f) * GetX_FCIN();
			res.x = range.m_vMin.x * (1.0f - coef) + range.m_vMax.x * coef;

			coef = (1.0f / 524287.0f) * GetY_FCIN();
			res.y = range.m_vMin.y * (1.0f - coef) + range.m_vMax.y * coef;

			coef = (1.0f / 262143.0f) * GetZ_FCIN();
			res.z = range.m_vMin.z * (1.0f - coef) + range.m_vMax.z * coef;
			break;
		}
		case 9:
		{
			float coef;
			coef = (1.0f / 524287.0f) * GetX_F9();
			res.x = range.m_vMin.x * (1.0f - coef) + range.m_vMax.x * coef;

			coef = (1.0f / 524287.0f) * GetY_F9();
			res.y = range.m_vMin.y * (1.0f - coef) + range.m_vMax.y * coef;

			coef = (1.0f / 262143.0f) * GetZ_F9();
			res.z = range.m_vMin.z * (1.0f - coef) + range.m_vMax.z * coef;
			break;
		}
		case 8:
		{
			float coef;
			coef = (1.0f / 262143.0f) * GetX_F8();
			res.x = range.m_vMin.x * (1.0f - coef) + range.m_vMax.x * coef;

			coef = (1.0f / 262143.0f) * GetY_F8();
			res.y = range.m_vMin.y * (1.0f - coef) + range.m_vMax.y * coef;

			coef = (1.0f / 262143.0f) * GetZ_F8();
			res.z = range.m_vMin.z * (1.0f - coef) + range.m_vMax.z * coef;
			break;
		}
		case 5:
		{
			float coef;
			coef = (1.0f / 1023.0f) * GetX_F5();
			res.x = range.m_vMin.x * (1.0f - coef) + range.m_vMax.x * coef;

			coef = (1.0f / 1023.0f) * GetY_F5();
			res.y = range.m_vMin.y * (1.0f - coef) + range.m_vMax.y * coef;

			coef = (1.0f / 1023.0f) * GetZ_F5();
			res.z = range.m_vMin.z * (1.0f - coef) + range.m_vMax.z * coef;
			break;
		}
		case 3:
		{
			float coef;
			coef = (1.0f / 15.0f) * GetX_F3();
			res.x = range.m_vMin.x * (1.0f - coef) + range.m_vMax.x * coef;

			coef = (1.0f / 31.0f) * GetY_F3();
			res.y = range.m_vMin.y * (1.0f - coef) + range.m_vMax.y * coef;

			coef = (1.0f / 31.0f) * GetZ_F3();
			res.z = range.m_vMin.z * (1.0f - coef) + range.m_vMax.z * coef;
			break;
		}
		case 2:
		{
			float coef;
			coef = (1.0f / 3.0f) * GetX_F2();
			res.x = range.m_vMin.x * (1.0f - coef) + range.m_vMax.x * coef;

			coef = (1.0f / 3.0f) * GetY_F2();
			res.y = range.m_vMin.y * (1.0f - coef) + range.m_vMax.y * coef;

			coef = (1.0f / 3.0f) * GetZ_F2();
			res.z = range.m_vMin.z * (1.0f - coef) + range.m_vMax.z * coef;
			break;
		}
		}




		return res;
	}

	unsigned short GetTime(TTranPrecision tranPrecision) const // NONMATCHING: inline method not emitted without its callers
	{



		if (tranPrecision.Get() == 15) return *reinterpret_cast<const unsigned short*>(&bits[12]);
		if (tranPrecision.Get() == 9) return (bits[tranPrecision.Get() - 2] << 8) + bits[tranPrecision.Get() - 1]; else return ((bits[tranPrecision.Get() - 2] & 3) << 8) + bits[tranPrecision.Get() - 1];

	}
































	static const TCompTranKey* GetKey(unsigned short i, const TCompTranKey* pKeys, TTranPrecision tranPrecision) // NONMATCHING: inline method not emitted without its callers
	{
		return pKeys + i * GetKeySize(tranPrecision);
	}
};
































































template <class T>
class TKeyFrameSearch
{
public:
	T m_lastLowKeyVal;
	T m_lastVal;
	T m_lastHighKeyVal;
	unsigned short m_lastLowKeyIndex;
	unsigned short m_lastLowKeyTime;
	unsigned short m_lastTime;
	unsigned short m_lastHighKeyTime;
	float m_invKeyIntervalDuration;
	unsigned char m_bSet;
	unsigned short m_nKey;

	TKeyFrameSearch()
	{
		m_bSet = 0;
		m_nKey = 0;
	}
	virtual T GetDefaultValue() = 0;
	virtual bool CheckValid(T& value) = 0;
	virtual unsigned short GetKeyTime(unsigned short tick) = 0;
	virtual T GetKeyVal(unsigned short tick) = 0;
	virtual T Interpolate(T&, T&, float) = 0;
	virtual bool Close(T&, T&) = 0;
	T GetVal(float time);
	void Reset() { m_bSet = 0; }
};






































































































































































































































































// CKeyframeManager -- Collects keyframes of a sampled source track and rebuilds the track by interpolating between
// them. Its rows put each opening brace on the line of its statement, so this class keeps that brace style.
template <class T>
class CKeyframeManager {
public:
	class CKeyframe {
	public:
		CKeyframe(const T& value, int iFrame) : m_Value(value), m_iFrame(iFrame) { }

		T m_Value;
		int m_iFrame;
	};

	TArray<T> m_dSource;
	TArray<T> m_dInterpolatedSource;
	TArray<CKeyframe> m_dKeyframes;

	virtual T Slerp(const T& A, const T& B, float t) = 0;
	virtual float AbsDiff(const T& A, const T& B) = 0;
	virtual bool ChangeSign(const T& prev, const T& cur, const T& next, float diffEps) = 0;

	void AddKeyFrame(const T& frame, int iFrame);
	bool IsKeyFrame(int iFrame);
	void GetEdges(int iFrame, int& iFrom, int& iTo);
	void RebuildSource(int iFrom, int iTo);
};





template <class T> void CKeyframeManager<T>::AddKeyFrame(const T& frame, int iFrame) {

	for (int i = 0; i < m_dKeyframes.Length(); i++) {

		if (iFrame == m_dKeyframes[i].m_iFrame) {
			return;
		}


		if (iFrame < m_dKeyframes[i].m_iFrame) {
			m_dKeyframes.Insert(&m_dKeyframes[i], CKeyframe(frame, iFrame));
			return;
		}
	}

	m_dKeyframes.Add(CKeyframe(frame, iFrame));
}

template <class T> bool CKeyframeManager<T>::IsKeyFrame(int iFrame) {
	for (int i = 0; i < m_dKeyframes.Length(); i++)
		if (m_dKeyframes[i].m_iFrame == iFrame)
			return true;
	return false;
}
























template <class T> void CKeyframeManager<T>::GetEdges(int iFrame, int& iFrom, int& iTo) {
	for (int i = 1; i < m_dKeyframes.Length(); i++) {
		if (m_dKeyframes[i].m_iFrame >= iFrame) {
			iFrom = m_dKeyframes[i - 1].m_iFrame;
			iTo = m_dKeyframes[i].m_iFrame;
			return;
		}
	}

	iFrom = 0;
	iTo = m_dSource.Length();
}

// UNWRITTEN: template <class T> void CKeyframeManager<T>::RebuildSource(int iFrom, int iTo)
// Rows put the whole interpolation of frame i (search, Slerp, or IStandard abort "Can't interpolate frame %i") on
// line 2734: an inline helper call whose name the debug info does not record.




























































// ChangedFloatSign -- Did the sign of a track's slope change at cur? Each slope is quantised to diffEps first.
// Inline (not recorded in this build); the engine's 2006 PC tool maps name it bool ChangedFloatSign(float, float,
// float, float) in Std3DGeneric. The parameter names are ChangeSign's.

inline bool ChangedFloatSign(float prev, float cur, float next, float diffEps)
{
	float prevSlope = diffEps * (int)((cur - prev) / diffEps);
	int prevSign = prevSlope < 0.0f ? -1 : (prevSlope > 0.0f ? 1 : 0);
	float nextSlope = diffEps * (int)((next - cur) / diffEps);
	int nextSign = nextSlope < 0.0f ? -1 : (nextSlope > 0.0f ? 1 : 0);
	return prevSign != nextSign;
}











// CValKeyframeManager -- The keyframe manager of a float track.
class CValKeyframeManager : public CKeyframeManager<float> {
public:
	virtual float Slerp(const float& A, const float& B, float t) {
		return A * (1.0f - t) + B * t;
	}


	virtual float AbsDiff(const float& A, const float& B) {
		return MAbs(B - A);
	}


	virtual bool ChangeSign(const float& prev, const float& cur, const float& next, float diffEps) { // NONMATCHING: ChangedFloatSign's second sign test compiles to a bool and loads next late (13/40 words)
		return ChangedFloatSign(prev, cur, next, diffEps);
	}
};
















#endif
