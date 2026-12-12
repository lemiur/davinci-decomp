#ifndef SHELLBONUSCONTENTSCREEN_H
#define SHELLBONUSCONTENTSCREEN_H

#include "ShellCommonScreenItems.h"

















// UNWRITTEN: /* static */ TTypeInfoPrim ITriggerSecretUnlock::GetRTTI() { }
















class ISecretRevealer : public IEntity
{
public:
	GUI_SCRIPT_RTTI(ISecretRevealer, IEntity, true)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ISecretRevealer();
	virtual bool Init();
	ISecretRevealer();
	int m_eSecretUnlockType; // SecretUnlockTypes
	IObject* m_pTriggerIfFound;
	bool m_bIgnoreSecretUnlockType;
	int m_missionIndex;
};




// UNWRITTEN: /* static */ TTypeInfoPrim ITriggerEnlightenmentScreen::GetRTTI() { }








// UNWRITTEN: /* static */ TTypeInfoPrim ITriggerArtifactScreen::GetRTTI() { }






class TDaVinciEnlightenmentItem : public TTextureScreenItem
{
public:
	GUI_XML_NAME("EnlightenmentItem")
	PROPERTY_RTTI(TDaVinciEnlightenmentItem, TTextureScreenItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnSetFocus();
	virtual void OnRemoveFocus();
	virtual void OnScreenSetFocus();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TDaVinciEnlightenmentItem(TNewGui* pGui, TNewScreenItem* pParent);
	TDaVinciTitleItem* m_pItemName;
	TNewScreenItem* m_pSelectionBox;
	int m_eSecretUnlockType; // SecretUnlockTypes
	float m_pulseElapsed;
	TIDString m_itemName;
	int m_missionIndex;
};









class TDaVinciMissionEndItem : public TNewScreenItem
{
public:
	GUI_XML_NAME("MissionEndItem")
	PROPERTY_RTTI(TDaVinciMissionEndItem, TNewScreenItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM);
	virtual void OnScreenSetFocus();
	virtual void OnScreenTransitionInCompleted();
	virtual void OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage);
	virtual void OnFinishedLoadingPreviews();
	virtual void OnContinueWithoutSaving();
	TDaVinciMissionEndItem(TNewGui* pGui, TNewScreenItem* pParent);
	static bool DidConceptArtUnlock();
	void SetSecretsText();
	void SetSecretsIcons();
	TTextScreenItem* m_pSecretsText;
	TArray<TTextScreenItem*> m_dUnlockedTextLines;
	TArray<TTextureScreenItem*> m_dSecretIcons;
	unsigned char unk7C[8]; // TTextModified m_modifiedSecretsText
	bool m_bLock;
	static bool m_sbCloseGameHud;
};
#endif // SHELLBONUSCONTENTSCREEN_H
