#include "StdGlobalParams.h"
#include "stdMemory.h"
#include "StdSimple.h"
#include "EngineMain.h"
#include "EGlobalConsoleInterface.h"

bool TConRenderOptions::s_bInitialized;







TConRenderOptions::TConRenderOptions()
{
	if (!s_bInitialized)
	{



		IStandard->base.pIF->lpConsole->Variables().AddVariable("scn_lightmaps", &lightmaps, "Enable lightmap rendering in scenery? (disabled at present)", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("scn_textures", &textures, "Hide textures in scenery, rendering lightmaps only? (disabled at present)", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("scn_onlyfirstlayer", &onlyfirstlayer, "Disable second through n-pass rendering (disabled at present)", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_wire", &wire, "Render wireframe", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_entities", &entities, "Render entities", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_meshes", &meshes, "Enable mesh rendering?  Disabled means render _no_ meshes.", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_characterMeshes", &characterMeshes, "Enable character mesh rendering?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_playerMesh", &playerMesh, "Render the player character?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_npcMeshes", &npcMeshes, "Render non-player characters?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_staticMeshes", &staticMeshes, "Render static meshes?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_trivialmeshes", &trivialMeshes, "Render trivially managed meshes?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_clipall", &clipall, "", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_scene", &scene, "Render scene geometry?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_collision", &collision, "Display collision info instead of scene rendering?", 0, false, -2147483646, 2147483647);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_portals", &portals, "Display portals?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_fog", &fog, "Enable depth fog?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_brushes", &brushes, "Render brushes?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_bones", &bones, "Render character bone/skeletons?", 0, false, -2147483646, 2147483647);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_reflections", &reflections, "Render reflections?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_singlesector", &singleSector, "Render only the sector containing the camera, disabling others?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_skybox", &skybox, "Should the skybox be rendered?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_skyboxonly", &skyboxOnly, "Render only the skybox, disabling other sectors?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_playeronly", &playerOnly, "Render only the player, turning off all other polygons?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_idonly", &idOnly, "Renders only the object matching the id (0 means disable this feature)", 0, false, -2147483646, 2147483647);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_particles", &particleSynth, "Enable particle rendering?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_particlebounds", &particleBoundSphere, "Display particle system render sphere bound", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_particleaxis", &particleAxis, "Display particle system world matrix", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_shadows", &shadows, "Render stencil shadows?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_water", &water, "Render water?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_stripfx", &stripFX, "Render StripFX?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_alphascene", &alphascene, "Render the alpha polygons that are part of the scene?", 0, false);
		IStandard->base.pIF->lpConsole->Variables().AddVariable("rnd_opaquescene", &opaquescene, "Render the opaque polygons that are part of the scene?", 0, false);

		s_bInitialized = true;
	}



	Defaults();

}

TConRenderOptions::~TConRenderOptions()
{
	s_bInitialized = false;
}

void TConRenderOptions::Defaults()
{
	MemSet(this, 0, sizeof(*this));
	lightmaps = textures = scene = fog = true;
	meshes = characterMeshes = playerMesh = npcMeshes = dynamicMeshes = staticMeshes = trivialMeshes = brushes = water = true;
	alphascene = opaquescene = true;
	skyboxOnly = false;
	bones = 0;
	particles = true;
	particleSynth = true;
	version = true;
	reflections = true;
	skybox = true;
	stripFX = true;

	shadows = true;

	particleAxis = false;
	particleBoundSphere = false;



}




void TDynamicParams::InitConsole()
{



	IStandard->base.pIF->lpConsole->Variables().AddVariable("fixedtick", &fixedTick, 0, 0, true, -2147483646, 2147483647);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("singletick", &singleTick, "Single tick mode", 0, true);
















	IStandard->base.pIF->lpConsole->Variables().AddVariable("gravity", &gravity, "Gravity constant", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("vsync", &vsync, "VSync amount", 0, false);



	IStandard->base.pIF->lpConsole->Variables().AddVariable("grid", &drawDebug.drawGrid, "Draw grid", 0, false, 0.0f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("watchmode", &watchMode, "Object watch mode", 0, true, -2147483646, 2147483647);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("aiDisabled", &aiDisabled, "Disables AI", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("physics", &drawPhysics, "Display physics/collision debug info", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("oldmovementdrop", &m_OldMovementDrop, "Turn on old movement drop", 0, true);










	IStandard->base.pIF->lpConsole->Variables().AddVariable("hud", &drawHUD, "HUD alpha", 0, true, -1e38f, 1e38f);

	IStandard->base.pIF->lpConsole->Variables().AddVariable("maxlights", &maxLights, "Maximum number of hardware lights", 0, true, -2147483646, 2147483647);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("shadows", &drawStencilShadows, "Render stencil shadows", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("allshadows", &drawAllShadows, "All shadow rendering", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("attachments", &drawDebug.drawAttachments, "Render attachment point debug info", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("fpsLimit", &fpsLimit, "Engine FPS limit", 0, true, -2147483646, 2147483647);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("maxFPSLimit", &maxFPSLimit, "Max Engine FPS limit", 0, true, -2147483646, 2147483647);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("charfade", &drawCharFade, "Character fade distance", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("minsoundreport", &minSoundReport, "Toggles channel sound info", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("volume", &soundVolume, "Sound volume", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("noMusic", &noMusic, "Disable in-game music", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("timermaxcount", &timerMaxCount, "Maximum number of timers to display", 0, true, -2147483646, 2147483647);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("deathtime", &deathTime, "Wait time after character death", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("watchrange", &watchRange, "Watch info render range", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("microsecondmin", &microsecondMin, "Minimum number of micro seconds to display for hierarchy timer", 0, true, -2147483646, 2147483647);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("psysDynLightsEnabled", &particleDynLightsEnabled, "Toggles dynamic lights for particle spawning", 0, true);


















































	IStandard->base.pIF->lpConsole->Variables().AddVariable("defaultfov", &defaultfov, "Default camera FOV", 0, true, 5.0f, 170.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("fov", &fov, "Current camera FOV", 0, false, 5.0f, 170.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("timeScaleSlow", &timeScale_slow, "Timescale slow setting", 0, true, 0.01f, 50.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("timeScaleFast", &timeScale_fast, "Timescale fast setting", 0, true, 0.01f, 50.0f);

	IStandard->base.pIF->lpConsole->Variables().AddVariable("transInfo", &logTransInfo, "AI Trans Info", 0, false);


	IStandard->base.pIF->lpConsole->Variables().AddVariable("god", &godMode, "Toggles god mode for player", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("useranges", &useRanges, "Use attach ranges", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("fps", &drawFPS, "Draw FPS on screen", 0, true);







	IStandard->base.pIF->lpConsole->Variables().AddVariable("characterInputDebug", &drawScriptInputDebug, "Debug character input", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("noCheat", &noCheat, "Disables tab-fly cheat", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("nogamepadCheat", &noGamepadCheat, "Disables right thumbstick or tab cheats", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("debugKillAllies", &bKillAlliesWhenUsingShiftK, "Kill Allies When Using Shift K", 0, true);


	IStandard->base.pIF->lpConsole->Variables().AddVariable("buglog", &drawBugLog, "Display bug log", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("logSplats", &bLogSplats, "Log wall splats", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("logTriggers", &bLogTriggers, "Log all triggers", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("logCinematics", &bLogCinematics, "Log cinematics", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("logMusic", &logMusic, "Log music", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("logPickupPhysics", &bLogPickupPhysics, "Log pickup physics", 0, true);


	IStandard->base.pIF->lpConsole->Variables().AddVariable("cameraDistance", &cameraDistance, 0, 0, true, 0.0f, 1000.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cameraResetDelay", &cameraResetDelay, 0, 0, true, 0.0f, 1000.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cameraCombatRange", &cameraCombatRange, 0, 0, true, 0.0f, 100000);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cameraInvertFirstVert", &cameraInvertFirstVert, 0, 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cameraInvertThirdVert", &cameraInvertThirdVert, 0, 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("cameraInvertThirdHoriz", &cameraInvertThirdHoriz, 0, 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("debugCamera", &debugCamera, 0, 0, false);


	IStandard->base.pIF->lpConsole->Variables().AddVariable("gamma", &gamma, "Gamma setting", 0, false, 0.5f, 5.5f);


	IStandard->base.pIF->lpConsole->Variables().AddVariable("triggerLogUnnamed", &triggerLogUnnamed, 0, 0, true);


	IStandard->base.pIF->lpConsole->Variables().AddVariable("earAtCam", &earAtCam, 0, 0, false);


	IStandard->base.pIF->lpConsole->Variables().AddVariable("particleAxisSize", &particleAxisSize, 0, 0, false, -1e38f, 1e38f);



	IStandard->base.pIF->lpConsole->Variables().AddVariable("volumemusic", &soundVolumeMusic, "Music volume", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("volumefx", &soundVolumeFX, "Sound FX volume", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("volumevoice", &soundVolumeVoice, "Dialog volume", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("rumble", &rumble, "Allow controller rumble", 0, true);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("logRumble", &logRumble, "Log out controller rumble", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("rumbleScale", &rumbleScale, "Allow global tuning of rumble", 0, false, 0.0f, 1.0f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("tips", &tips, "Show in-game tips", 0, true);


	IStandard->base.pIF->lpConsole->Variables().AddVariable("debugtest", &debugTest, 0, 0, false);

	IStandard->base.pIF->lpConsole->Variables().AddVariable("mousespeed", &rMouseSpeed, "Mouse speed", 0, true, -1e38f, 1e38f);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("dhAimDebug", &dhAimDebug, "Aim Debug display", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("disableIK", &dhDisableIK, "Disable IK aim", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("dhAIDebug", &dhAIDebug, "AI debug info", 0, false);
	IStandard->base.pIF->lpConsole->Variables().AddVariable("dbgPrefChar", &dbgPrefChar, "Debug display preferred character", 0, false, -2147483646, 2147483647);


	IStandard->base.pIF->lpConsole->Variables().AddVariable("dbanim", &dbAnim, 0, 0, false);



	IStandard->base.pIF->lpConsole->LoadVariables();


}

void TDynamicParams::Defaults()
{



	fpsLimit = 0;
	maxFPSLimit = 60;
	timerAveraging = true;
	timerUpdateWhileFrozen = false;

	animatedFrameCapture = false;

	allowFixedCharLights = true;

	video_width = 0;
	video_height = 0;
	video_bpp = 0;

	drawChunkBounds = false;
	drawWarning = false;
	drawPhysics = false;
	drawProjectiles = false;
	m_OldMovementDrop = false;

	testDynamicLight = false;
	debugCamera = false;
	drawCameras = false;
	bHighResTextures = true;
	bHighResMesh = true;
	layerRender = 15;
	drawDriverStats = false;
	drawBorderX = drawBorderY = 50;
	gravity = true;

	noCinematics = false;
	ffAllCinematics = false;
	noReactions = false;
	noMusic = false;
	chunkPhysics = true;
	magGravity = 384.0f;
	soundVolume = 1.0f;
	microsecondMin = 0;
	minSoundReport = false;
	soundVolumeMusic = 0.8f;
	soundVolumeFX = 0.8f;
	soundVolumeVoice = 0.95f;
	vsync = true;
	noCheat = false;



	noGamepadCheat = false;

	tanfov = 0.0f;
	timeScale = 1.0f;
	timeScale_slow = 0.2f;
	timeScale_fast = 2.0f;
	fov = defaultfov = 65.0f;
	fogScale = 1.0f;
	meshLOD = 1.0f;
	maxLights = 8;
	alwaysHaveStake = true;
	nDifficultyLevel = 0;
	aiOmnipotent = false;
	aiPlayerInvisible = false;
	aiTargetPlayer = false;
	aiPaths = false;
	aiCoverPoints = false;
	aiDrawFOV = false;
	aiDrawFormations = false;
	aiDifficultyLevel = 2;
	forcedMove = -1;
	drawCharFade = true;
	useRanges = false;
	aiDisabled = false;
	noMakeNoise = false;
	aiLearningDisabled = false;
	aiAttackDisabled = false;
	armageddon = false;
	godMode = false;
	deathMode = false;
	watchRange = 256.0f;
	useScoot = false;
	drawBugLog = true;
	drawScreenText = 1.0f;
	drawNormals = false;
	drawCylinders = true;
	drawMeshOrigin = false;
	preDynamicLight = 0.0f;
	testLights = true;
	ambientIntensity = 0.2f;
	fixedTick = 0;
	singleTick = false;
	drawDismemberment = false;
	drawShadowMesh = false;
	drawPortals = false;
	drawHUD = 1.0f;
	fHUDAlpha = 1.0f;
	drawWalkable = false;
	drawHearts = false;
	drawDynamicHeights = false;
	drawPushBones = false;
	drawWatch = false;
	drawHealth = false;
	displayBumpBounds = 0;
	displaySwayingMeshQuadTrees = 0;
	drawHitCombos = true;
	showGameplayInfo = true;
	drawStaticShadows = false;
	drawStencilShadows = drawAllShadows = true;
	timerMaxCount = 20;
	drawShadowVolumes = false;
	drawFPS = false;
	drawScriptInputDebug = false;
	bPlayerIsInvincible = true;
	deathTime = 4.0f;
	flagDebug = false;
	drawScreenReferences = false;
	aiProfileLevel = 1000;
	debugTest = false;
	rMouseSpeed = 0.5f;
	bTriggerTest = false;
	bCharacterSkinDamageDebug = false;

	showAwakeCharacters = false;

	logMusic = false;
	bLogSplats = false;
	bLogTriggers = false;
	bLogCinematics = false;
	bLogPickupPhysics = false;

	watchMode = 0;

	cameraDistance = 100.0f;
	cameraResetDelay = 3.0f;
	cameraCombatRange = 180.0f;
	cameraInvertFirstVert = false;
	cameraInvertThirdVert = false;
	cameraInvertThirdHoriz = false;

	latestSaveGame.Empty();

	gamma = 1.0f;
	gammaMultiplier = 1.0f;

	inputstream = 0;
	defaultSpawnInputStream = -2;

	triggerLogUnnamed = false;

	earAtCam = false;
	everythingEquipable = false;
	logTransInfo = false;
	specialFaces = false;
	chunkVelFact = 1.0f;

	particleTimeLimit = 10.0f;
	particleTimeShow = false;
	particleDynLightsEnabled = true;
	particleAxisSize = 20.0f;

	controllerConfig = 1;
	disableSplineCams = false;


	showNoText = true;
	rumble = true;




	logRumble = false;
	rumbleScale = 1.0f;

	tips = true;
	headphones = false;

	drawFuturePosition = false;

	counters = true;

	debugSprites = false;

	drawDebug.Defaults();
	conRenderOptions.Defaults();

	renderSurfaces = false;
	bDebugCarryRules = false;

	disableShutDownCharacters = false;
	bKillAlliesWhenUsingShiftK = false;

	dbAnim = false;
	dbCharacter = false;


	dhAimDebug = false;
	dhDisableIK = false;
	dhAIDebug = false;
	dbgPrefChar = 0;
}
