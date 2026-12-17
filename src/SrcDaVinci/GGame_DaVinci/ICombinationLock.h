#ifndef ICOMBINATIONLOCK_H
#define ICOMBINATIONLOCK_H
#include "IEntity.h"
#include "Types_Instance.h"
#include "StdMathMatrix.h"
#include "StdString.h"
#include "IFleurDeLysPuzzle.h"
class IMesh; class TGMMesh; class TGMAttachment; class TLightDescriptor; class TObjectLightingState; class TInstRenderData;
#include "InstanceManager.h"



class ICombinationLockPuzzleTrigger : public IEntity
{
public:
	PROPERTY_RTTI(ICombinationLockPuzzleTrigger, IEntity) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Trigger();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void OnSolved();
	IObject* m_triggerOnExit; // +0x1e0
	IObject* m_triggerWhenComplete; // +0x1e4
	IPuzzleHint* m_pPuzzleHint; // +0x1e8
	TSound m_soundTumbler; // +0x1ec
	TString m_code; // +0x24c
	int m_numTumblers; // +0x250
	void TumblerSound(const int& number);
	ICombinationLockPuzzleTrigger();
};

class IBronzePlacardTrigger : public ICombinationLockPuzzleTrigger
{
public:
	PROPERTY_RTTI(IBronzePlacardTrigger, ICombinationLockPuzzleTrigger) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Trigger();
	virtual void InitInLevel();
	TSound m_soundTumblerDay; // +0x260
	int m_month; // +0x2c0
	int m_day; // +0x2c4
	TMatrix4 m_monthTumblerTM; // +0x2d0
	TMatrix4 m_dayTumblerTM; // +0x310
	IMesh* m_monthTumbler; // +0x350
	IMesh* m_dayTumbler; // +0x354
	IObject* m_monthTumblerTrigger; // +0x358
	IObject* m_dayTumblerTrigger; // +0x35c
	IObject* m_monthTumblerHandle; // +0x360
	TMatrix4 m_monthTumblerHandleTM; // +0x370
	IObject* m_dayTumblerHandle; // +0x3b0
	TMatrix4 m_dayTumblerHandleTM; // +0x3c0
	void TumblerSound(const int& number);
	IBronzePlacardTrigger();
};
class ICombinationLockPuzzle : public IEntity
{
public:
	PROPERTY_RTTI(ICombinationLockPuzzle, IEntity) virtual bool IsEditorType() const { return false; }
	class TTumbler
	{
	public:
		TGMMesh* m_mesh; // +0x0
		IMesh* m_meshOverride; // +0x4
		TMatrix4 m_originalMatrix; // +0x10
		TRGBA m_ambient; // +0x50
		TGMAttachment* m_attachment; // +0x60
		float m_rotationTimer; // +0x64
		float m_startAngle; // +0x68
		float m_endAngle; // +0x6c
		float m_angle; // +0x70
		int m_number; // +0x74
		int m_numberOfSides; // +0x78
		float m_rotationScale; // +0x7c
		unsigned char m_selected; // +0x80
		unsigned char m_calcBound; // +0x81
		TVector2 m_minCoord; // +0x84
		TVector2 m_maxCoord; // +0x8c
		IObject* m_pHandle; // +0x94
		IObject* m_trigger; // +0x98
		TMatrix4 m_handleMat; // +0xa0
		void OnSelect(bool selected, int cameraID);
		void Tick(float elapsed);
		TTumbler() : m_mesh(0), m_meshOverride(0), m_originalMatrix(true), m_ambient(1.0f, 1.0f, 1.0f, 1.0f), m_attachment(0), m_rotationTimer(0.0f), m_startAngle(0.0f), m_endAngle(0.0f), m_angle(0.0f), m_number(0), m_numberOfSides(10), m_rotationScale(1.2f), m_selected(false), m_calcBound(true), m_minCoord(0.0f, 0.0f), m_maxCoord(0.0f, 0.0f), m_pHandle(0), m_trigger(0), m_handleMat(false) {}
	};
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void PostRender(const TGRenderParams& params);
	virtual void UnTrigger();
	TMatrix4 m_meshMatrix; // +0x1e0
	float m_lightPosModifer; // +0x220
	TSound m_soundSwitchTumbler; // +0x224
	unsigned char m_overridePieces; // +0x284
	int m_firstCameraID; // +0x288
	int m_numTumblers; // +0x28c
	TGMMesh* m_lockMesh; // +0x290
	TTumbler m_tumblers[7]; // +0x2a0
	int m_selectedTumbler; // +0x8c0
	float m_selectDelay; // +0x8c4
	int m_numberCode[7]; // +0x8c8
	unsigned char m_solved; // +0x8e4
	ICombinationLockPuzzleTrigger* m_trigger; // +0x8e8
	float m_lightElapsed; // +0x8ec
	TLightDescriptor* m_leftLight; // +0x8f0
	TLightDescriptor* m_rightLight; // +0x8f4
	TObjectLightingState* m_lightState; // +0x8f8
	void Trigger(bool useCombinationLock, unsigned char* solution, ICombinationLockPuzzleTrigger* trigger);
	void SetTumbler(int index, int sides, IMesh* mesh, const TMatrix4& tm, IObject* pHandle, TMatrix4* handleMat, IObject* pTrigger);
	static PuzzleControllerDirection GetControllerDirection(TVector2 controller);
	static inline IInstance* GetSingleton();
	ICombinationLockPuzzle();
};

extern TScriptDefTemplate<ICombinationLockPuzzle> __s_ICombinationLockPuzzleScriptDef;

inline IInstance* ICombinationLockPuzzle::GetSingleton()
{
	IInstance* pReturn = __s_ICombinationLockPuzzleScriptDef.m_pInstanceDefault;
	return pReturn && (pReturn->managerFlags & MANAGER_SINGLETON) ? pReturn : 0;
}

#endif // ICOMBINATIONLOCK_H
