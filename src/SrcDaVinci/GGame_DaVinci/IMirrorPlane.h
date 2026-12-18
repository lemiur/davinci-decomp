#ifndef IMIRRORPLANE_H
#define IMIRRORPLANE_H
#include "IEntity.h"
#include "StdMathPlane.h"
class TInstRenderData;


class IMirrorPlane : public IEntity
{
public:
	ENTITY_RTTI(IMirrorPlane, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Render(const TGRenderParams& params);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	float m_mirrorWidth; // +0x1e0
	float m_mirrorHeight; // +0x1e4
	float m_charAlpha; // +0x1e8
	float m_mirrorRadius; // +0x1ec
	TMatrix4 m_mirrorMtx; // +0x1f0
	TMatrix4 m_reflectMtx; // +0x230
	TPlane m_mirrorPlane; // +0x270
	TArray<int> m_charList; // +0x280 DWARF: element type not recorded
	TArray<int> m_mirrorObjectList; // +0x28c DWARF: element type not recorded
	IMirrorPlane();
};

#endif // IMIRRORPLANE_H
