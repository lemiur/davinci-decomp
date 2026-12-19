#include "TGlobalSettings.h"



TGlobalSettings_Debug::TGlobalSettings_Debug()
{
	m_fSlayEdCameraMoveSpeedFactor = 1.0f;
}

TGlobalSettings_Mesh::TGlobalSettings_Mesh()
{
	m_nDefaultDamageThreshold = 10;
	m_fCharacterToStaticCollisionDamageFactor = 0.05f;
	m_fPickupAtRestThresholdSpeed = 40.0f;
}

TGlobalSettings_Chunks::TGlobalSettings_Chunks()
{
	m_fDamageVelocityFactor = 0;
	m_fMaxRandomAngVel = 8.0f;
	m_fRestThresholdSpeed = 40.0f;
	m_fDefaultElasticity = 0.25f;
	m_fGroundMinimumCosine = 0.7f;
	m_fChunkTraitRandomVelocityAmount = 100.0f;
	m_fBrightness = 1.0f;
	m_bLandBeforeFade = true;
	m_fDefaultLifespan = 10.0f;
	m_fDefaultLifespanDeviation = 3.0f;
}

TGlobalSettings_AssetDir::TGlobalSettings_AssetDir()
{
	m_pGenericKey = "Props\\keys";
}
