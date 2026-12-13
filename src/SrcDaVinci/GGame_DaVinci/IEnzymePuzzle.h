#ifndef IENZYMEPUZZLE_H
#define IENZYMEPUZZLE_H

#include "IEntity.h"
#include "Types_Instance.h"
#include "INewGuiManager.h"
#include "StdMathVector.h"

class IMesh;
class IPuzzleHint;

class IEnzymePuzzle : public IEntity
{
public:
	GUI_SCRIPT_RTTI(IEnzymePuzzle, IEntity, true)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void PostRender(const TGRenderParams& params);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	IEnzymePuzzle();
	enum Beaker { BEAKER_Empty, BEAKER_1_3, BEAKER_2_3, BEAKER_Full };
	struct TStopper
	{
		TStopper();
		bool m_used;
		float m_moveTime;
		TVector m_startPosition;
		TVector m_endPosition;
		IMesh* m_mesh;
		IObject* m_triggerWhenUsed;
	};
	TSound m_soundPlunger;
	TSound m_soundGlassMove;
	TSound m_soundEnzymeFail;
	IObject* m_completedTrigger;
	IObject* m_exitTrigger;
	IObject* m_camera;
	IPuzzleHint* m_pPuzzleHint;
	TStopper m_stoppers[5];
	IObject* m_triggerOnUse[5];
	IMesh* m_beakers[4];
	IMesh* m_currentBeaker;
	Beaker m_currentBeakerType;
	TVector m_beakerPositions[5];
	float m_beakerMoveTime;
	TVector m_beakerStartPosition;
	TVector m_beakerEndPosition;
	float m_selectDelay;
	int m_currentDispenser;
	int m_enzymeOrder[3];
	bool m_failNextTime;
	bool m_failed;
	bool m_solved;
	float m_elapsed;
	void SetEnzymeText();
	void DispenseEnzyme();
	void ResetPuzzle();
};

#endif // IENZYMEPUZZLE_H
