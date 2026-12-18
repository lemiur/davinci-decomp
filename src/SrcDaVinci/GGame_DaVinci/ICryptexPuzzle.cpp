#include "ICryptexPuzzle.h"
#include "ShellCommonScreenItems.h"
#include "GO.h"
#include "Main.h"
#include "IDaVinciGameShell.h"
#include "PuzzleHUD.h"
#include "EGInterface.h"
#include "StdGlobalParams.h"
#include "StdSimple.h"
#include "EngineMain.h"


















































































char* CRYPTEX_SOLUTIONS[CRYPTEX_Count + 1] = { "GRAIL", "MAGDALENE", "RICHARD", "PAYENS", 0 };
char* DUTCH_CRYPTEX_SOLUTIONS[CRYPTEX_Count + 1] = { "GRAAL", "MAGDALENA", "RICHARD", "PAYENS", 0 };
char* FRENCH_CRYPTEX_SOLUTIONS[CRYPTEX_Count + 1] = { "GRAAL", "MADELEINE", "RICHARD", "PAYENS", 0 };
char* GERMAN_CRYPTEX_SOLUTIONS[CRYPTEX_Count + 1] = { "GRAL", "MAGDALENA", "RICHARD", "PAYENS", 0 };
char* ITALIAN_CRYPTEX_SOLUTIONS[CRYPTEX_Count + 1] = { "GRAAL", "MADDALENA", "RICHARD", "PAYENS", 0 };
char* SPANISH_CRYPTEX_SOLUTIONS[CRYPTEX_Count + 1] = { "GRIAL", "MAGDALENA", "RICHARD", "PAYENS", 0 };
TIDString hudname;


IMPLEMENT_INSTANCE(ICryptexPuzzleTrigger, "IEntity")
ICryptexPuzzleTrigger::ICryptexPuzzleTrigger() : m_solution(CRYPTEX_Magdalene) {


	m_triggerWhenComplete = 0;
	m_pPuzzleHint = 0;
}























































char* GetLocalizedSoultionText(int index)
{

	const char* language = *IStandard->base.pIF->pStaticParams->strLanguage_text;


	if (StrICmp(language, "dutch") == 0)
		return DUTCH_CRYPTEX_SOLUTIONS[index];
	if (StrICmp(language, "french") == 0)
		return FRENCH_CRYPTEX_SOLUTIONS[index];
	if (StrICmp(language, "german") == 0)
		return GERMAN_CRYPTEX_SOLUTIONS[index];
	if (StrICmp(language, "italian") == 0)
		return ITALIAN_CRYPTEX_SOLUTIONS[index];

	return StrICmp(language, "spanish") ? CRYPTEX_SOLUTIONS[index] : SPANISH_CRYPTEX_SOLUTIONS[index];


}

void ICryptexPuzzleTrigger::Prop_Serialize()
{
	IObject::Prop_Serialize();
	__s_ICryptexPuzzleTriggerScriptDef.Prop_AddDrp("Solution", (unsigned int&)m_solution, 0, CRYPTEX_SOLUTIONS);
	__s_ICryptexPuzzleTriggerScriptDef.Prop_AddInst<IObject>("Trigger When Complete", m_triggerWhenComplete, 0)->nSlayEdPropType = 2;
	__s_ICryptexPuzzleTriggerScriptDef.Prop_AddInst<IPuzzleHint>("Puzzle Hint Object", m_pPuzzleHint, 0);
}

void ICryptexPuzzleTrigger::Trigger()
{
	static_cast<ICryptexPuzzle*>(ICryptexPuzzle::GetSingleton())->Trigger(m_solution, this, false);
	TGO::FreezeCamera(true);
}

void ICryptexPuzzleTrigger::OnSolved()
{
	SendTrigger(m_triggerWhenComplete, false);
}








void ICryptexPuzzleTrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) { }


IMPLEMENT_INSTANCE(ICryptexPuzzle, "IEntity")
ICryptexPuzzle::ICryptexPuzzle()
{
	managerFlags |= 0x100408;
	managerFlags |= MANAGER_SINGLETON;

	m_trigger = 0;
	m_solved = false;
	m_selectedTumbler = 0;
	m_numTumblers = 9;
	m_lockMesh = 0;
	m_elapsed = 0.0f;
	m_lightElapsed = 0.0f;
	m_highlight = TRGBA(1.0f, 1.0f, 1.0f, 1.0f);
	for (int i = 0; i < 4; i++)
		m_lockMeshes[i] = 0;

	m_lightState = 0;
	m_leftLight = 0;

	m_bTimed = false;
	m_timer = 0.0f;
	m_active = false;
}

// UNWRITTEN: unsigned char ICryptexPuzzle::Init()
// {
//   unsigned char testBox;
//   TCryptexSolution solution;
//   char* meshNames[4];
//   char* germanMeshName;
//   unsigned char isGerman;
//   int i;
//   TGMMeshSpec spec;
//   int i;
//   TGMMeshSpec spec;
//   TGMMeshSpec germanSpec;
//   int i;
//   TGMMeshSpec spec;
//   int i;




























































































































































// }



void ICryptexPuzzle::InitInLevel() { }
























// UNWRITTEN: PuzzleControllerDirection ICryptexPuzzle::GetControllerDirection(TVector2 controller)
// {
//   float angle;
//   float temp;
//   PuzzleControllerDirection direction;


























// }

// UNWRITTEN: void ICryptexPuzzle::Tick(const TGTickParams& params)
// {
//   INPUT_STREAM stream;
//   unsigned char rotating;
//   int i;
//   int i;
//   PuzzleControllerDirection direction;
//   float t;
//   float modT;
//   TIDString hudName;
//   signed char @38248;




























































































































































































































// }



















// UNWRITTEN: void ICryptexPuzzle::TTumbler::Tick(float elapsed)
// {
//   TMatrix4 mat;
//   float t;
//   TRotation rot;














// }















































































// UNWRITTEN: void ICryptexPuzzle::PostRender(const TGRenderParams& params)
// {
//   float cryptexScale;
//   TMatrix4 camMtx;
//   TMatrix4 world;
//   int i;
//   TGMMesh* currentMesh;






































// }

// UNWRITTEN: unsigned char L_UpdateLeftLight(TDynLightParams& params)
// {
//   ICryptexPuzzle* puzzle;
//   TVector lightPos;






// }

// UNWRITTEN: void ICryptexPuzzle::Trigger(TCryptexSolution solution, ICryptexPuzzleTrigger* trigger, bool bIsTeabingTrigger)
// {
//   IPuzzleHint* hint;
//   unsigned char valid;

























































// }

void ICryptexPuzzle::UnTrigger()
{
	if (IDaVinciGameShell::m_instance->IsGameHudTransitioning() == true)
		return;



	Ghost();
	IDaVinciGameShell::m_instance->HideForegroundGui(hudname);
	TPuzzleHUDManager::GetHUD()->Hide(true);

	m_active = false;

	if (m_leftLight)
		TGOLight::DynLight_Delete(m_leftLight);
	m_leftLight = 0;





	TGO::FreezeCamera(false);
}
















TQuestion::TQuestion()
	: m_time(10.0f), m_choice(0), m_correctAnswer(1)
{



}

void TQuestion::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddStr("Question Tag", m_question, 0);
	pScriptDef->Prop_AddStr("Answer1 Tag", m_answer[0], 0);
	pScriptDef->Prop_AddStr("Answer2 Tag", m_answer[1], 0);
	pScriptDef->Prop_AddStr("Answer3 Tag", m_answer[2], 0);
	pScriptDef->Prop_AddInt("Correct Answer", m_correctAnswer, 0, 1, 3);
	pScriptDef->Prop_AddStr("Roberts Line", m_robertsQue, 0);
	pScriptDef->Prop_AddStr("Teabing Retort", m_teabingRetort, 0);
	pScriptDef->Prop_AddFlt("Cyptex time", m_time, 0, 0.0f, 1000.0f);
}


// TQuestion::ShuffleAnswers -- Moves the correct answer to a random slot three times (name not recorded: always inlined).
inline void TQuestion::ShuffleAnswers()
{
	for (unsigned int j = 0; j < 3; j++)
	{
		int r = TGO::RandInt(2);
		if (r != m_correctAnswer - 1)
		{
			TString tmp(m_answer[r]);
			m_answer[r] = m_answer[m_correctAnswer - 1];
			m_answer[m_correctAnswer - 1] = tmp;
			m_correctAnswer = r + 1;
		}
	}
}



IMPLEMENT_INSTANCE(ITeabingCryptexPuzzleTrigger, "ICryptexPuzzleTrigger")
ITeabingCryptexPuzzleTrigger::ITeabingCryptexPuzzleTrigger()
	: m_state(TEABING_STATE_STOP), m_questionIndex(0), m_pTriggerOnFail(0), m_playingThread(0)
{




	managerFlags |= 0x8;
}

// UNWRITTEN: void ITeabingCryptexPuzzleTrigger::Prop_Serialize()
// {




// }

bool ITeabingCryptexPuzzleTrigger::Init()
{
	if (!ICryptexPuzzleTrigger::Init())
		return false;
	unsigned int i;
	unsigned int num;
	for (i = 0, num = m_dQuestion.Length(); i < num; i++)
	{
		if (m_dQuestion[i].m_robertsQue.IsEmpty())
			m_dQuestion[i].m_robertsQue = "blank";
		m_dQuestion[i].ShuffleAnswers();
	}

	return true;
}

void ITeabingCryptexPuzzleTrigger::Trigger()
{
	m_state = TEABING_STATE_QUESTION_START;
	m_questionIndex = 0;

	TManager_DaVinci::m_pInstance->PauseGameplay(true, 0);
}










// UNWRITTEN: void ITeabingCryptexPuzzleTrigger::DisplayQuestion()
// {



































// }

void ITeabingCryptexPuzzleTrigger::Answer(const int& answer)
{
	TGO::FreezeCamera(false);

	if (answer == 0)
		m_state = TEABING_STATE_FAIL;

	m_dQuestion[m_questionIndex].m_choice = answer - 1;
	m_state = TEABING_STATE_ANSWER;
}

// UNWRITTEN: void ITeabingCryptexPuzzleTrigger::QuestionAnswer()
// {
//   unsigned char bCorrectAnswer;





















// }











// UNWRITTEN: void ITeabingCryptexPuzzleTrigger::WaitForHud()
// {
//   TMatrix4 mat;



















// }


























































// UNWRITTEN: void ITeabingCryptexPuzzleTrigger::Tick(const TGTickParams& params)
// {








































// }






void ITeabingCryptexPuzzleTrigger::OnSolved() { }
