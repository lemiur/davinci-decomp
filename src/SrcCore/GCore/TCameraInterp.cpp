#include "TCameraInterp.h"
#include "InstanceManager.h"

const char* g_pInterpModes[] =
{
	"No Interpolation (snap)",
	"Linear",
	"Slow to fast",
	"Fast to sLow",
	"Slow to Fast to Slow",
	0
};

static const float PI = 3.14159265f;


































float TInterpTime::Get(float elapsedTime)
{
	if (elapsedTime <= 0.0f)
		return 0.0f;
	if (elapsedTime >= m_duration)
		return 1.0f;

	elapsedTime /= m_duration;

	switch (m_type)
	{
	case ITP_NONE:
		return 1.0f;
	case ITP_LINEAR:
		return elapsedTime;
	case ITP_SLOWFAST:
		return 1.0f - MCos((PI * 0.5f) * elapsedTime);
	case ITP_FASTSLOW:
		return MSin((PI * 0.5f) * elapsedTime);
	case ITP_SLOWFASTSLOW:
		return -0.5f * (MCos(PI * elapsedTime) - 1.0f);
	}

	return elapsedTime;
}



void TInterpTime::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddDrp("Interpolation Mode", (unsigned int&)m_type, 0, g_pInterpModes);
	pScriptDef->Prop_AddFlt("Interpolation Duration", m_duration, 0, 0.0f, 1.0e38f);
}




// UNWRITTEN: void TInterpTime::XML_Serialize(TXMLPropertyFormatter& formatter)
// {
//   TString InterpTypeString;
//   int i;
//   TString InterpTypeString;















// }













































void TCameraPFF::Interp(TCameraPFF& to, float t, TCameraPFF& out) // NONMATCHING: needs inline TVector arithmetic in ps2StdMathVector.h
{





	out.m_pos = m_pos + (to.m_pos - m_pos) * t;
	out.m_foc = m_foc + (to.m_foc - m_foc) * t;
	out.m_fov = m_fov + t * (to.m_fov - m_fov);



}



void TCameraPFF::GetMat(TMatrix4& out) const // NONMATCHING: needs inline TVector operations in ps2StdMathVector.h
{




	out.rz = m_foc - m_pos;
	out.rz.Normalize();
	if (MAbs(out.rz.y) >= 0.99f)
		out.ry.Set(0.0f, 0.0f, 1.0f);
	else
		out.ry.Set(0.0f, 1.0f, 0.0f);
	out.rx = Cross(out.ry, out.rz);
	out.rx.Normalize();
	out.ry = Cross(out.rz, out.rx);
	out.rl = m_pos;
}






void TCameraPFFR::Interp(TCameraPFFR& to, float t, TCameraPFFR& out) // NONMATCHING: the compiler inlines TCameraPFF::Interp
{





	TCameraPFF::Interp(to, t, out);
	out.m_roll = m_roll + t * (to.m_roll - m_roll);
}



void TCameraPFFR::GetMat(TMatrix4& out) const // NONMATCHING: needs the four-vector TMatrix4 constructor and matrix product in StdMathMatrix.h
{

	TCameraPFF::GetMat(out);





	float c = MCos(m_roll);
	float s = MSin(m_roll);
	TMatrix4 rollMat;
	rollMat.rx.Set(c, s, 0.0f);
	rollMat.ry.Set(-s, c, 0.0f);
	rollMat.rz.Set(0.0f, 0.0f, 1.0f);
	rollMat.rl.Set(0.0f, 0.0f, 0.0f);
	TMatrix4 result;
	Matrix4Mul(&result, &rollMat, &out);
	out = result;
}






























































































































void TCameraInterpMat::Init(TCameraMat& start, TCameraMat& end, TINTERPTYPE type, float duration)
{
	m_elapsed = 0.0f;
	m_interp.Set(type, duration);
	m_start = start;
	m_end = end;
}


void TCameraInterpMat::Get(TCameraMat& out) // NONMATCHING: needs inline TVector arithmetic in ps2StdMathVector.h
{
	float t = m_interp.Get(m_elapsed);
	m_start.Interp(m_end, t, out);
}


void TCameraInterpMat::GetMat(TMatrix4& out) // NONMATCHING: the compiler inlines Get
{
	TCameraMat cam;
	Get(cam);
	cam.GetMat(out);
}
