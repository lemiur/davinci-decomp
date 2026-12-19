#ifndef TMODATTRIBUTE_H
#define TMODATTRIBUTE_H

class TArchive;
class TScriptDef;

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

	void Serialize(TArchive& aArchive);
	void Prop_Serialize(TScriptDef* pDef);

	float m_Maximum;
	float m_Minimum;
	TModMapper m_ModMapper[3];



	~TModAttribute() {}
};

#endif
