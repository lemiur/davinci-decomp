#include "LinkScript.h"
#include "CharScriptImplement.h"
#include "ICharacter.h"





















void TScriptFunction_Health::Health_SetCritical(float critical)
{	g_pCharData->pCharacter->m_fCriticalHealth = critical;
}


bool TScriptFunction_Health::Health_Critical()
{	return g_pCharData->pCharacter->m_health.current <= g_pCharData->pCharacter->m_fCriticalHealth + 0.001f;
}


float TScriptFunction_Health::Health_GetCriticalPoints()
{	return g_pCharData->pCharacter->m_fCriticalHealth;
}


















void TScriptFunction_Health::Health_Setup(float health)
{ g_pCharData->pCharacter->Health_Setup(health); }






























inline float TCharScriptData::Health_GetPercentage() const
{ return 100.0f * pCharacter->Health_Get() / pCharacter->Health_GetMax(); }


float TScriptFunction_Health::Health_GetPercentage()
{
	return g_pCharData->Health_GetPercentage();
}


float TScriptFunction_Health::Health_Get()
{ return g_pCharData->pCharacter->Health_Get(); }



float TScriptFunction_Health::Health_GetPoints()
{ return g_pCharData->pCharacter->Health_Get(); }













void TScriptFunction_Health::Health_RestorePoints(float amount)
{ g_pCharData->pCharacter->Health_Change(amount, false, 0); }












// UNWRITTEN: float TScriptFunction_Health::TargetHealth_GetPercentage()












// UNWRITTEN: float TScriptFunction_Health::TargetHealth_GetPoints(int optionalID)

















// UNWRITTEN: void TScriptFunction_Health::Damage(float amount, int optionalType)








// UNWRITTEN: void TScriptFunction_Health::Damage_Target(float amount)
