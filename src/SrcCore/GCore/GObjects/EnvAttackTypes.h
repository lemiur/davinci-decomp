#ifndef ENVATTACKTYPES_H
#define ENVATTACKTYPES_H

class TScriptDef;

// TEnvironmentalAttackProperty -- Which of the game's environmental attacks an object offers.
class TEnvironmentalAttackProperty
{
public:
	static const char* GetEnvAttackTypeName(unsigned int nType);
	void Prop_Serialize(TScriptDef* pDef);

	unsigned int m_nType;
};

#endif
