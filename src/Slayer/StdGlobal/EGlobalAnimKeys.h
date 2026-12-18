#ifndef EGLOBALANIMKEYS_H
#define EGLOBALANIMKEYS_H

#include "StdMathQuat.h"

// A bone key: rotation and translation, as the bone animations store and blend them.





















class TRTKey
{
public:
	TQuat rotation;
	TVector translation;

	TRTKey() {}







	TRTKey(const TRTKey& s)
	{
		translation = s.translation;
		rotation = s.rotation;
	}
















	TRTKey& operator=(const TRTKey& s)
	{
		translation = s.translation;
		rotation = s.rotation;

		return *this;
	}

	TRTKey operator+(const TRTKey& s1) const
	{
		TRTKey ns;
		ns.translation = translation + s1.translation;

		const TQuat& a = s1.rotation; TQuat b = rotation;
		if (b.x * a.x + b.y * a.y + b.z * a.z + b.w * a.w < 0.0f) { b.x = -b.x; b.y = -b.y; b.z = -b.z; b.w = -b.w; }
		ns.rotation = b * a;

		return ns;
	}
};

#endif
