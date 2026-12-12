#ifndef STDGLOBALPARAMS_H
#define STDGLOBALPARAMS_H

#include "StdString.h"

class TDebugDrawOptions
{
public:
	float drawGrid;
	bool drawBoundingSpheres;
	bool drawBoxes;
	bool drawFacing;
	bool drawVelocity;
	bool drawTarget;
	bool drawSpeed;
	bool drawBoneData;
	bool drawAttachments;
	bool drawTweening;
	bool drawTargeting;
	bool drawCinematics;
	bool drawHeldPhysics;
	bool drawCapsuleTrace;
	bool drawPickupInWorldTests;
	bool drawAHO;
	bool drawBoundInfo;
	bool drawCineNodes;
	bool ignoreZ;
	bool drawLedgeStepping;

	void Defaults()
	{
		drawGrid = 0.0f;
		drawBoundingSpheres = false;
		drawBoxes = false;
		drawFacing = false;
		drawVelocity = false;
		drawTarget = false;
		drawSpeed = false;
		drawBoneData = false;
		drawAttachments = false;
		drawTweening = false;
		drawCineNodes = false;
		drawTargeting = false;
		drawCinematics = false;
		drawHeldPhysics = false;
		drawCapsuleTrace = false;
		drawPickupInWorldTests = false;
		drawAHO = false;
		ignoreZ = false;
		drawLedgeStepping = false;
		drawBoundInfo = false;
	}

};

class TConRenderOptions
{
public:
	static bool s_bInitialized;
	bool lightmaps;
	bool textures;
	bool wire;
	bool entities;
	bool water;
	bool skybox;
	bool skyboxOnly;
	bool noAlphaPolys;
	bool playerOnly;
	bool meshes;
	bool characterMeshes;
	bool playerMesh;
	bool npcMeshes;
	bool dynamicMeshes;
	bool staticMeshes;
	bool trivialMeshes;
	bool clipall;
	bool brushes;
	bool stripFX;
	bool alphascene;
	bool opaquescene;

	int bones;
	bool shadows;
	bool particles;
	bool particleSynth;
	bool particleBoundSphere;
	bool particleAxis;
	bool scene;

	int collision;
	bool portals;
	bool fog;
	bool onlyfirstlayer;
	bool version;
	bool reflections;
	bool singleSector;

	int idOnly;
	void Defaults();
	~TConRenderOptions();
	TConRenderOptions();
};

class TDynamicParams
{
public:
	int fixedTick;
	bool singleTick;
	bool drawDismemberment;
	bool drawShadowMesh;
	bool drawPortals;
	float drawHUD;
	float fHUDAlpha;
	bool allowFixedCharLights;
	bool bLogSplats;
	bool bLogTriggers;
	bool bLogCinematics;
	bool logMusic;
	bool bLogPickupPhysics;
	bool testDynamicLight;
	bool drawChunkBounds;
	bool drawWarning;
	bool drawPhysics;
	bool drawProjectiles;
	bool m_OldMovementDrop;
	bool aiOmnipotent;
	bool aiPlayerInvisible;
	bool aiTargetPlayer;
	bool aiPaths;
	bool aiCoverPoints;
	bool aiDrawFOV;
	bool aiDrawFormations;

	int aiDifficultyLevel;
	int nDifficultyLevel;
	bool alwaysHaveStake;
	bool noReactions;
	bool drawWalkable;
	bool drawHearts;
	bool drawDynamicHeights;
	bool drawPushBones;
	bool drawWatch;
	bool drawHealth;
	bool drawStaticShadows;
	bool drawAllShadows;
	bool drawStencilShadows;
	bool drawShadowVolumes;
	bool drawFPS;
	bool drawScriptInputDebug;
	bool bPlayerIsInvincible;

	int displayBumpBounds;
	int displaySwayingMeshQuadTrees;
	bool drawHitCombos;
	bool showGameplayInfo;
	bool drawBugLog;
	bool drawMeshOrigin;
	bool drawNormals;
	bool drawCylinders;
	bool drawCharFade;
	bool drawFuturePosition;
	bool counters;
	bool drawDriverStats;
	bool flagDebug;
	bool drawScreenReferences;
	float drawScreenText;
	int drawBorderX;
	int drawBorderY;
	bool debugSprites;

	TDebugDrawOptions drawDebug;
	TConRenderOptions conRenderOptions;
	float meshLOD;
	int maxLights;
	bool gravity;
	bool chunkPhysics;
	bool vsync;

	int fpsLimit;
	int maxFPSLimit;
	bool noCinematics;
	bool ffAllCinematics;
	bool disableShutDownCharacters;
	bool bKillAlliesWhenUsingShiftK;
	bool aiDisabled;
	bool noMakeNoise;
	bool aiLearningDisabled;
	bool aiAttackDisabled;
	bool armageddon;
	bool godMode;
	bool deathMode;
	bool useRanges;
	bool useScoot;
	bool showAwakeCharacters;
	bool noCheat;
	bool noGamepadCheat;
	int forcedMove;
	bool timerAveraging;
	bool timerUpdateWhileFrozen;
	bool disableSplineCams;
	bool showNoText;
	bool renderSurfaces;

	float preDynamicLight;
	bool testLights;

	float ambientIntensity;
	float defaultfov;
	float fov;
	float tanfov;
	float timeScale;
	float timeScale_slow;
	float timeScale_fast;
	float fogScale;
	float magGravity;
	bool minSoundReport;

	float soundVolume;
	float soundVolumeMusic;
	float soundVolumeFX;
	float soundVolumeVoice;
	bool noMusic;

	float deathTime;
	bool headphones;

	float watchRange;
	bool rumble;
	bool logRumble;

	float rumbleScale;
	bool tips;

	int controllerConfig;
	int video_width;
	int video_height;
	int video_bpp;
	int inputstream;
	int defaultSpawnInputStream;
	int dummy;
	int aiProfileLevel;
	int timerMaxCount;
	int microsecondMin;
	int watchMode;
	float cameraDistance;
	float cameraResetDelay;
	float cameraCombatRange;
	bool cameraInvertFirstVert;
	bool cameraInvertThirdVert;
	bool cameraInvertThirdHoriz;
	bool debugCamera;
	bool drawCameras;
	bool bHighResTextures;
	bool bHighResMesh;

	TString latestSaveGame;
	float gamma;
	float gammaMultiplier;
	bool triggerLogUnnamed;
	bool earAtCam;
	bool everythingEquipable;
	bool logTransInfo;
	bool specialFaces;

	float chunkVelFact;
	float particleTimeLimit;
	bool particleTimeShow;
	bool particleDynLightsEnabled;

	int layerRender;
	bool debugTest;

	float rMouseSpeed;
	bool bTriggerTest;
	bool bCharacterSkinDamageDebug;

	float particleAxisSize;
	bool bDebugCarryRules;
	bool animatedFrameCapture;
	bool dbAnim;
	bool dbCharacter;
	bool dhAimDebug;
	bool dhDisableIK;
	bool dhAIDebug;

	int dbgPrefChar;
	TDynamicParams() { Defaults(); }
	void Defaults();
	void InitConsole();
};


#endif
