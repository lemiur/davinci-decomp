#ifndef IENZYMEPUZZLE_H
#define IENZYMEPUZZLE_H
#include "IMesh.h"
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
	void SelectBeaker(Beaker beakerType); // reconstructed name: inline beaker ghost/current-mesh selection
	void InitBeakerMove(Beaker beakerType); // reconstructed name: inline beaker move start and text refresh
};

inline void IEnzymePuzzle::SelectBeaker(Beaker beakerType)
{
	IMesh* mesh = 0;
	for (int i = 0; i < 4; i++)
	{
		if (i == beakerType)
		{
			m_beakers[i]->UnGhost();
			mesh = m_beakers[i];
		}
		else
			m_beakers[i]->Ghost();
	}
	if (m_currentBeaker)
		mesh->Mtx_SetWorld(m_currentBeaker->Mtx_GetWorld());
	m_currentBeaker = mesh;
	m_currentBeakerType = beakerType;
}

inline void IEnzymePuzzle::InitBeakerMove(Beaker beakerType)
{
	m_beakerMoveTime = 0.25f;
	m_beakerStartPosition = m_currentBeaker->Mtx_GetWorld().rl;
	m_beakerEndPosition = m_beakerPositions[beakerType];
	m_currentDispenser = 0;
	SetEnzymeText();
}

#endif // IENZYMEPUZZLE_H
