#ifndef EGINTERFACE_H
#define EGINTERFACE_H

namespace localization { class TText; }
class TRGBA;
enum TCrashArea {};

class TStaticParams;
class TDynamicParams;
class TIF_Math;
class TEResInterface;
class TIF_Render;
class TIF_Render_Ext;
class TIF_SubtitleRenderer;
class TIF_Input;
class TSoundInterface;
class TTimerManager;
class TBoneAnimInterface;
class TCollisionInterface;
class TIF_EngineAPI;
class TGameManager;
class TSceneManager;
class TIF_ScriptAPI;
class TParticleSynthInterface;
class TConsoleInterface;
class TTextureInterface;
class TMapSequencer;
class TSessionStorageManager;
namespace Sessions { class TSessionStorageInterface; }
class TLoadLogInterface;
class TDebugProfile;
class TShellInterface;
class TCollisionStats;
class TInstantProfiler;
class TFunctionProfilers;
class TNetworkInterface;
class TSaxParserInterface;
class TXMLPropertyArchiveHandler;
class TImmediate2DRenderer_Base;
class TImmediate3DRenderer_Base;
class TMCINStreamer;
class TMovieSubtitleManager;
class TStringTable;
class TLoadingTimeProfiler;































class TCrashDataContext
{
public:
	TCrashArea m_crashArea;
	int m_crashId;
	const char* m_pCrashData;

	TCrashDataContext() {}
	TCrashDataContext(TCrashArea area, int id, const char* data) : m_crashArea(area), m_crashId(id), m_pCrashData(data) {}
};











































class TEInterface
{
public:
	TStaticParams* pStaticParams;
	TDynamicParams* pDynamicParams;
	TIF_Math* pMath;
	TEResInterface* pRes;
	TIF_Render* pRender;
	TIF_Render* GetRender() const { return pRender; }
	TIF_Render_Ext* pRenderExt;
	TIF_SubtitleRenderer* pSubtitleRenderer;
	TIF_Input* pInput;
	TSoundInterface* pSound;
	TTimerManager* pTimer;
	TBoneAnimInterface* pBoneAnim;
	TCollisionInterface* pCollision;
	TIF_EngineAPI* pEngine;
	TGameManager* pGame;
	TSceneManager* pScene;
	TIF_ScriptAPI* pScript;
	TParticleSynthInterface* pParticleSynth;
	TConsoleInterface* lpConsole;
	TTextureInterface* pTexture;
	TMapSequencer* pMapSequencer;
	TSessionStorageManager* pSessionStorageManager;
	Sessions::TSessionStorageInterface* pSessionInterface;
	TLoadLogInterface* pLoadLog;
	TDebugProfile* pProfile;
	TShellInterface* pShellInterface;
	TCollisionStats* pCollisionStats;
	TInstantProfiler* pInstantProfiler;
	TFunctionProfilers* pFunctionProfilers;
	TNetworkInterface* pNetwork;
	TSaxParserInterface* pSaxParser;
	TXMLPropertyArchiveHandler* pXMLPropertySystem;
	TImmediate2DRenderer_Base* pImm2DRenderer;
	TImmediate3DRenderer_Base* pImm3DRenderer;
	TMCINStreamer* pCinematicStreamer;
	TMovieSubtitleManager* pMovieSubtitleManager;
	TStringTable* pStringTable;
	TLoadingTimeProfiler* pLoadingProfiler;
	bool bSlayEd;
	bool bIgnoreExceptionMsg;
	const char* pLanguageString_text;
	const char* pLanguageString_audio;
	TCrashDataContext context;
	TCrashDataContext saveContext;
	int tickCrashId;
	TCrashArea tickCrashArea;
	void (*DisplayOnscreenText)(localization::TText, const TRGBA&, int, int, float);







	TIF_Render_Ext* GetRenderExt() const { return pRenderExt; }




















	TCrashDataContext PushCrashDataContext(const TCrashDataContext& _context)
	{
		TCrashDataContext ret = context;
		context = _context;
		return ret;
	}
	void PopCrashDataContext(const TCrashDataContext& _context)
	{
		context = _context;
	}


	TEInterface()
	{
		pStaticParams = 0;
		pDynamicParams = 0;
		pLanguageString_audio = "";
		pLanguageString_text = "";
		pMath = 0;
		pRes = 0;
		pRender = 0;
		pRenderExt = 0;
		pSubtitleRenderer = 0;
		pInput = 0;
		pSound = 0;
		pTimer = 0;
		pBoneAnim = 0;
		pCollision = 0;
		pMovieSubtitleManager = 0;
		pEngine = 0;
		pGame = 0;
		pScene = 0;
		pScript = 0;
		pParticleSynth = 0;
		pLoadLog = 0;
		DisplayOnscreenText = 0;
		bSlayEd = false;
		pStringTable = 0;
		pCinematicStreamer = 0;
		bIgnoreExceptionMsg = false;
		lpConsole = 0;
		pTexture = 0;
		pMapSequencer = 0;
		pSessionStorageManager = 0;
		pProfile = 0;
		pShellInterface = 0;
		pInstantProfiler = 0;
		pFunctionProfilers = 0;
		pNetwork = 0;
		pSaxParser = 0;
		pXMLPropertySystem = 0;
		pImm2DRenderer = 0;
		pImm3DRenderer = 0;
		context.m_crashArea = TCrashArea(0);
		context.m_pCrashData = 0;
	}

	TEResInterface* Res();
	TIF_Render* Render();
	TIF_Render_Ext* RenderExt();
	TIF_SubtitleRenderer* SubtitleRenderer();
	TIF_Input* Input();
	TSoundInterface* Sound();
	TTimerManager* Timer();
	TBoneAnimInterface* BoneAnim();
	TCollisionInterface* Collision();


















	virtual ~TEInterface()
	{
	}
};

extern TEInterface* gI;

// The interface accessors, one per subsystem; Res() and BoneAnim() are recorded on lines 303 and 338.


inline TEResInterface* TEInterface::Res()
{
	return pRes;
}

inline TIF_Render* TEInterface::Render()
{
	return pRender;
}

inline TIF_Render_Ext* TEInterface::RenderExt()
{
	return pRenderExt;
}

inline TIF_SubtitleRenderer* TEInterface::SubtitleRenderer()
{
	return pSubtitleRenderer;
}

inline TIF_Input* TEInterface::Input()
{
	return pInput;
}

inline TSoundInterface* TEInterface::Sound()
{
	return pSound;
}

inline TTimerManager* TEInterface::Timer()
{
	return pTimer;
}

inline TBoneAnimInterface* TEInterface::BoneAnim()
{
	return pBoneAnim;
}

inline TCollisionInterface* TEInterface::Collision()
{
	return pCollision;
}

#endif
