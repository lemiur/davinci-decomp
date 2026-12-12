#include "StdMathSpline.h"
#include "StdMathPlane.h"
int TSpline::UserFrameId(int id) // NONMATCHING: frame clamp branch differs at +0xa4
{
	if (!userFrames.Length())
	{
		return -1;
	}

	if (IsLooped())
	{
		while (id < 0) id += userFrames.Length();
		while (id >= userFrames.Length()) id -= userFrames.Length();
		return id;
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




























/*
void TKBPosSpline::InsertKeyframe(float time, const TVector& position, TKBParameters* parameters, bool allowDuplicates, TArray<T_Keyframe*>* frames) // NONMATCHING: needs TArrayImpl::Insert in StdDynArray.hpp
{


	if (!frames)
	{
		frames = &userFrames;
		if (!allowDuplicates)
			RemoveKeyframe(time);
	}


	int slot;
	for (slot = 0; slot < frames->Length(); slot++)
		if (time <= (*frames)[slot]->time)
			break;


	TKBPosKeyframe* keyframe = new TKBPosKeyframe;

	keyframe->position = position;
	keyframe->time = time;

	if (parameters)
	{
		keyframe->parameters.tension = parameters->tension;
		keyframe->parameters.continuity = parameters->continuity;
		keyframe->parameters.bias = parameters->bias;
	}

	frames->Insert(&(*frames)[slot], keyframe);



	if (frames == &userFrames)
	{
		Initialize();
	}
}

void TKBPosSpline::RemoveKeyframe(float time) // NONMATCHING: needs TArrayImpl::Remove in StdDynArray.hpp
{
	int slot;
	TArray<T_Keyframe*>* frames = &userFrames;




	for (slot = 0; slot < frames->Length(); slot++)
		if (MAbs(time - (*frames)[slot]->time) <= 1.0e-6f)
			break;


	if (slot == frames->Length())
		return;





	frames->Remove(slot);



	if (frames == &userFrames)
	{
		Initialize();
	}
}
*/
bool TKBPosSpline::IsEmpty() // NONMATCHING: needs const array indexing in StdDynArray.hpp
{
	if (userFrames.Length() == 1)
	{
		TPositionKeyframe* key = GetUserFrame(0);
		return 0.0f == key->position.x && 0.0f == key->position.y && 0.0f == key->position.z;
	}
	return false;
}

void TKBPosSpline::Interpolate(float fTime, TVector& interpolation, bool bIgnoreLoop) const // NONMATCHING: packed cubic evaluation and segment indexing
{
	if (userFrames.Length() == 1)
	{
		interpolation = TVector(GetUserFrame(0)->position);

		return;
	}

	if (!posSplineInfo || !posSplineInfo->numSegments)

		return;




	const TPositionKeyframe* last = GetUserFrame(userFrames.Length() - 1);
	const TPositionKeyframe* first = GetUserFrame(0);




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
				interpolationSegment = segment;
				u = (fTime - segment->segmentInfo.min) / segment->segmentInfo.range;
				break;
			}
		}
		if (i == posSplineInfo->numSegments)
		{
			interpolationSegment = &posSplineInfo->segments[i - 1];
			u = 1.0f;
		}
	}

	const TVectorP* cvs = interpolationSegment->cvs;


	interpolation = TVector(cvs[0] + (cvs[1] + (cvs[2] + cvs[3] * u) * u) * u);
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
		key = static_cast<TKBPosKeyframe*>(GetUserFrame(i));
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
			TVector v0 = GetUserFrame(0)->position;
			TVector v1 = GetUserFrame(1)->position;
			v[i] = v0 + (v1 - v0) * index;
			t[i] = GetUserFrame(0)->time;
		}
		else if (index > maxFrame)
		{
			TVector v1 = GetUserFrame(maxFrame)->position;
			TVector v0 = GetUserFrame(maxFrame - 1)->position;
			v[i] = v1 + (v1 - v0) * (index - maxFrame);
			t[i] = GetUserFrame(maxFrame)->time;
		}
		else
		{
			v[i] = GetUserFrame(index)->position;
			t[i] = GetUserFrame(index)->time;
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



































































































void TKBPosSpline::Initialize() // NONMATCHING: needs TArrayImplPOD and the VU0 vector operators
{
	int numFrames = userFrames.Length();
	if (numFrames < 2)
		return;




	TKBPosKeyframe* lastPosKeyframe = static_cast<TKBPosKeyframe*>(GetUserFrame(UserFrameId(numFrames - 1)));
	TKBPosKeyframe* firstPosKeyframe = static_cast<TKBPosKeyframe*>(GetUserFrame(UserFrameId(0)));






	ClearAndDelete(enterFrames);

	if (IsLooped())
	{
		TKBPosKeyframe* posKeyframe1 = static_cast<TKBPosKeyframe*>(GetUserFrame(UserFrameId(numFrames - 1)));
		TKBPosKeyframe* posKeyframe2 = static_cast<TKBPosKeyframe*>(GetUserFrame(UserFrameId(numFrames - 2)));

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
		TKBPosKeyframe* posKeyframe1 = static_cast<TKBPosKeyframe*>(GetUserFrame(UserFrameId(1)));

		float time1 = lastPosKeyframe->time + (posKeyframe1->time - firstPosKeyframe->time);


		InsertKeyframe(time1, posKeyframe1->position, &posKeyframe1->parameters, true, &exitFrames);
	}
	else
	{
		InsertKeyframe(lastPosKeyframe->time, lastPosKeyframe->position, &lastPosKeyframe->parameters, true, &exitFrames);
	}


	keyframes.nItem = 0;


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

void TKBPosSpline::Terminate()
{
	delete posSplineInfo;
	posSplineInfo = 0;
}
