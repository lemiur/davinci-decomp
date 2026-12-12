#ifndef CONDITION_H
#define CONDITION_H

class TScriptDef;
class TAI;
class ICharacter;

class TCondition
{
public:
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	virtual bool DetermineReturn(bool result) const;

	bool m_bEnabled;
	unsigned int m_mode;
};

class THealthCondition : public TCondition
{
public:
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	virtual bool Pass(ICharacter* pCharacter) const;
	float m_percent;
};

class TEnemyCondition : public TCondition
{
public:
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	virtual bool Pass(ICharacter* pCharacter, ICharacter* pEnemy) const;
	float m_maxRange;
	float m_minRange;
	bool m_bPlayerOnly;
	THealthCondition m_enemyHealth;
};

class TFriendCondition : public TCondition
{
public:
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	virtual bool Pass(ICharacter* pCharacter, ICharacter* pFriend) const;
	float m_maxRange;
	float m_minRange;
	bool m_bPlayerOnly;
};

class TAIConditions
{
public:
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	virtual bool Pass(TAI* pAI) const;
	THealthCondition m_healthCondition;
	TEnemyCondition m_enemyCondition;
	TFriendCondition m_friendCondition;
};

#endif
