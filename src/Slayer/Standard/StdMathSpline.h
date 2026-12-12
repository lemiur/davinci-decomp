#ifndef STDMATHSPLINE_H
#define STDMATHSPLINE_H

#include "StdMathVector.h"
#include "StdDynArray.h"
#include "StdRtti.h"








class TSegmentInfo
{
public:
	TSegmentInfo() { min = max = range = 0.0f; }
	virtual ~TSegmentInfo() {}
	float min;
	float max;
	float range;
};

class TPosSegment
{
public:
	TPosSegment() {}
	virtual ~TPosSegment() {}
	TVectorP cvs[4];
	TSegmentInfo segmentInfo;
	float ArcLength(float u) const;
};
class TPosSplineInfo
{
public:
	TPosSplineInfo() : numSegments(0), segments(0), partialArcLengths(0), arcLength(0.0f) {}
	virtual ~TPosSplineInfo() { delete[] segments; delete[] partialArcLengths; }
	int numSegments;
	TPosSegment* segments;
	float* partialArcLengths;
	float arcLength;
};

inline float TPosSegment::ArcLength(float u) const
{
	static float root[5] = {0.04691008f, 0.23076534f, 0.5f, 0.76923466f, 0.95308989f};
	static float coef[5] = {0.11846344f, 0.23931433f, 0.28444445f, 0.23931433f, 0.11846344f};
	float length = 0.0f;
	for (int i = 0; i < 5; i++)
	{
		float t = u * root[i];
		length += coef[i] * (cvs[1] + (cvs[2] + cvs[3] * (1.5f * t)) * (2.0f * t)).Length();
	}
	return length * u;
}

#define SPLINE_RTTI(type, parent) \
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim(reinterpret_cast<unsigned int>(&GetRTTI)); } \
	virtual TTypeInfoPrim GetTypeInfo() const { return GetRTTI(); } \
	virtual const char* GetTypeName() { return #type; } \
	virtual bool IsTypeOf(TTypeInfoPrim aTypeInfo) const { return GetRTTI() == aTypeInfo || parent::IsTypeOf(aTypeInfo); } // NONMATCHING: needs inline TRTTI::IsTypeOf in StdRtti.h


class T_Keyframe : public TRTTI
{
public:


	SPLINE_RTTI(T_Keyframe, TRTTI) virtual TTypeInfoPrim GetParentTypeInfo() const { return TRTTI::GetTypeInfo(); } // NONMATCHING: needs TRTTI::GetRTTI in StdRtti.h


	virtual ~T_Keyframe() {}
	float time;
};

class TPositionKeyframe : public T_Keyframe
{
public:
	SPLINE_RTTI(TPositionKeyframe, T_Keyframe) virtual TTypeInfoPrim GetParentTypeInfo() const { return T_Keyframe::GetRTTI(); }


	virtual ~TPositionKeyframe() {}
	TVectorP position;
};













class TSpline
{
public:
	TSpline() : looped(false) {}
	virtual ~TSpline()
	{
		RemoveAll();
	}

	virtual void RemoveAll()
	{
		ClearAndDelete(enterFrames);
		ClearAndDelete(exitFrames);
		ClearAndDelete(userFrames);
	}

	virtual void Loop(bool makeLooped) { looped = makeLooped; }
	virtual bool IsLooped() const { return looped; }
	virtual int UserFrameId(int id);
	virtual void Terminate() = 0;

protected:
	TArray<T_Keyframe*> userFrames;
	bool looped;
	TArray<T_Keyframe*> enterFrames;
	TArray<T_Keyframe*> exitFrames;
	TArray<T_Keyframe*> keyframes;
};






class TKBParameters
{
public:
	TKBParameters() { tension = continuity = bias = 0.0f; }
	virtual ~TKBParameters() {}
	float tension;
	float continuity;
	float bias;
};

class TKBPosKeyframe : public TPositionKeyframe
{
public:
	SPLINE_RTTI(TKBPosKeyframe, TPositionKeyframe) virtual TTypeInfoPrim GetParentTypeInfo() const { return TPositionKeyframe::GetRTTI(); }


	virtual ~TKBPosKeyframe() {}
	TKBParameters parameters;
};
#undef SPLINE_RTTI










class TKBPosSpline : public TSpline
{
public:
	TKBPosSpline() : posSplineInfo(0) {}
	virtual ~TKBPosSpline() { Terminate(); } // NONMATCHING: array destructor expansion differs
	void Initialize();
	virtual void Terminate();
	void InsertKeyframe(float time, const TVector& position, TKBParameters* parameters, bool allowDuplicates, TArray<T_Keyframe*>* frames);
	void RemoveKeyframe(float time);
	bool IsEmpty();
	void Interpolate(float fTime, TVector& interpolation, bool bIgnoreLoop) const;
	float GetTimeFromClosestPosition(const TVector& pos);

	TKBPosKeyframe* GetKeyframe(int id) const
	{
		const TArray<T_Keyframe*>* frames = &userFrames;
		if (id < 0 || id >= frames->Length())
			return 0;
		return static_cast<TKBPosKeyframe*>((*frames)[id]);
	}



	virtual void Loop(bool makeLooped) { TSpline::Loop(makeLooped); Initialize(); }

private:
	TPosSplineInfo* posSplineInfo;
};

#endif
