#ifndef ICRYPTEXPUZZLE_H
#define ICRYPTEXPUZZLE_H
#include "IEntity.h"
#include "Types_Instance.h"
#include "StdMathMatrix.h"
#include "StdString.h"
#include "IFleurDeLysPuzzle.h"
class TGMMesh; class TGMAttachment; class TLightDescriptor; class TObjectLightingState; class TInstRenderData; class IPuzzleHint;
#include "InstanceManager.h"

enum TCryptexSolution
{
	CRYPTEX_Grail,
	CRYPTEX_Magdalene,
	CRYPTEX_Richard,
	CRYPTEX_Payens,
	CRYPTEX_Count
};



class ICryptexPuzzleTrigger : public IEntity
{
public:
	ENTITY_RTTI(ICryptexPuzzleTrigger, IEntity)
	virtual TScriptDef* GetScriptDef(); virtual unsigned int GetScriptSize(); virtual const char* GetScriptName() const;
	virtual void Prop_Serialize();
	virtual void Trigger();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void OnSolved();
	TCryptexSolution m_solution; // +0x1e0
	IObject* m_triggerWhenComplete; // +0x1e4
	IPuzzleHint* m_pPuzzleHint; // +0x1e8
	ICryptexPuzzleTrigger();
};

class ICryptexPuzzle : public IEntity
{
public:
	PROPERTY_RTTI(ICryptexPuzzle, IEntity) virtual bool IsEditorType() const { return false; }
	class TTumbler
	{
	public:
		TGMMesh* m_mesh; // +0x0
		TGMAttachment* m_attachment; // +0x4
		float m_rotationTimer; // +0x8
		float m_startAngle; // +0xc
		float m_endAngle; // +0x10
		float m_angle; // +0x14
		int m_number; // +0x18
		float m_rotationScale; // +0x1c
		unsigned char m_calcBound; // +0x20
		TVector2 m_minCoord; // +0x24
		TVector2 m_maxCoord; // +0x2c
		void Tick(float elapsed);








		TTumbler() : m_mesh(0), m_attachment(0), m_rotationTimer(0.0f), m_startAngle(0.0f), m_endAngle(0.0f), m_angle(0.0f), m_number(0), m_rotationScale(1.2f), m_calcBound(true), m_minCoord(0.0f, 0.0f), m_maxCoord(0.0f, 0.0f)
		{ }
	};
	virtual TScriptDef* GetScriptDef(); virtual unsigned int GetScriptSize(); virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void InitInLevel();
	virtual void Tick(const TGTickParams& params);
	virtual void PostRender(const TGRenderParams& params);
	virtual void UnTrigger();
	TMatrix4 m_meshMatrix; // +0x1e0
	float m_lightPosModifer; // +0x220
	TSound m_soundTumbler; // +0x224
	int m_numTumblers; // +0x284
	TGMMesh* m_lockMesh; // +0x288
	TGMMesh* m_lockMeshes[4]; // +0x28c
	TTumbler* m_tumblers; // +0x29c
	TTumbler* m_tumblerMeshes[4]; // +0x2a0
	TString m_code; // +0x2b0
	int m_selectedTumbler; // +0x2b4
	float m_selectDelay; // +0x2b8
	bool m_solved; // +0x2bc
	float m_elapsed; // +0x2c0
	float m_lightElapsed; // +0x2c4
	TRGBA m_highlight; // +0x2c8
	ICryptexPuzzleTrigger* m_trigger; // +0x2d8
	TLightDescriptor* m_leftLight; // +0x2dc
	TObjectLightingState* m_lightState; // +0x2e0
	bool m_bTimed; // +0x2e4
	float m_timer; // +0x2e8
	bool m_active; // +0x2ec
	void Trigger(TCryptexSolution solution, ICryptexPuzzleTrigger* trigger, bool bIsTeabingTrigger);
	static PuzzleControllerDirection GetControllerDirection(TVector2 controller);
	static inline IInstance* GetSingleton();
	ICryptexPuzzle();
};

class TQuestion
{
public:
	TString m_question; // +0x0
	TString m_answer[3]; // +0x4
	TString m_robertsQue; // +0x10
	TString m_teabingRetort; // +0x14
	float m_time; // +0x18
	int m_choice; // +0x1c
	int m_correctAnswer; // +0x20
	void ShuffleAnswers();
	void Prop_Serialize(TScriptDef* pScriptDef);
	TQuestion();
};
enum TEABING_STATE
{
	TEABING_STATE_STOP,
	TEABING_STATE_QUESTION_START,
	TEABING_STATE_DISPLAY_QUESTION,
	TEABING_STATE_WAITING_FOR_ANSWER,
	TEABING_STATE_ANSWER,
	TEABING_STATE_ROBERTS_QUE,
	TEABING_STATE_CORRECT_ANSWER,
	TEABING_STATE_WAIT_FOR_HUD,
	TEABING_STATE_CRYPTEX,
	TEABING_STATE_FAIL,
	TEABING_STATE_PASS
};

























class ITeabingCryptexPuzzleTrigger : public ICryptexPuzzleTrigger
{
public:
	ENTITY_RTTI(ITeabingCryptexPuzzleTrigger, ICryptexPuzzleTrigger)
	virtual TScriptDef* GetScriptDef(); virtual unsigned int GetScriptSize(); virtual const char* GetScriptName() const;
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Trigger();
	virtual void Tick(const TGTickParams& params);
	virtual void OnSolved();
	TArray<TQuestion> m_dQuestion; // +0x1f0
	TEABING_STATE m_state; // +0x1fc
	int m_questionIndex; // +0x200
	IObject* m_pTriggerOnFail; // +0x204
	int m_playingThread; // +0x208
	void DisplayQuestion();
	void Answer(const int& answer);
	void QuestionAnswer();
	void WaitForHud();
	ITeabingCryptexPuzzleTrigger();
};

extern TScriptDefTemplate<ICryptexPuzzle> __s_ICryptexPuzzleScriptDef;

inline IInstance* ICryptexPuzzle::GetSingleton()
{
	IInstance* pReturn = __s_ICryptexPuzzleScriptDef.m_pInstanceDefault;
	return pReturn && (pReturn->managerFlags & MANAGER_SINGLETON) ? pReturn : 0;
}

#endif // ICRYPTEXPUZZLE_H
