#include "ICryptexPuzzle.h"
#include "ShellCommonScreenItems.h"
#include "GO.h"


































































































IMPLEMENT_INSTANCE(ICryptexPuzzleTrigger, "IEntity")
ICryptexPuzzleTrigger::ICryptexPuzzleTrigger() : m_solution(CRYPTEX_Magdalene) {


	m_triggerWhenComplete = 0;
	m_pPuzzleHint = 0;
}























































// UNWRITTEN: char* GetLocalizedSoultionText(int index)
// {
















// }

// UNWRITTEN: void ICryptexPuzzleTrigger::Prop_Serialize()
// {




// }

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
// UNWRITTEN: ICryptexPuzzle::ICryptexPuzzle()
// {
//   int i;



















// }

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



// UNWRITTEN: void ICryptexPuzzle::InitInLevel() { }
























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

// UNWRITTEN: void ICryptexPuzzle::UnTrigger()
// {




















// }
















// UNWRITTEN: TQuestion::TQuestion()
// {




// }

// UNWRITTEN: void TQuestion::Prop_Serialize(TScriptDef* pScriptDef)
// {








// }




















IMPLEMENT_INSTANCE(ITeabingCryptexPuzzleTrigger, "ICryptexPuzzleTrigger")
// UNWRITTEN: ITeabingCryptexPuzzleTrigger::ITeabingCryptexPuzzleTrigger()
// {






// }

// UNWRITTEN: void ITeabingCryptexPuzzleTrigger::Prop_Serialize()
// {




// }

// UNWRITTEN: unsigned char ITeabingCryptexPuzzleTrigger::Init()
// {
//   unsigned int i;
//   unsigned int num;










// }

// UNWRITTEN: void ITeabingCryptexPuzzleTrigger::Trigger()
// {



// }











// UNWRITTEN: void ITeabingCryptexPuzzleTrigger::DisplayQuestion()
// {



































// }

// UNWRITTEN: void ITeabingCryptexPuzzleTrigger::Answer(const int& answer)
// {







// }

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
