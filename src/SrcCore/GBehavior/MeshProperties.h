#ifndef MESHPROPERTIES_H
#define MESHPROPERTIES_H

#include "TProperty.h"
class TEResInterface;
class TGEntityProperties;
class TTextReader;
class TString;

class TGEntityProperties
{
public:
	int m_entityType;
	int m_size;
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//

	TGEntityProperties(int type, int size) : m_entityType(type),

		m_size(size) { }
};

class TMeshProperties : public TGEntityProperties
{
public:
	unsigned int m_breakType; // +0x8
	int m_breakCount; // +0xc
	float m_breakChunkLifeSpan; // +0x10
	TString m_breakMeshName; // +0x14
	TString m_breakSoundName; // +0x18
	float m_breakSoundRange; // +0x1c
	TString m_breakPickupName; // +0x20
	TString m_breakPickupWeaponProperties; // +0x24
	unsigned char m_bBreakItemIsHeld; // +0x28
	unsigned char m_bBreakChunkDistribute; // +0x29
	float m_breakPickupProbability; // +0x2c
	int m_breakThreshold; // +0x30
	float m_breakMaxSpeed; // +0x34
	TString m_breakEffectName; // +0x38
	float m_breakEffectProbability; // +0x3c
	TString m_damageSoundName; // +0x40
	float m_damageSoundRange; // +0x44
	TString m_interactionSequence; // +0x48
	TString m_interactionCine; // +0x4c
	TString m_interactionCineObject; // +0x50
	unsigned int m_soundMaterial; // +0x54
};



























class TGPropertyReader : public TRTTI
{
public:
	PROPERTY_RTTI(TGPropertyReader, TRTTI)

	virtual void Init(TEResInterface*) {}
	virtual void Term(TEResInterface*) {}
	virtual bool LoadPropertiesTable(TEResInterface*, TString&) { return false; }
	virtual bool ReadPropertiesTable(const TString&, TGEntityProperties*) { return false; }

	static TString L_ReadString(TTextReader& reader, unsigned int& stringIndex);
};

#endif
