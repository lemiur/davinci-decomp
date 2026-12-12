#ifndef TGLOBALSETTINGS_H
#define TGLOBALSETTINGS_H

class TGlobalSettings_Debug
{
public:
	float m_fSlayEdCameraMoveSpeedFactor;
	TGlobalSettings_Debug();
};

class TGlobalSettings_Mesh
{
public:
	int m_nDefaultDamageThreshold;
	float m_fCharacterToStaticCollisionDamageFactor;
	float m_fPickupAtRestThresholdSpeed;
	TGlobalSettings_Mesh();
};

class TGlobalSettings_Chunks
{
public:
	float m_fDamageVelocityFactor;
	float m_fMaxRandomAngVel;
	float m_fRestThresholdSpeed;
	float m_fDefaultElasticity;
	float m_fGroundMinimumCosine;
	float m_fChunkTraitRandomVelocityAmount;
	float m_fBrightness;
	bool m_bLandBeforeFade;
	// gap (possible padding) +0x1d..+0x20
	float m_fDefaultLifespan;
	float m_fDefaultLifespanDeviation;
	TGlobalSettings_Chunks();
};

class TGlobalSettings_AssetDir
{
public:
	char* m_pGenericKey;
	TGlobalSettings_AssetDir();
};

#endif
