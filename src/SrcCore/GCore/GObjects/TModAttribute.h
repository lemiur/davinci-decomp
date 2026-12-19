#ifndef TMODATTRIBUTE_H
#define TMODATTRIBUTE_H

class TArchive;
class TScriptDef;

// A modulated effect attribute: a value between m_Minimum and m_Maximum driven by up to three modulator
// mappings. The layouts are the debug info's (TFXEffectsInstanceManager.cpp); TModAttribute.cpp is unwritten.
class TModBehavior
{
public:
	unsigned short m_aBehavior;
};

class TModMapper
{
public:
	unsigned char m_bModIndex;
	unsigned char m_bBlendMode;
	TModBehavior m_aBehavior;
};

class TModAttribute
{
public:
	float m_Maximum;
	float m_Minimum;
	TModMapper m_ModMapper[3];

	void Serialize(TArchive& aArchive);
	void Prop_Serialize(TScriptDef* pDef);
};
#endif
