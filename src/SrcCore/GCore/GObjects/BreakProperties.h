#ifndef BREAKPROPERTIES_H
#define BREAKPROPERTIES_H
#include "IEntity.h"
#include "Types_Instance.h"
class TBreakController;
class TMeshProperties;

namespace ChunkSystem
{


class TBreakTrait : public TRTTI
{
public:
	enum TType
	{
		TYPE_None,
		TYPE_Chunk,
		TYPE_Count
	};

	IObject* m_pParent;



	PROPERTY_RTTI(TBreakTrait, TRTTI)

	virtual ~TBreakTrait() { }
	virtual bool Init(IObject* pParent) { m_pParent = pParent; return true; }
	virtual void Break(const TGDamage& damage) { }
	virtual unsigned char Breakable() const { return false; }
};












class TBreakChunkTrait : public TBreakTrait, public TControllerItemInterface<TBreakChunkTrait>
{
public:
	PROPERTY_RTTI(TBreakChunkTrait, TBreakTrait)

	virtual ~TBreakChunkTrait();
	virtual bool Init(IObject* pParent);
	virtual void Break(const TGDamage& damage);

	virtual unsigned char Breakable() const { return true; }
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	void CopyRelevantData(const TBreakChunkTrait& breakTrait);

	bool m_distributeInVolume;
	unsigned char unkC[0x1c]; // m_physicsProps, m_meshTemplates (ChunkSystemHelpers, ChunkMeshTemplate)

};

class TBreakController : public TControllerInterface<TBreakTrait::TType, TBreakTrait>
{
public:
	TBreakController();
	~TBreakController();
	void Prop_Serialize(TScriptDef* pScriptDef);
	bool Init(IObject* pParent);
	void PlayDamageSound(TVector* pPosition);
	bool Break(const TGDamage& damage);
	TGDamage CreateBreakDamage(IObject* parent, IObject* instigator) const;
	void SetTrait(TBreakTrait::TType trait);
	void CopyRelevantData(const ::TBreakController& controller); // the older, single-object break controller
	void CopyRelevantData(TMeshProperties* pMeshProperties);
	bool Breakable() const { return GetData() ? GetData()->Breakable() : 0; }
	bool m_broken;
	float m_triggerDamage;
	float m_damageThreshold;
	bool m_bHasDamageSound;
	TSound m_damageSound;
};
}

#endif













