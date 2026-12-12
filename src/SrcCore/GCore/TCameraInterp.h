#ifndef TCAMERAINTERP_H
#define TCAMERAINTERP_H

#include "StdMathMatrix.h"
#include "StdMathQuat.h"

class TScriptDef;
class TXMLPropertyFormatter;

enum TINTERPTYPE
{
	ITP_NONE,
	ITP_LINEAR,
	ITP_SLOWFAST,
	ITP_FASTSLOW,
	ITP_SLOWFASTSLOW
};

extern const char* g_pInterpModes[];

class TInterpTime
{
public:
	void Set(TINTERPTYPE type, float duration) { m_type = type; m_duration = duration; }
	float Get(float elapsedTime);
	void Prop_Serialize(TScriptDef* pScriptDef);
	void XML_Serialize(TXMLPropertyFormatter& formatter);

	TINTERPTYPE m_type;
	float m_duration;
};

class TCameraPFF
{
public:
	void Interp(TCameraPFF& to, float t, TCameraPFF& out);
	void GetMat(TMatrix4& out) const;

	TVector m_pos;
	TVector m_foc;
	float m_fov;
};

class TCameraPFFR : public TCameraPFF
{
public:
	void Interp(TCameraPFFR& to, float t, TCameraPFFR& out);
	void GetMat(TMatrix4& out) const;

	float m_roll;
};

class TCameraMat
{
public:
	TCameraMat() : m_fov(65.0f) {}
	void GetMat(TMatrix4& out) const { out = m_mat; }
	void Interp(TCameraMat& to, float t, TCameraMat& out)
	{
		TQuat fromQuat = MQuatFromMatrix(m_mat);
		TQuat toQuat = MQuatFromMatrix(to.m_mat);
		out.m_mat = MMatrixFromQuat(MQuatSlerp(fromQuat, toQuat, t, true));
		out.m_mat.rl = m_mat.rl + (to.m_mat.rl - m_mat.rl) * t;
		out.m_fov = m_fov + t * (to.m_fov - m_fov);
	}

	TMatrix4 m_mat;
	float m_fov;
};

class TCameraInterpMat
{
public:
	void Init(TCameraMat& start, TCameraMat& end, TINTERPTYPE type, float duration);
	void Get(TCameraMat& out);
	void GetMat(TMatrix4& out);

	float m_elapsed;
	TInterpTime m_interp;
	TCameraMat m_start;
	TCameraMat m_end;
};

#endif
