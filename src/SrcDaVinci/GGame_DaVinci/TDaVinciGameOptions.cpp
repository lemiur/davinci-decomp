#include "TGDaVinciInterface.h"
#include "StdSimple.h"
#include "EGInterface.h"
#include "EGlobalConsoleInterface.h"

TDaVinciGameOptions* TDaVinciGameOptions::sm_pInstance;
























TDaVinciGameOptions::TDaVinciGameOptions()
{
	m_autoSolveTimer = 0;

	m_RenderAHO = false;
	m_EnableMouseSmoothing = false;

	m_RenderLedgeShimmyDebugInfo = false;
	m_bLoadPersistentData = false;
	m_RenderPushObjectGrid = false;
	m_CivilianDebug = false;
	m_loadSessionFromIOP = false;
	m_bDebugPhysics = false;
	m_checkpointLoaded = false;

	m_DrawSpline = false;
	m_bVerminDebug = false;

	m_CheckpointIndex = -1;
	m_CameraIndex = 0;
	m_CombatCameraMode = 1;
	m_lastMapIndex = 0;

	m_playerOneInputStream = -1;




}

// The options the console can set from the constants file.
inline void TDaVinciGameOptions::AddConstants()
{
	IStandard->base.pIF->lpConsole->Constants().AddConstant("LoadSessionFromIOP", &m_loadSessionFromIOP);
	IStandard->base.pIF->lpConsole->Constants().AddConstant("Player1InputStream", &m_playerOneInputStream, -2147483646, 2147483647);
	IStandard->base.pIF->lpConsole->Constants().AddConstant("v_outromovie", &m_outroMovie);
}


void TDaVinciGameOptions::Init()
{
	sm_pInstance = new TDaVinciGameOptions;
	sm_pInstance->AddConstants();
}









void TDaVinciGameOptions::Tick(float elapsed)
{
	if (m_autoSolveTimer > 0.0f)
	{
		m_autoSolveTimer -= elapsed;
	}
}

unsigned char AutoSolvePuzzle()
{
	return TDaVinciGameOptions::GetInstance()->m_autoSolveTimer > 0.0f;
}
