#ifndef TMODATTRIBUTE_H
#define TMODATTRIBUTE_H

class TArchive;
class TScriptDef;
class TVector2;
// A modulated effect attribute: a value between m_Minimum and m_Maximum driven by up to three modulator
// mappings. The layouts are the debug info's (TFXEffectsInstanceManager.cpp); TModAttribute.cpp is unwritten.
class TModBehavior
{
public:
	TModBehavior() : m_aBehavior(0) {}
	unsigned short m_aBehavior;
};

class TModMapper
{
public:
	TModMapper() : m_bModIndex(0), m_bBlendMode(0) {}
	unsigned char m_bModIndex;
	unsigned char m_bBlendMode;
	TModBehavior m_aBehavior;
};










































































class TModAttribute
{
public:
	TModAttribute() : m_Maximum(1.0f), m_Minimum(0.0f) {}
	void SetAttribute(float aMax, float aMin) { m_Maximum = aMax; m_Minimum = aMin; }
	float GetMaximum() const { return m_Maximum; }
	float GetMinimum() const { return m_Minimum; }
	void SetMaximum(float val) { m_Maximum = val; }
	void SetMinimum(float val) { m_Minimum = val; }
	void operator=(float fValue) { SetAttribute(fValue, fValue); }
	enum { MAX_MOD_MAPPERS = 3, MOD_MAP_COUNT_SHIFT = 4, MOD_MAP_COUNT_MASK = 0xF0 };
	void Serialize(TArchive& aArchive);
	void Prop_Serialize(TScriptDef* pDef);
	int AddModMapper(unsigned char nModIndex, unsigned char nBlendMode, float fScaler);
	int ModMapCount() const { return (m_ModMapper[0].m_bBlendMode & MOD_MAP_COUNT_MASK) >> MOD_MAP_COUNT_SHIFT; }
	float m_Maximum;
	float m_Minimum;
	TModMapper m_ModMapper[3];
	float Result() const { int nCount = ModMapCount(); if (nCount) return ComputeResult(nCount); return m_Maximum; }
	float ComputeResult(int nCount) const;
	TModAttribute(float aMax, float aMin) : m_Maximum(aMax), m_Minimum(aMin) {}
	~TModAttribute() {}
};



























































































class TRGBA;
class TVector;

// TModColorAttribute -- A modulated colour, one attribute per channel.
class TModColorAttribute
{
public:
	void Prop_Serialize(TScriptDef* pDef);
	void Result(TRGBA& result);
	TModAttribute r;
	TModAttribute g;
	TModAttribute b;
	~TModColorAttribute() {}
};

// TModVectorAttribute -- A modulated vector, one attribute per axis.
class TModVectorAttribute
{
public:
	void Serialize(TArchive& aArchive);
	void Prop_Serialize(TScriptDef* pDef);
	void Result(TVector& result);
	TModAttribute x;
	TModAttribute y;
	TModAttribute z;
	~TModVectorAttribute() {}
};

// TModTexUVAttribute -- A texture scroll speed, one modulated attribute per axis.
class TModTexUVAttribute
{
public:
	TModTexUVAttribute(float uMax, float vMax) : u(uMax, 0.0f), v(vMax, 0.0f) {}
	void Serialize(TArchive& aArchive);
	void Prop_Serialize(TScriptDef* pDef);
	void Result(TVector2& result);
	~TModTexUVAttribute() {}
	TModAttribute u;
	TModAttribute v;
};

#endif
