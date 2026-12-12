#include "TCameraInterp.h"
#include "InstanceManager.h"
// flags: -inline noauto
const char* g_pInterpModes[] =
{
	"No Interpolation (snap)",
	"Linear",
	"Slow to fast",
	"Fast to sLow",
	"Slow to Fast to Slow",
	0
};
// Both PFFR methods call their PFF base, and GetMat calls Get out of line.
static const float PI = 3.14159265f;
#include "TXMLPropertyFormatter.h"

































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




void TInterpTime::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: XML_Attr<float> inlines, retail calls it at line 105
{
	if (formatter.XML_IsReading())
	{
		TString InterpTypeString;
		formatter.XML_Attr("InterpolationMode", InterpTypeString);

		for (int i = 0; g_pInterpModes[i]; i++)
		{
			if (StrICmp(*InterpTypeString, g_pInterpModes[i]) == 0)
				m_type = (TINTERPTYPE)i;
		}
	}
	else
	{
		TString InterpTypeString(g_pInterpModes[m_type]);
		formatter.XML_Attr("InterpolationMode", InterpTypeString);
	}

	formatter.XML_Attr("InterpolationDuration", m_duration);
}













































void TCameraPFF::Interp(TCameraPFF& to, float t, TCameraPFF& out) // NONMATCHING: vector store order differs at line 159
{





	out.m_pos = m_pos + (to.m_pos - m_pos) * t;
	out.m_foc = m_foc + (to.m_foc - m_foc) * t;
	out.m_fov = m_fov + t * (to.m_fov - m_fov);



}



void TCameraPFF::GetMat(TMatrix4& out) const // NONMATCHING: missing matrix construction temporary stores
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






void TCameraPFFR::Interp(TCameraPFFR& to, float t, TCameraPFFR& out)
{





	TCameraPFF::Interp(to, t, out);
	out.m_roll = m_roll + t * (to.m_roll - m_roll);
}



void TCameraPFFR::GetMat(TMatrix4& out) const
{

	TCameraPFF::GetMat(out);





	float c = MCos(m_roll);
	float s = MSin(m_roll);
	TMatrix4 rollMat(TVector(c, s, 0), TVector(-s, c, 0), TVector(0, 0, 1), TVector(0, 0, 0));
	out = rollMat * out;

}



































































































































void TCameraInterpMat::Init(TCameraMat& start, TCameraMat& end, TINTERPTYPE type, float duration)
{
	m_elapsed = 0.0f;
	m_interp.Set(type, duration);
	m_start = start;
	m_end = end;
}


void TCameraInterpMat::Get(TCameraMat& out) // NONMATCHING: TInterpTime::Get stays out of line
{
	float t = m_interp.Get(m_elapsed);
	m_start.Interp(m_end, t, out);
}


void TCameraInterpMat::GetMat(TMatrix4& out)
{
	TCameraMat cam;
	Get(cam);
	cam.GetMat(out);
}
