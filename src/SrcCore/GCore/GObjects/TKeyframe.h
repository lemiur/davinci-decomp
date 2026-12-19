#ifndef TKEYFRAME_H
#define TKEYFRAME_H
#include "StdDynArray.h"
#include "StdMathMatrix.h"
#include "StdMathSpline.h"
#include "StdString.h"
#include "StdArchive.h"
class TKeyData
{ public:
	TVector m_vPosition;
	TVector m_vAngle;
	float m_fTime;
	int m_nTriggerID;
	union
	{
		unsigned int m_nData;
		struct { unsigned char m_bTension; unsigned char m_bContinuity; unsigned char m_bBias; } data;
	};

	TKeyData()
	{
		Init();
	}

	TKeyData(const TKeyData& aKeyData)
	{
		m_vPosition = aKeyData.m_vPosition;
		m_vAngle = aKeyData.m_vAngle;
		m_fTime = aKeyData.m_fTime;
		m_nTriggerID = aKeyData.m_nTriggerID;
		m_nData = aKeyData.m_nData;

	}

	void Init()
	{
		m_vPosition.Zero();
		m_vAngle.Zero();
		m_fTime = 0.0f;
		m_nTriggerID = -1; m_nData = 0;
	}


	void Serialize(TArchive& aArchive)
	{ aArchive << m_vPosition;
		aArchive << m_vAngle;
		aArchive << m_fTime;

		if (aArchive.version <= 0x20029 && aArchive.IsReading())
		{
			TVector vPivot;
			aArchive << vPivot;
		}

		if (aArchive.version > 0x20039)
		{
			aArchive << m_nData;
		}







		if (aArchive.version > 0x2003a)
			aArchive << m_nTriggerID;
	}


	void SetTension(float);




	float GetTension() const
	{ return static_cast<float>(data.m_bTension) / 255.0;
	}


	void SetContinuity(float);




	float GetContinuity() const
	{ return static_cast<float>(data.m_bContinuity) / 255.0;
	}


	void SetBias(float);




	float GetBias() const
	{ return static_cast<float>(data.m_bBias) / 255.0;
	}
};



inline TArchive& operator<<(TArchive& aArchive, TKeyData& aKeyData)
{
	aKeyData.Serialize(aArchive);
	return aArchive;
}























class TKeyframe
{ public:
	enum
	{
		typeLinear = 0,
		typeSpline = 1,
		typeCount = 2
	};

	TKeyframe();
	virtual void InitKeyframeAnimation();
	virtual void ResetData();
	virtual void SetInterpolationType(unsigned int nInterpolationType);
	virtual void SetLoop(bool bLoop);
	virtual void InsertKey(const TKeyData& aKeyData);


	virtual void InsertKey() { TKeyData aKeyData; GetKeyframeData(aKeyData); InsertKey(aKeyData); }

	virtual void Normalize();
	virtual void AdjustKey(float fTime, float fTimeAdjust, bool bAdjustFollowingKeys);

	virtual void SetKeyframeTime(float fTime) { m_fTime = fTime; }
	virtual float GetKeyframeTime() { return m_fTime; }
	virtual void SetTotalTime(float fTime, bool bCrop);

	virtual float GetTotalTime() { return m_fTotalTime; }

	virtual void RemoveKey(float fTime);
	virtual void RemoveKey() { RemoveKey(m_fTime); }

	virtual int GetKeyframeCount() { return m_aKeyDataList.Length(); }
	virtual float GetKeyframeDataTime(int nIndex) { return m_aKeyDataList.Length() ? m_aKeyDataList[MClamp(0, nIndex, m_aKeyDataList.Length() - 1)].m_fTime : 0.0f; }
	virtual TKeyData* GetRefKeyframeData(int index) { return &m_aKeyDataList[index]; }

	virtual void GetKeyframeData(TKeyData& aKeyData, float fTime);
	virtual void GetKeyframeData(TKeyData& aKeyData, int nIndex) { GetKeyframeData(aKeyData, GetKeyframeDataTime(nIndex)); }
	virtual void GetKeyframeData(TKeyData& aKeyData) { GetKeyframeData(aKeyData, m_fTime); }

	virtual void GetKeyframeAnimation(TMatrix4& aMatrix, float fTimeDelta);


	virtual void GetKeyframeAnimation(TMatrix4& aMatrix) { GetKeyframeAnimation(aMatrix, 0.0f); }
	virtual void GetKeyframeAnimation(TMatrix4& aMatrix, TKeyData& aKeyData);

	virtual int GetNextKeyIndex(float fTime);
	virtual int GetNextKeyIndex() { return GetNextKeyIndex(m_fTime); }

	virtual int GetCurrentKeyIndex(float fTime);
	virtual int GetCurrentKeyIndex() { return GetCurrentKeyIndex(m_fTime); }

	virtual int GetPrevKeyIndex(float fTime);
	virtual int GetPrevKeyIndex() { return GetPrevKeyIndex(m_fTime); }
	virtual bool IsDonePlaying();
	virtual void ResetToBeginning();
	virtual void Serialize(TArchive& aArchive);

	TString m_strName;
	TVector m_vPivot;
	int m_refKeyFrom;
	int m_refKeyTo;
	float m_timeScale;
	TMatrix4 m_initialMatrix;
	unsigned int m_nInterpolationType;
	bool m_bLoop;
	bool m_isPlaying;
protected:
	void AddToSpline(const TKeyData& aKeyData);
	bool GetDeltas(int nIndex, TVector& vDeltaPosition, TVector& vDeltaAngle);
	void ApplyTranslation(TMatrix4& aMatrix, const TVector& vPoint);
	void ApplyRotation(TMatrix4& aMatrix, const TVector& vAngle);
	static void ApplyRotation(TMatrix4& aMatrix, const TVector& vAxis, float fDegrees);

	float m_fTotalTime;
	float m_fTime;
	int m_nLastKeyIndex;
	TArray<TKeyData> m_aKeyDataList;
	TKBPosSpline m_aPosSpline;
};



class TKeyframeList : public TArray<TKeyframe*>
{
};

#endif
