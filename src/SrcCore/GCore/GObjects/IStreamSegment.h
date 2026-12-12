#ifndef ISTREAMSEGMENT_H
#define ISTREAMSEGMENT_H
#include "IEntity.h"
class ISectorInfo;



class IStreamSegment : public IEntity
{
public:
	ENTITY_RTTI(IStreamSegment, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IStreamSegment();
	virtual bool Init();
	virtual void Trigger();
	virtual void Tick(const TGTickParams&);
	virtual bool IsLoaded();
	bool m_triggered; // +0x1e0
	bool m_IsLoaded; // +0x1e1
	bool m_isFirstSegment; // +0x1e2
	bool m_lastSegmentLoopingToFirst; // +0x1e3
	bool m_largeSegment; // +0x1e4
	int m_sequentialIndex; // +0x1e8
	IStreamSegment* m_pNextInList; // +0x1ec
	TArray<ISectorInfo*> m_aSectorInfoList; // +0x1f0
	TString m_strExportName; // +0x1fc
	TArray<IObject*> m_dTriggerList; // +0x200
	static bool SortAndAnalyze(TArray<IStreamSegment*>& dSegment, TArray<TString>& dError);
	static bool DoesMapContainSegments();
	static bool s_mapContainsSegment;
	IStreamSegment();
	static TScriptDef* GetClassScriptDef();
};

#endif
