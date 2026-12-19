// Line table: IStatic.h, InstanceManager.h
#include "IStatic.h"
#include "ObjectLightingState.h"








































// UNWRITTEN: char* IStatic::GetScriptName() const { }









// UNWRITTEN: float IStatic::GetDistanceFade() { }

// UNWRITTEN: unsigned char IStatic::Render_Init(TRenderGameData* pData)
// {







// }


// UNWRITTEN: void IStatic::Render(const TGRenderParams& params)
// {
//   TColor ambient;
//   TVector delta;
//   float lSquared;
//   float distance;
















































// }

// UNWRITTEN: IStatic::IStatic()
// {
























































// }


IStatic::~IStatic()
{
}


void IStatic::LightState_Init()
{
	if (pLightingState)
		return;

	if (m_LightByLocalLightsOnly)
		pLightingState = new TStaticLocalLightObjectLightingState(this);
	else
		pLightingState = new TStaticObjectLightingState(this);
}























































// UNWRITTEN: unsigned char IStatic::Init()
// {
















// }

// UNWRITTEN: void IStatic::InitBounds()
// {




// }


// UNWRITTEN: void IStatic::InitInLevel()
// {

// }

// UNWRITTEN: void IStatic::Event_Die(TEventParams_Die& params)
// {



// }

// UNWRITTEN: void IStatic::Event_Delete()
// {



// }

// UNWRITTEN: void IStatic::Ghost()
// {




// }

// UNWRITTEN: void IStatic::UnGhost()
// {




// }


// UNWRITTEN: void IStatic::GetMeshBound(TArray<const TMeshBoundInfo::TBound*>& dBound)
// {
//   TBoundBox boundBox;











// }












































// UNWRITTEN: unsigned char IStatic::SlayEd_CanBeManaged()
// {
//   TString throwAwayStr;

// }
// UNWRITTEN: unsigned char IStatic::SlayEd_CanBeManaged(TString&)
// {



























































































































// }


// UNWRITTEN: void IStatic::Prop_Serialize()
// {


















































// }



































// UNWRITTEN: void IStatic::Tick(const TGTickParams& params)
// {

// }












// UNWRITTEN: void IStatic::Trigger()
// {

// }







// UNWRITTEN: void IStatic::UnTrigger() { }


// UNWRITTEN: unsigned char IStatic::Lighting_UseStatic(TLightingUseStatic& aLightingUseStatic)
// {


// }
