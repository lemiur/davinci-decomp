#include "TTelemetry.h"

TTelemetry* g_objectTelemetry;
TTelemetry* g_cameraTelemetry;
TTelemetry* g_charMeshTelemetry;
bool g_telemetryEnabled;
int TTelemetry::m_activeCount;
bool TTelemetry::m_bConsoleActive;
bool TTelemetry::m_bFreeCamera;




























































































// UNWRITTEN: void TTelemetryTransform::PreRender()














TTelemetryCharMesh::TTelemetryCharMesh(int id) : m_Id(id)
{















}


// UNWRITTEN: void TTelemetryCharMesh::PreRender()
// Needs TMeshModelInterface's BoneAnim_SetBoneSnapShot (slot 59) through ICharacter::m_pMesh.











































TTelemetry::~TTelemetry()
{




}













void TTelemetry::Init() {}



void TTelemetry::Exit()
{
	if (g_objectTelemetry)
	{
		delete g_objectTelemetry;
		g_objectTelemetry = 0;
	}
	if (g_cameraTelemetry)
	{
		delete g_cameraTelemetry;
		g_cameraTelemetry = 0;
	}
	if (g_charMeshTelemetry)
	{
		delete g_charMeshTelemetry;
		g_charMeshTelemetry = 0;
	}
}






















































































void TTelemetry::TickAll() {}














void TTelemetry::PreRenderAll() {}














void TTelemetry::RenderAll() {}




































































void TTelemetry::Add(TTelemetryElement* pElement)
{



	// Nothing records in this build, so the element is dropped.
	delete pElement;

}
