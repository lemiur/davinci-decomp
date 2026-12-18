#ifndef INEWGUIMANAGER_H
#define INEWGUIMANAGER_H
#include "FontInterface_TGOFont.h"
#include "IEntity.h"
#include "CommandManager.h"
#include "StdIDString.h"
#include "StdDynArray.h"
#include "StdString.h"
#include "StdMathVector.h"
#include "StdMathMatrix.h"
#include "StdColor.h"
#include "StdGlobalLineWrappedText.h"
class TXMLPropertyFormatter;
class TNewScreenItem;
class TNewGui;
class INewGuiManager;
class TGuiPopupMessage;
class TRectangle;
class TGMMesh;
class TGMMeshSpec;
class TObjectLightingState;
class TAudioItemManaged;
#include "StdGlobalLocalizedText.hpp"

#define GUI_XML_NAME(name) \
	static const char* XML_GetName() { return name; } \
	virtual const char* XML_GetInstName() const { return XML_GetName(); }

enum TextJustification { Left, Right, Center };
enum ScreenTransitionState { Screen_Transition_None, Screen_Transition_In, Screen_Transition_Out };
enum { GUI_LEFT = 38, GUI_RIGHT, GUI_UP, GUI_DOWN, GUI_ACCEPT, GUI_START = 44, GUI_BACK };
#define GUI_SCRIPT_RTTI(Type, Parent, editor) \
	PROPERTY_RTTI(Type, Parent) \
	virtual bool IsEditorType() const { return editor; }

class TGuiUVParams
{
public:
	float MinU;
	float MaxU;
	float MinV;
	float MaxV;
	TGuiUVParams() : MinU(0.0f), MaxU(1.0f), MinV(0.0f), MaxV(1.0f) {}
};
class TGuiTextureCoordinates
{
public:
	TVector2 UpperLeftCorner;
	TVector2 UpperRightCorner;
	TVector2 LowerLeftCorner;
	TVector2 LowerRightCorner;
	void AddOffset(float x, float y);
};
class TGuiColorCoordinates
{
public:
	TColor UpperLeftCornerColor;
	TColor UpperRightCornerColor;
	TColor LowerLeftCornerColor;
	TColor LowerRightCornerColor;
	TGuiColorCoordinates() {}
	TGuiColorCoordinates(const TRGBA& color);
};




class TScreenItemHelper : public TRTTI
{
public:
	PROPERTY_RTTI(TScreenItemHelper, TRTTI)

	virtual void Tick(float) { }
	virtual void Stop();
	TScreenItemHelper(TNewScreenItem* pScreenItem) : m_pScreenItem(pScreenItem) {}
	TNewScreenItem* m_pScreenItem;
};




class TScreenItemPulser : public TScreenItemHelper
{
public:
	PROPERTY_RTTI(TScreenItemPulser, TScreenItemHelper)
	virtual void Tick(float elapsed);
	TScreenItemPulser(TNewScreenItem* pScreenItem);
	void Start(float pulseSpeed, float minPulseAlpha);
	float m_totalElapsed;
	float m_pulseSpeed;
	float m_minPulseAlpha;
};



class TScreenItemFader : public TScreenItemHelper
{
public:
	PROPERTY_RTTI(TScreenItemFader, TScreenItemHelper)
	virtual void Tick(float elapsed);
	TScreenItemFader(TNewScreenItem* pScreenItem);
	void Start(float fadeTime, float targetAlpha);
	float m_fadeTime;
	float m_totalElapsed;
	float m_startAlpha;
	float m_targetAlpha;
};





















































class TNewScreenItem : public TRTTI
{
public:
	virtual ~TNewScreenItem();
	PROPERTY_RTTI(TNewScreenItem, TRTTI)
	GUI_XML_NAME("NewScreenItem")
	static float m_globalAlphaScale;
	float GetAlpha() const { return m_globalAlphaScale * (m_startAlpha * m_runTimeAlpha); }
	TNewScreenItem(TNewGui* pGui, TNewScreenItem* pParent);
	bool IsFocus() const;
	void GetBaseRenderPosition(TVector2& renderPosition) const;
	void GetParentRenderPosition(TVector2& renderPosition) const;
	void GetRenderPosition(TVector2& renderPosition) const;
	void GetDefaultRenderPosition(TVector2& renderPosition) const;
	INewGuiManager* GetManager() const;
	void GetAllChildren(TArray<TNewScreenItem*>& dChildren, bool includeParent);

	virtual void Init() { }
	virtual void InitInLevel() { }
	virtual void Render() { }
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM);

	virtual void OnSetFocus() { }
	virtual void OnRemoveFocus() { }
	TNewScreenItem* FindChild(const char* childName) const;

	virtual void OnScreenSetFocus() { }
	virtual void OnScreenRemoveFocus() { }
	virtual void OnScreenTransitionInCompleted() { }
	virtual void OnNavigateRight();
	virtual void OnNavigateLeft();
	virtual void OnNavigateUp();
	virtual void OnNavigateDown();
	virtual void OnNavigateNextPage();
	virtual void OnNavigatePreviousPage();
	virtual void OnNavigateNextItem();
	TNewScreenItem* FindChild(TIDString childName) const;
	void AddScreenItemHelper(TScreenItemHelper* pHelper);
	TIDString GetName() const { return m_name; }





	virtual void OnCalledPopup(TGuiPopupMessage*) { }
	virtual void OnReturnedFromPopup(TGuiPopupMessage*) { }

	virtual void OnFinishedSaving() { }
	virtual void OnFinishedLoading() { }
	virtual void OnFinishedDeleting() { }
	virtual void OnFinishedFormatting() { }
	virtual void OnFinishedLoadingPreviews() { }
	virtual void OnContinueWithoutSaving() { }
	virtual void OnNotContinueWithoutSaving() { }
	virtual void OnFailedSaving() { }
	virtual void OnFailedFormatting() { }
	virtual void OnMemoryCardChanged() { }
	virtual void OnMemoryCardRemoved() { }




	virtual void SetRunTimeAlpha(float alpha) { m_runTimeAlpha = MClamp(alpha, 0.0f, 1.0f); }
	virtual void SetRenderPosition(int x, int y);

















	virtual void SetVisible(bool visible) { m_bIsVisible = visible; }
	virtual void SetHierarchyVisible(bool visible);
	virtual TRGBA GetBasicTRGBA() const;
	virtual unsigned int GetRenderFlags() const;
	virtual void SetChildrenAlpha(float alpha);
	virtual void SetChildrenVisible(bool bVisible);






	TNewGui* GetParentGui() const { return m_pParentGui; }


	virtual void OnHelperFinished(TScreenItemHelper*) { }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetItemBounds(TVector2&, TVector2&);
	bool m_excludeFromHierarchyVisibleFalse;
	bool m_excludeFromHierarchyVisibleTrue;
	TVector2 m_renderPosition;
	TArray<TNewScreenItem*> m_dChildList;
	TArray<TScreenItemHelper*> m_dHelperList;
	TNewGui* m_pParentGui;
	TNewScreenItem* m_pParentScreenItem;
	TIDString m_name;
	TIDString m_navigateUpScreenItem;
	TIDString m_navigateDownScreenItem;
	TIDString m_navigateRightScreenItem;
	TIDString m_navigateLeftScreenItem;
	TIDString m_navigateNextPage;
	TIDString m_navigateNextItem;
	float m_startAlpha;
	float m_runTimeAlpha;
	float m_horizontalOffset;
	float m_verticalOffset;
	bool m_bIsVisible;
};















class TPlatformScreenItem : public TNewScreenItem
{
public:
	PROPERTY_RTTI(TPlatformScreenItem, TNewScreenItem)
	GUI_XML_NAME("PlatformScreenItem")
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TString m_platformString;
};


















class TFadingScreenItem : public TNewScreenItem
{
public:
	PROPERTY_RTTI(TFadingScreenItem, TNewScreenItem)
	GUI_XML_NAME("FadingScreenItem")
	virtual void Tick(float elapsed);
	void StartFade(float fadeTime, float fadeStart, float fadeDest, bool sinfade, bool pulse);
	void Reset(float alpha);
	float m_fadeTime;
	float m_fadeDiff;
	float m_fadeElapsed;
	bool m_sinFade;
	bool m_pulse;
	bool m_doneFading;
	float m_currentAlpha;
};








class TTextScreenItem : public TNewScreenItem
{
public:
	GUI_XML_NAME("TextScreenItem")
	PROPERTY_RTTI(TTextScreenItem, TNewScreenItem)
	virtual ~TTextScreenItem();
	virtual void Render();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetItemBounds(TVector2& min, TVector2& max);
	virtual void SetText(TIDString text);
	virtual void SetText(localization::TText text);
	virtual void SetText(const unsigned char* text);
	virtual void SetColorID(short colorID);
	virtual const TRGBA& GetColor() const;
	TTextScreenItem(TNewGui* pGui, TNewScreenItem* pParent);
	void HandleJustification(TVector2& location);

















	virtual float GetHeightScale() const { return 1.0f; }
	virtual float GetWidthScale() const { return 1.0f; }
	virtual void SetScale(float scale) { m_scale = scale; }
	virtual float GetRotation() const { return 0.0174532924f * m_rotation; }
	virtual void SetJustification(TextJustification just) { m_eTextJustification = just; }



	virtual void SetDropShadow(bool renderDropShdow) { m_bRenderDropShadow = renderDropShdow; }
	virtual float GetWidth() const;
	TIDString m_textTag;
	const unsigned char* m_text;
	TextJustification m_eTextJustification;
	float m_scale;
	short m_fontID;
	short m_colorID;
	short m_rotation;
	bool m_bRenderDropShadow;
};



















class TScaledTextScreenItem : public TTextScreenItem
{
public:
	GUI_XML_NAME("ScaledText")
	PROPERTY_RTTI(TScaledTextScreenItem, TTextScreenItem)
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual float GetHeightScale() const { return m_heightScale; }
	virtual float GetWidthScale() const { return m_widthScale; }

	virtual void SetHeightScale(float scale) { m_heightScale = scale; }
	virtual void SetWidthScale(float scale) { m_widthScale = scale; }
	float m_heightScale;
	float m_widthScale;
};





class TLineWrappedTextScreenItem : public TTextScreenItem
{
public:
	GUI_XML_NAME("LineWrappedTextScreenItem")
	PROPERTY_RTTI(TLineWrappedTextScreenItem, TTextScreenItem)
	virtual void Render();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SetText(TIDString text);
	virtual void SetText(localization::TText text);
	virtual float GetWidth() const;
	virtual void SetText(const unsigned char* text, int textLength);
	TLineWrappedTextScreenItem(TNewGui* pGui, TNewScreenItem* pParent);
	TLineWrappedText m_lineWrapper;
	TLineWrappedText::LineBreakCB m_pLineBreakCallback;
	TLineWrappedText::CustomGlyphCB m_pCustomGlyphCallback;
	short m_maxWidth;
	short m_lineHeightOverride;
	static CFontInterface_TGOFont m_fontInterface;
};

























class TAsciiTextScreenItem : public TNewScreenItem
{
public:
	GUI_XML_NAME("AsciiTextScreenItem")
	PROPERTY_RTTI(TAsciiTextScreenItem, TNewScreenItem)
	virtual void Render();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SetText(const TString& text);
	virtual void Backspace();
	virtual void ReplaceLastChar(const TString& text);
	virtual void AppendText(const TString& text);
	void HandleJustification(TVector2& location);
	virtual int GetStringLength() { return m_text.Length(); }
	virtual void ClearText() { m_text.Empty(); }

	virtual void SetJustification(TextJustification just) { m_eTextJustification = just; }
	virtual const TRGBA& GetColor() const;
	TAsciiTextScreenItem(TNewGui* pGui, TNewScreenItem* pParent);
	void SetColorID(short colorID);
	TString m_text;
	TextJustification m_eTextJustification;
	short m_fontID;
	short m_colorID;
	bool m_bRenderDropShadow;
};



















class TNewTexture
{
public:
	virtual ~TNewTexture();
	GUI_XML_NAME("NewTexture")
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TNewTexture(void* texture);
	TNewTexture(void* texture, unsigned short width, unsigned short height);
	static void Callback_Loaded(void* handle, int width, int height, void* pData);
	TVector2 m_renderOffset;
	void* m_textureHandle;
	TString m_textureFileName;
	unsigned short m_width;
	unsigned short m_height;
	bool m_bXBoxOnly;
	bool m_bPS2Only;
	bool m_bPCOnly;
	bool m_bDelayedInit;
	void DelayedInit();
	void UnInit();
	void* GetTextureHandle() const { return m_textureHandle; }
	void Init();
};
inline TGuiColorCoordinates::TGuiColorCoordinates(const TRGBA& color)
{
	UpperLeftCornerColor = color;
	UpperRightCornerColor = color;
	LowerLeftCornerColor = color;
	LowerRightCornerColor = color;
}

inline void TGuiTextureCoordinates::AddOffset(float x, float y)
{
	UpperLeftCorner.x += x;
	UpperLeftCorner.y += y;
	UpperRightCorner.x += x;
	UpperRightCorner.y += y;
	LowerLeftCorner.x += x;
	LowerLeftCorner.y += y;
	LowerRightCorner.x += x;
	LowerRightCorner.y += y;
}


































class TGuiTextureRenderer
{
public:
	static void Render(void* texture, unsigned int renderFlags, const TVector2& upperLeftLocation, const TVector2& lowerRightLocation, const TRGBA& color, bool bFlipHorizontally);
	static void Render(void* texture, unsigned int renderFlags, const TGuiTextureCoordinates& textureCoordinates, const TGuiUVParams& uvParams, const TGuiColorCoordinates& colorCoordinates);
	static bool GroupRenderBegin(void* texture, unsigned int renderFlags, int totalVerticies);
	static void GroupRender(TVector2& upperLeftLocation, TVector2& lowerRightLocation, TRGBA& color);
	static void GroupRender(TGuiTextureCoordinates& textureCoordinates, TGuiUVParams& uvParams, TGuiColorCoordinates& colorCoordinates);
	static void GroupRenderEnd();
	static bool m_bInGroupRender;
};




















































class TTextureScreenItem : public TNewScreenItem
{
public:
	static int m_screenResolutionHeight;
	static int m_screenResolutionWidth;
	GUI_XML_NAME("TextureScreenItem")
	PROPERTY_RTTI(TTextureScreenItem, TNewScreenItem)
	virtual ~TTextureScreenItem();
	virtual void Init();
	virtual void Render();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetItemBounds(TVector2& min, TVector2& max);
	virtual void DelayedInitTextures();
	virtual void UnInitTextures();
	virtual float GetWidth() const;
	virtual float GetHeight() const;
	virtual void GetUVParams(TGuiUVParams& uvParams) const;
	virtual void GetColorCoordinates(TGuiColorCoordinates& colorCoordinates) const;
	virtual void GetTextureCoordinates(TGuiTextureCoordinates& textureCoordinates) const;
	virtual void SetCurrentTextureRenderOffset(float x, float y);
	virtual void HandleTextureFlipping(TGuiUVParams& uvParams);
	virtual void HandleTextureRotation(TGuiTextureCoordinates& textureCoordinates);
	TTextureScreenItem(TNewGui* pGui, TNewScreenItem* pParent);
	void ClearTextureList();
	void SetTextureIndex(unsigned short index);
	TNewTexture* GetCurrentTexture() const;
	void SetWidth(unsigned short width);
	void SetHeight(unsigned short height);
	void RemoveTexture(TNewTexture* pTexture);
	void SetRotation(float rotation) { m_rotation = rotation; if (m_rotation > 360.0f) m_rotation -= 360.0f; if (m_rotation < 0.0f) m_rotation += 360.0f; } // name not recorded
	bool m_renderChangeParameters;
	TArray<TNewTexture*> m_dTextureList;
	float m_heightScale;
	float m_widthScale;
	float m_rotation;
	unsigned short m_textureIndex;
	bool m_bFlippedHorizontally;
	bool m_bFlippedVertically;
};
class TNewGuiColor
{
public:
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TColor m_color;
	TRGBA m_trgba;
};










































class TColoredTexture : public TTextureScreenItem
{
public:
	GUI_XML_NAME("ColoredTexture")
	PROPERTY_RTTI(TColoredTexture, TTextureScreenItem)
	virtual void Init();
	virtual TRGBA GetBasicTRGBA() const;
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TNewGuiColor m_color;
};










class TTiledTexture : public TTextureScreenItem
{
public:
	GUI_XML_NAME("TiledTexture")
	PROPERTY_RTTI(TTiledTexture, TTextureScreenItem)
	virtual void Render();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);

	virtual void OnRenderIndex(int, int, TGuiTextureCoordinates&, TGuiUVParams&, TGuiColorCoordinates&) { }
	TTiledTexture(TNewGui* pGui, TNewScreenItem* pParent);
	unsigned short m_numberToTileHorizontally;
	unsigned short m_numberToTileVertically;
	short m_verticalTileOffset;
	short m_horizontalTileOffset;
};

















class TMeshScreenItem : public TNewScreenItem
{
public:
	GUI_XML_NAME("MeshScreenItem")
	PROPERTY_RTTI(TMeshScreenItem, TNewScreenItem)
	virtual ~TMeshScreenItem();
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	void SetMesh(const TGMMeshSpec& spec, TObjectLightingState* lightState);
	TGMMesh* m_pMesh;
	TString m_meshFileName;
	float m_elapsedSinceLastRender;
	float m_depth;
	float m_scale;
	float m_radius;
	TVector m_rotation;
	TVector m_center;
	TMatrix4 m_matrix;
	TObjectLightingState* m_lightState;
};


































class TGuiScreen : public TNewScreenItem
{
public:
	void SetFirstFocus(TIDString name) { m_firstFocus = name; }
	GUI_XML_NAME("Screen")
	PROPERTY_RTTI(TGuiScreen, TNewScreenItem)
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND, INPUT_STREAM);
	virtual void OnSetFocus();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void TransitionTick(float elapsed);
	virtual void StartTransitionIn();
	virtual void StartTransitionOut(TIDString nextScreen);
	virtual void OnTransitionInCompleted();
	virtual void OnTransitionOutCompleted();
	virtual void SetFirstFocus();
	TGuiScreen(TNewGui* pGui, TNewScreenItem* pParent);
	bool m_transitionOnFocus;
	bool m_processInput;
	TIDString m_nextScreen;
	TIDString m_firstFocus;
	float m_totalElapsed;
	float m_transitionTime;
	ScreenTransitionState m_transitionState;
};

#define GUI_DECLARE_SCRIPT(Type, Parent) \
	GUI_SCRIPT_RTTI(Type, Parent, true) \
	virtual TScriptDef* GetScriptDef(); \
	virtual unsigned int GetScriptSize(); \
	virtual const char* GetScriptName() const;
#define GUI_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }
enum { GUI_BLEND_ADDITIVE = 0x400 };










class TGuiDynamicLoadingScreen : public TGuiScreen
{
public:
	GUI_XML_NAME("DynamicLoadingScreen")
	PROPERTY_RTTI(TGuiDynamicLoadingScreen, TGuiScreen)
	virtual void OnScreenSetFocus();
	virtual void OnScreenRemoveFocus();
};




class TGuiPopupMessage : public TLineWrappedTextScreenItem
{
public:
	GUI_XML_NAME("PopupMessage")
	PROPERTY_RTTI(TGuiPopupMessage, TLineWrappedTextScreenItem)
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Activate(TNewScreenItem* pCaller);
	virtual void Activate(TNewScreenItem* pCaller, localization::TText text);
	virtual void Activate(TNewScreenItem* pCaller, const unsigned char* text, int textLength);
	TGuiPopupMessage(TNewGui* pGui, TNewScreenItem* pParent);






	virtual void OnActivated() { }
	virtual void Deactivate() { }
	virtual void Terminate();
	int m_popupReturnCode;
	TNewScreenItem* m_pCaller;
};






class TNewGui
{
public:
	void InitInLevel();
	void OnScreenSetFocus();
	void OnScreenRemoveFocus();
	GUI_XML_NAME("Gui")
	~TNewGui();
	void XML_Serialize(TXMLPropertyFormatter& f);
	bool SetFocus(const TIDString& screenItem);
	bool SetFocus(TNewScreenItem* pFocus);
	void ClearFocus();
	TNewScreenItem* FindItem(const char* name);
	TNewScreenItem* FindItem(const TIDString& name);
	TIDString GetName() const { return m_name; }
	INewGuiManager* m_pGuiMan;
	TGuiScreen* m_pScreen;
	TArray<TNewScreenItem*> m_dScreenItemList;
	TArray<TNewScreenItem*> m_dScreenItemGlobalList;
	TNewScreenItem* m_pFocusScreenItem;
	TNewScreenItem* m_pLastFocus;
	TIDString m_name;
	TGuiScreen* GetScreen() const { return m_pScreen; }
};

inline void TNewGui::InitInLevel()
{
	for (int i = 0; i < m_dScreenItemGlobalList.Length(); ++i)
		m_dScreenItemGlobalList[i]->InitInLevel();
}



inline void TNewGui::OnScreenSetFocus()
{
	int count = m_dScreenItemGlobalList.Length();
	for (int i = 0; i < count; ++i)
		m_dScreenItemGlobalList[i]->OnScreenSetFocus();
}


inline void TNewGui::OnScreenRemoveFocus()
{
	int count = m_dScreenItemGlobalList.Length();
	for (int i = 0; i < count; ++i)
		m_dScreenItemGlobalList[i]->OnScreenRemoveFocus();
}







class INewGuiManager : public IEntity
{
public:
	GUI_SCRIPT_RTTI(INewGuiManager, IEntity, false)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~INewGuiManager();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void PostRender(const TGRenderParams&);
	virtual void InitInLevel();
	virtual bool Render_Init(TRenderGameData* pData);
	virtual void PlaySound(int index, bool bIgnoreIfAlreadyPlaying);
	virtual void PlayMusic(int index);
	virtual void PlayAmbient(int index);
	virtual void StopSound(int index);
	virtual void StopMusic(int index);
	virtual void StopAmbient(int index);
	virtual void StopAllSound();
	virtual void StopAllMusic();
	virtual void StopAllAmbient();
	virtual bool SwitchToGui(const char* guiName);
	virtual bool SwitchToGui(const TIDString& guiName);
	virtual bool SwitchToGui(TNewGui* pGui);
	INewGuiManager();
	bool ShowForegroundGui(const TIDString& guiName);
	bool HideForegroundGui(const TIDString& guiName);

	virtual void OnSwitchedGui(TNewGui*, TNewGui*) { }
	void InitFonts();
	bool LoadXMLFile(const char* fileName, bool bInitAfterLoad);
	bool ParseXMLFileList(const char* pFileName, bool bInGameReload);

	virtual TNewGui* GetCurrentGui() const { return m_pCurrentGui; }
	virtual TNewGui* GetLastGui();
	virtual TNewGui* GetGui(const char* guiName);
	virtual TNewGui* GetGui(const TIDString& guiName);
	virtual void PushScreen(TNewGui* screen);
	virtual void PopScreen();
	virtual void ResetGuiStack();
	virtual TGuiPopupMessage* GetPopupMessage(TIDString popupName);
	virtual void OnPopupMessageActivated(TGuiPopupMessage* pPopupMessage);
	virtual void OnPopupMessageTerminated(TGuiPopupMessage* pPopupMessage);








	virtual bool IsPopupMessageActive() const { return m_dPopupMessageStack.Length() > 0; }
	virtual void LaunchMap(const char* mapName);
	template <class T> bool IsPopupMessageActive() const
	{
		if (m_dPopupMessageStack.Length() <= 0) return false;
		if (rtti_cast<T>(m_dPopupMessageStack[m_dPopupMessageStack.Length() - 1])) return true;
		return false;
	}
	virtual void BeginShellSession() { }
	virtual void EndShellSession() { }

	virtual bool IsRenderDisabledDuringCinematics() const { return m_bDisableRenderDuringCinematics; }
	virtual void DisableRenderDuringCinematics(bool value) { m_bDisableRenderDuringCinematics = value; }

	virtual bool IsForegroundRenderingDisabled() const { return m_bDisableForegroundRendering; }
	virtual void DisableForegroundRendering(bool value) { m_bDisableForegroundRendering = value; }
	virtual const TRGBA& GetColor(int) const;




	virtual TNewScreenItem* ConstructCustomScreenItems(TXMLPropertyFormatter&, const char*, TNewGui*, TNewScreenItem*) { return 0; }

	virtual void InitSounds() { }
	virtual void InitMusic() { }
	virtual void InitAmbient() { }

	virtual void OnInGameReload() { }
	virtual void ScanInput();



	virtual bool InputAllowed(COMMAND, INPUT_STREAM) { return true; }
	virtual bool ProcessPopupInput(COMMAND command, INPUT_STREAM inputStream);
	TString m_xmlListFile;
	TString m_popupMessageFile;
	TString m_fontFile;
	TArray<TGuiPopupMessage*> m_dPopupMessageStack;
	TArray<TAudioItemManaged*> m_dGuiMusic;
	TArray<TAudioItemManaged*> m_dGuiAmbient;
	TArray<TAudioItemManaged*> m_dGuiSounds;
	float m_timeBetweenInputScans;
	float m_timeSinceLastInput;
	bool m_bDisableRenderDuringCinematics;
	bool m_bDisableForegroundRendering;
	TArray<TNewGui*> m_dGuiList;
	TNewGui* m_pCurrentGui;
	TArray<TNewGui*> m_dForegroundGUIs;
	TArray<TNewGui*> m_dGuiStack;
	COMMAND m_lastCommand;
};

#endif // INEWGUIMANAGER_H
