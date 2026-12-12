// flags: -inline auto,level=8,bottomup,deferred
#include "StdMathSpline.h"
int TSpline::UserFrameId(int id)
{
	if (!userFrames.Length())
	{
		return -1;
	}

	if (IsLooped())
	{
		while (id < 0) id += userFrames.Length();
		while (id >= userFrames.Length()) id -= userFrames.Length();
	}

	else
	{
		if (id < 0)
			id = 0;
		if (id >= userFrames.Length())
			id = userFrames.Length() - 1;
	}

	return id;
}

// InsertKeyframe inlines the later RemoveKeyframe and the spline destructor calls Terminate.
// StdMathSpline.cpp -- cubic position splines
// Interpolation -- Evaluate the cubic in nested form. The inline helper name is inferred.
static inline void Interpolation(float u, const TPosSegment* segment, TVector& interpolation)
{
	const TVectorP* cvs = segment->cvs;
	interpolation.x = cvs[0].x + u * (cvs[1].x + u * (cvs[2].x + u * cvs[3].x));
	interpolation.y = cvs[0].y + u * (cvs[1].y + u * (cvs[2].y + u * cvs[3].y));
	interpolation.z = cvs[0].z + u * (cvs[1].z + u * (cvs[2].z + u * cvs[3].z));
}














// Inferred name for the time tolerance used when replacing a user key.
static const float KEY_TIME_TOLERANCE = 1.0e-6f;

// TKBPosSpline::InsertKeyframe -- Insert before the first frame at or after time. Changes to user frames rebuild the spline.
void TKBPosSpline::InsertKeyframe(float time, const TVector& position, TKBParameters* parameters, bool allowDuplicates, TArray<T_Keyframe*>* frames)
{


	if (!frames)
	{
		if (!allowDuplicates)
			RemoveKeyframe(time);
		frames = &userFrames;
	}


	int slot;
	for (slot = 0; slot < frames->Length() &&
		!(time <= (*frames)[slot]->time); slot++) ;



	TKBPosKeyframe* keyframe = new TKBPosKeyframe;

	keyframe->position = position;
	keyframe->time = time;

	if (parameters)
	{
		keyframe->parameters.tension = parameters->tension;
		keyframe->parameters.continuity = parameters->continuity;
		keyframe->parameters.bias = parameters->bias;
	}

	frames->InsertAtIndex(slot, keyframe);



	if (frames == &userFrames)
	{
		Initialize();
	}
}
// TKBPosSpline::RemoveKeyframe -- Remove the first user frame within the time tolerance.
void TKBPosSpline::RemoveKeyframe(float time)
{
	int slot;
	TArray<T_Keyframe*>* frames = &userFrames;




	for (slot = 0; slot < frames->Length() &&
		!(MAbs(time - (*frames)[slot]->time) <= KEY_TIME_TOLERANCE); slot++) ;



	if (slot == frames->Length())
		return;





	frames->Remove(slot);



	if (frames == &userFrames)
	{
		Initialize();
	}
}
// TKBPosSpline::IsEmpty -- Only a single key at the origin counts as an empty spline.
bool TKBPosSpline::IsEmpty()
{
	if (userFrames.Length() == 1) // QUIRK: a track with zero keys falls through to false.
	{
		const TKBPosKeyframe* key = GetKeyframe(0);
		return key->position.IsZero();
	}
	return false;
}
// TKBPosSpline::Interpolate -- Wrap looped time unless the caller requests endpoint clamping.
void TKBPosSpline::Interpolate(float fTime, TVector& interpolation, bool bIgnoreLoop) const
{
	if (userFrames.Length() == 1)
	{
		const TVectorP& position = GetKeyframe(0)->position;
		interpolation = TVector(position);
		return;
	}

	if (!posSplineInfo || !posSplineInfo->numSegments)

		return;




	const TPositionKeyframe* last = GetKeyframe(userFrames.Length() - 1);
	const TPositionKeyframe* first = GetKeyframe(0);




	float deltaTime = last->time - first->time;

	if (!bIgnoreLoop && IsLooped())
	{
		while (fTime < first->time) fTime += deltaTime;
		while (fTime > last->time) fTime -= deltaTime;
	}
	else
	{
		if (fTime < first->time)
			fTime = first->time;
		if (fTime > last->time)
			fTime = last->time;
	}



	float u = 0.0f;
	TPosSegment* interpolationSegment = posSplineInfo->segments;

	if (fTime > interpolationSegment->segmentInfo.min)
	{
		int i;

		for (i = 0; i < posSplineInfo->numSegments; i++)
		{
			TPosSegment* segment = &posSplineInfo->segments[i];

			if (fTime < segment->segmentInfo.max)
			{
				u = (fTime - segment->segmentInfo.min) / segment->segmentInfo.range;
				interpolationSegment = segment;
				break;
			}
		}

		if (i == posSplineInfo->numSegments)
		{
			u = 1.0f;
			interpolationSegment = &posSplineInfo->segments[posSplineInfo->numSegments - 1];
		}
	}



	Interpolation(u, interpolationSegment, interpolation);
}


























































































































































































































float TKBPosSpline::GetTimeFromClosestPosition(const TVector& pos) // NONMATCHING: needs VU0 operations in ps2/ps2StdMathVector.h
{
	TKBPosKeyframe* key;
	unsigned int closest;
	float closestDist = 1.0e38f;
	unsigned int numFrames = userFrames.Length();

	unsigned int maxFrame = numFrames - 1;

	if (numFrames < 2)
		return 0.0f;


	for (unsigned int i = 0; i < numFrames; i++)
	{
		key = GetKeyframe(i);
		float dist = (key->position - TVectorP(pos)).LengthSquared();
		if (dist < closestDist)
		{
			closestDist = dist;
			closest = i;
		}
	}

	float t[5];
	TVector v[5];

	for (unsigned int i = 0; i < 5; i++)
	{
		int index = closest + i - 2;
		if (index < 0)
		{
			TVector v0 = GetKeyframe(0)->position;
			TVector v1 = GetKeyframe(1)->position;
			v[i] = v0 + (v1 - v0) * index;
			t[i] = GetKeyframe(0)->time;
		}
		else if (index > maxFrame)
		{
			TVector v1 = GetKeyframe(maxFrame)->position;
			TVector v0 = GetKeyframe(maxFrame - 1)->position;
			v[i] = v1 + (v1 - v0) * (index - maxFrame);
			t[i] = GetKeyframe(maxFrame)->time;
		}
		else
		{
			v[i] = GetKeyframe(index)->position;
			t[i] = GetKeyframe(index)->time;
		}
	}


	TPlane pl[3];
	for (unsigned int i = 0; i < 3; i++)
	{
		TVector v1 = v[i + 1] - v[i];
		v1.Normalize();
		TVector v2 = v[i + 2] - v[i + 1];
		v2.Normalize();
		TVector n = (v1 + v2) * 0.5f;
		if (n.Normalize() == 0.0f)
			n = v2;
		pl[i].n = n;
		pl[i].d = Dot(n, v[i + 1]);
	}

	float d1 = pl[0] * pos;
	if (d1 < 0.0f)
		return t[1];

	float d2 = pl[1] * pos;
	if (d2 < 0.0f)
	{

		float f = d1 / (d1 - d2);
		return t[1] + (t[2] - t[1]) * f;
	}

	float d3 = pl[2] * pos;
	if (d3 < 0.0f)
	{

		float f = d2 / (d2 - d3);
		return t[2] + (t[3] - t[2]) * f;
	}

	return t[3];
}



































































































void TKBPosSpline::Initialize() // NONMATCHING: segment array initialization and VU0 vector operators
{
	int numFrames = userFrames.Length();
	if (numFrames < 2)
		return;




	TKBPosKeyframe* lastPosKeyframe = GetKeyframe(UserFrameId(numFrames - 1));
	TKBPosKeyframe* firstPosKeyframe = GetKeyframe(UserFrameId(0));






	ClearAndDelete(enterFrames);

	if (IsLooped())
	{
		TKBPosKeyframe* posKeyframe1 = GetKeyframe(UserFrameId(numFrames - 1));
		TKBPosKeyframe* posKeyframe2 = GetKeyframe(UserFrameId(numFrames - 2));

		float time1 = firstPosKeyframe->time - (lastPosKeyframe->time - posKeyframe1->time);
		float time2 = time1 - (posKeyframe1->time - posKeyframe2->time);

		InsertKeyframe(time2, posKeyframe2->position, &posKeyframe2->parameters, true, &enterFrames);
	}
	else
	{

		InsertKeyframe(firstPosKeyframe->time, firstPosKeyframe->position, &firstPosKeyframe->parameters, true, &enterFrames);
	}



	ClearAndDelete(exitFrames);

	if (IsLooped())
	{
		TKBPosKeyframe* posKeyframe1 = GetKeyframe(UserFrameId(1));

		float time1 = lastPosKeyframe->time + (posKeyframe1->time - firstPosKeyframe->time);


		InsertKeyframe(time1, posKeyframe1->position, &posKeyframe1->parameters, true, &exitFrames);
	}
	else
	{
		InsertKeyframe(lastPosKeyframe->time, lastPosKeyframe->position, &lastPosKeyframe->parameters, true, &exitFrames);
	}


	keyframes.Clear();


	for (int i = 0; i < enterFrames.Length(); i++)
		keyframes.Add(enterFrames[i]);

	for (int i = 0; i < userFrames.Length(); i++)
		keyframes.Add(userFrames[i]);

	for (int i = 0; i < exitFrames.Length(); i++)
		keyframes.Add(exitFrames[i]);


	Terminate();

	posSplineInfo = new TPosSplineInfo;

	posSplineInfo->numSegments = keyframes.Length() - 3;


	posSplineInfo->segments = new TPosSegment[posSplineInfo->numSegments];





	int keyIndices[4] = {0, 1, 2, 3};
	for (int i = 0; i < posSplineInfo->numSegments; i++)
	{
		TKBPosKeyframe* keys[4];




		keys[0] = rtti_cast<TKBPosKeyframe>(keyframes[keyIndices[0]]);



		keys[1] = rtti_cast<TKBPosKeyframe>(keyframes[keyIndices[1]]);


		keys[2] = rtti_cast<TKBPosKeyframe>(keyframes[keyIndices[2]]);


		keys[3] = rtti_cast<TKBPosKeyframe>(keyframes[keyIndices[3]]);







		TVector dPosition1 = keys[1]->position - keys[0]->position;
		TVector dPosition2 = keys[2]->position - keys[1]->position;
		TVector dPosition3 = keys[3]->position - keys[2]->position;



		float oppNegTension1 = 1.0f - keys[1]->parameters.tension;
		float oppNegContinuity1 = 1.0f - keys[1]->parameters.continuity;
		float oppPosContinuity1 = 1.0f + keys[1]->parameters.continuity;
		float oppNegBias1 = 1.0f - keys[1]->parameters.bias;
		float oppPosBias1 = 1.0f + keys[1]->parameters.bias;


		float adjoin1 = 2.0f * (keys[2]->time - keys[1]->time) / (keys[2]->time - keys[0]->time);

		float outMultiplier1 = 0.5f * adjoin1 * oppNegTension1 * oppPosContinuity1 * oppPosBias1;
		float outMultiplier2 = 0.5f * adjoin1 * oppNegTension1 * oppNegContinuity1 * oppNegBias1;

		TVector outTangent = dPosition1 * outMultiplier1 + dPosition2 * outMultiplier2;



		float oppNegTension2 = 1.0f - keys[2]->parameters.tension;
		float oppNegContinuity2 = 1.0f - keys[2]->parameters.continuity;
		float oppPosContinuity2 = 1.0f + keys[2]->parameters.continuity;
		float oppNegBias2 = 1.0f - keys[2]->parameters.bias;
		float oppPosBias2 = 1.0f + keys[2]->parameters.bias;


		float adjoin2 = 2.0f * (keys[2]->time - keys[1]->time) / (keys[3]->time - keys[1]->time);

		float inMultiplier1 = 0.5f * adjoin2 * oppNegTension2 * oppNegContinuity2 * oppPosBias2;
		float inMultiplier2 = 0.5f * adjoin2 * oppNegTension2 * oppPosContinuity2 * oppNegBias2;

		TVector inTangent = dPosition2 * inMultiplier1 + dPosition3 * inMultiplier2;



		TPosSegment* segment = &posSplineInfo->segments[i];

		segment->cvs[0] = keys[1]->position;
		segment->cvs[1] = outTangent;
		segment->cvs[2] = dPosition2 * 3.0f - outTangent * 2.0f - inTangent;
		segment->cvs[3] = outTangent + inTangent - dPosition2 * 2.0f;

		segment->segmentInfo.min = keys[1]->time;
		segment->segmentInfo.max = keys[2]->time;
		segment->segmentInfo.range = segment->segmentInfo.max - segment->segmentInfo.min;
		for (int j = 0; j < 4; j++) keyIndices[j]++;
	}


	posSplineInfo->partialArcLengths = new float[posSplineInfo->numSegments + 1];
	posSplineInfo->partialArcLengths[0] = 0.0f;



	for (int i = 0; i < posSplineInfo->numSegments; i++)
	{

		TPosSegment* segment = &posSplineInfo->segments[i];
		float length = segment->ArcLength(1.0f);
		posSplineInfo->partialArcLengths[i + 1] = posSplineInfo->partialArcLengths[i] + length;
	}
	posSplineInfo->arcLength = posSplineInfo->partialArcLengths[posSplineInfo->numSegments];
}
// TKBPosSpline::Terminate -- Release the derived segment data without discarding user frames.
void TKBPosSpline::Terminate()
{
	delete posSplineInfo;
	posSplineInfo = 0;
}
