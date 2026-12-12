#include "IStaticManager.h"
#include "InstanceManager.h"
#include "GOTypes.h"
#include "GO.h"
#include "EGInterface.h"
#include "StdGlobalParams.h"
#include "GameAPIScene.h"
#include "EGlobalConsoleInterface.h"

int IStaticManager::s_staticManagerDisplayLevel;





















IMPLEMENT_INSTANCE(IStaticManager, "IObject")








IStaticManager::IStaticManager()
	: m_exportTimeStaticCount(0)
{















	managerFlags |= 0x10000000;


	managerFlags |= 8;
	managerFlags |= 0x20000000;
	managerFlags |= 0x40;
}




IStaticManager::~IStaticManager()
{
}




void IStaticManager::Tick(const TGTickParams& params)
{
	IObject::Tick(params);
}




bool IStaticManager::Init()
{

	IStandard->base.pIF->lpConsole->Variables().AddVariable("DisplayStaticManager", &s_staticManagerDisplayLevel, 0, 0, false, -2147483646, 2147483647);

	if (!IObject::Init())
		return false;






	TGO::Collision_SetParams(this, 5, 0);

	IStandard->base.pIF->pRes->Push_DepartmentWarningCategory(TWarningCategory(5));
	bool status = m_manager.Init(this);
	IStandard->base.pIF->pRes->Pop_DepartmentWarningCategory();

	return status;
}




void IStaticManager::RenderAsSectorManager(int iSector, bool alphaMode, bool isFinalSector, float fTimeElapsed)
{



	TConRenderOptions* pOptions = &IStandard->base.pIF->pDynamicParams->conRenderOptions;
	if (!pOptions->trivialMeshes || !pOptions->meshes || pOptions->playerOnly || pOptions->idOnly)
		return;

	if (m_ep3HackMission7 == iSector)
	{



		if (alphaMode)
			return;

		m_manager.Render(iSector, false, isFinalSector, fTimeElapsed);
		m_manager.Render(iSector, true, isFinalSector, fTimeElapsed);
	}

	else
	{
		m_manager.Render(iSector, alphaMode, isFinalSector, fTimeElapsed);
	}





}







void IStaticManager::Render(const TGRenderParams&) {}







void IStaticManager::Event_Bump(const TEventParams_Bump&, TEventOutput_Bump&) {}







void IStaticManager::Event_TakeDamage(TEventParams_TakeDamage& params) { params.m_bDestroyObject = false; }




void IStaticManager::Prop_Serialize()
{
	IObject::Prop_Serialize();
	m_manager.Prop_Serialize(&__s_IStaticManagerScriptDef);
}
