// IInfoBound.cpp -- info bounds: trigger bounds typed for other code to ask about, and the hide bounds characters hide in.
// Line table: IInfoBound.h, ITrigger.h, InstanceManager.h

#include "IInfoBound.h"
#include "InstanceManager.h"
#include "ICharacter.h"
#include "GO.h"











IMPLEMENT_INSTANCE(IInfoBound, "ITriggerBound")
IMPLEMENT_OBJECT(IHideBound, IInfoBound)

char* g_dInfoBoundDesc[] =
{
	"Undefined",
	"No Falling Damage",
	"Crouching Placeholder",
	"Fire Bound",
	"Safe Ledge Jump",
	"Crunch Cam Alert",
	"Hide Bound",
	"Danger Bound",
	"No Jump Bound",
	"No Drop Bound",
	"Imbalance Bound",
	"Force Cam Rel Bound",
	"Block TTP",
	"Tutorial Bound",
	"Dip Dirty",
	"Cinematic End for 1-3",
	"Disable Ledges For AI",
	"Static Subway",
	"Gabe Cinematic Bound",
	"Wall Hug - Ground to Right",
	"Wall Hug - Ground to Left",
	"Joes Momma Sez Stop-Drop-Roll",
	"Shanna Ray -vs- Trane Toss Bound",
	"Shanna Ray -vs- Trane Final Side Battle",
	"No Spin - Allow key pickup",
	"Trane and Gabe - Buddy VSB",
	"Vertical Nav - AI Let Go",
	"Force Combat Camera",
	"Glass Wall Refuse",
	"Cop Arrest Only",
	"Shanna - No Shooting",
	"AI Graffiti - On Hold",
	"AI Graffiti - Disengage",
	"No Look Back Camera",
	"Tramnet Tower Platform",
	0
};











IInfoBound::IInfoBound()
{
	m_type = 0;
	managerFlags |= 0x80;
}

void IInfoBound::Prop_Serialize()
{
	ITriggerBound::Prop_Serialize();

	__s_IInfoBoundScriptDef.Prop_AddDrp("Type", m_type, 0, g_dInfoBoundDesc)->SetHelpText("You must select a type.");
}

/* static */ bool IInfoBound::IsInInfoBound(const IObject* pObject, unsigned int type)
{
	if (type >= INFOBOUND_TYPE_COUNT)
	{

		return false;
	}

	if (!pObject)
		return false;


	for (int n = 0; n < pObject->m_dTouching.Length(); n++)
	{
		IObject* pTouching = TGO::GetObject(pObject->m_dTouching[n].objectId);

		if (pTouching && pTouching->IsTypeOf(IInfoBound::GetRTTI()))
		{
			if (static_cast<IInfoBound*>(pTouching)->m_type == type)
				return true;
		}
	}

	return false;
}











































































void THideBound::Prop_Serialize(TScriptDef* scriptDef)
{
	scriptDef->Prop_AddFlt("Sight Range", m_sightRange, 0, 0.0f, 1000.0f);
	scriptDef->Prop_AddFlt("Noise Range", m_noiseRange, 0, 0.0f, 1000.0f);
	scriptDef->Prop_AddInstList("Search Triggers", m_searchTriggers, 256, 0)->nSlayEdPropType = 2;
	scriptDef->Prop_AddInstList("Hide Points", m_hidePoints, 256, 0)->nSlayEdPropType = 2;
}

















IHideBound::IHideBound()
	: m_hideBound(this)
{
	m_type = INFOBOUND_HIDE;
	m_triggerOnlyOnce = false;
}

void IHideBound::Prop_Serialize()
{
	IInfoBound::Prop_Serialize();
	m_hideBound.Prop_Serialize(GetClassScriptDef());
}

void IHideBound::Event_Touch(const TEventParams_Touch& params)
{
	IInfoBound::Event_Touch(params);
	if (ICharacter* pCharacter = rtti_cast<ICharacter>(params.m_pObject))
		pCharacter->Event_EnterHideBound(&m_hideBound);
}

void IHideBound::Event_UnTouch(const TEventParams_UnTouch& params)
{
	IInfoBound::Event_UnTouch(params);
	if (ICharacter* pCharacter = rtti_cast<ICharacter>(params.m_pObject))
		pCharacter->Event_ExitHideBound(&m_hideBound);
}









IMPLEMENT_OBJECT(IHideVolume, IInvisibleBrush)
IHideVolume::IHideVolume() : m_hideBound(this)
{
	managerFlags |= 0x40;
	m_bCollideWithObjects = false;
}





unsigned int IHideVolume::GenerateCollisionClass() { return 0x29c; }





unsigned int IHideVolume::GetCollisionPhysClasses() { return 0x8; }

void IHideVolume::Prop_Serialize()
{
	IInvisibleBrush::Prop_Serialize();
	m_hideBound.Prop_Serialize(GetClassScriptDef());
}







void IHideVolume::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }


bool IHideVolume::Init()
{
	return IInvisibleBrush::Init();
}



void IHideVolume::Event_Touch(const TEventParams_Touch& params)
{
	IInvisibleBrush::Event_Touch(params);
	if (ICharacter* pCharacter = rtti_cast<ICharacter>(params.m_pObject))
		pCharacter->Event_EnterHideBound(&m_hideBound);
}

void IHideVolume::Event_UnTouch(const TEventParams_UnTouch& params)
{

	if (ICharacter* pCharacter = rtti_cast<ICharacter>(params.m_pObject))
		pCharacter->Event_ExitHideBound(&m_hideBound);
}
