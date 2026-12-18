#ifndef SHELLOPTIONSMENUSCREEN_H
#define SHELLOPTIONSMENUSCREEN_H

#include "ShellCommonScreenItems.h"
enum ToggleTypes { ToggleType_Vibration, ToggleType_Subtitles };
enum AudioType { AudioType_Dialogue, AudioType_Effects, AudioType_Music };
enum Resolutions { Resolution_640, Resolution_800, Resolution_1024, Resolution_1280, Resolution_1600, Resolution_Count };
class TDaVinciOptionsMenuItem : public TDaVinciMenuItem
{
public:
	GUI_XML_NAME("OptionsMenuItem")
	PROPERTY_RTTI(TDaVinciOptionsMenuItem, TDaVinciMenuItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage);
	virtual void OnFinishedSaving();
	virtual void OnFinishedFormatting();
	virtual void OnFinishedLoadingPreviews();
	virtual void OnContinueWithoutSaving();
	virtual void OnNotContinueWithoutSaving();
	virtual void OnMemoryCardChanged();
	virtual void OnMemoryCardRemoved();
	static bool m_sbSettingsHaveChanged;
	TDaVinciOptionsMenuItem(TNewGui* pGui, TNewScreenItem* pParent);
	bool m_bRestoreDefaultsVersion;
	bool m_bConfirmSave;
	bool m_bConfirmRestore;
};



class TDaVinciDifficultyMenuItem : public TDaVinciMenuItem
{
public:
	GUI_XML_NAME("DifficultyMenuItem")
	PROPERTY_RTTI(TDaVinciDifficultyMenuItem, TDaVinciMenuItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnScreenSetFocus();
	virtual void SetRunTimeAlpha(float alpha);
	virtual void SetColorID(short colorID);
	TDaVinciDifficultyMenuItem(TNewGui* pGui, TNewScreenItem* pParent);
	void UpdateDifficulty();
	TTextScreenItem* m_pDifficultyText;
	TNewScreenItem* m_pLeftArrow;
	TNewScreenItem* m_pRightArrow;
	TNewScreenItem* m_pLeftArrowDrop;
	TNewScreenItem* m_pRightArrowDrop;
	bool m_bPuzzleDifficultyVersion;
	int m_eDifficultyLevel; // GameDifficulty
};








class TDaVinciResolutionMenuItem : public TDaVinciMenuItem
{
public:
	GUI_XML_NAME("ResolutionMenuItem")
	PROPERTY_RTTI(TDaVinciResolutionMenuItem, TDaVinciMenuItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnScreenSetFocus();
	virtual void OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage);
	virtual void SetRunTimeAlpha(float alpha);
	virtual void SetColorID(short colorID);
	TDaVinciResolutionMenuItem(TNewGui* pGui, TNewScreenItem* pParent);
	TArray<Resolutions> m_dSupportedResolutions;
	TTextScreenItem* m_pResolutionText;
	Resolutions m_eResolutionLevel;
	Resolutions m_eLastResolution;
};

// MD5 message digest of a cheat code (TDaVinciCodesItem::ProcessInput hashes what the player types).
class TCheatProtector
{
public:
	TCheatProtector(unsigned char* input, unsigned int len);
	void Update(unsigned char* input, unsigned int len);
	void Finalize();
	TString ToString() const;
private:
	void Transform(unsigned char* block);
	static void Encode(unsigned char* output, const unsigned int* input, unsigned int len);
	unsigned int m_state[4];
	unsigned int m_count[2];
	unsigned char m_buffer[64];
	unsigned char m_digest[16];
	bool m_finalized;
};


class TDaVinciOptionToggleMenuItem : public TDaVinciMenuItem
{
public:
	GUI_XML_NAME("ToggleMenuItem")
	PROPERTY_RTTI(TDaVinciOptionToggleMenuItem, TDaVinciMenuItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnScreenSetFocus();
	virtual void SetRunTimeAlpha(float alpha);
	virtual void SetColorID(short colorID);
	TDaVinciOptionToggleMenuItem(TNewGui* pGui, TNewScreenItem* pParent);
	TTextScreenItem* m_pToggleText;
	ToggleTypes m_eToggleType;
	bool m_bToggleOn;
};








class TDaVinciVolumeBar : public TNewScreenItem
{
public:
	GUI_XML_NAME("VolumeBar")
	PROPERTY_RTTI(TDaVinciVolumeBar, TNewScreenItem)
	virtual void Init();
	virtual void Render();
	TDaVinciVolumeBar(TNewGui* pGui, TNewScreenItem* pParent);
	int m_barLevel;
	bool m_bActive;
	void* m_pOffBarTexture;
	void* m_pOnBarTexture;
	void* m_pActiveBarTexture;
};

// Splits words into little-endian bytes (the MD5 Encode step).
inline void TCheatProtector::Encode(unsigned char* output, const unsigned int* input, unsigned int len)
{
	int i, j;
	for (i = 0, j = 0; j < len; i++, j += 4)
	{
		output[j] = input[i] & 0xff;
		output[j + 1] = (input[i] >> 8) & 0xff;
		output[j + 2] = (input[i] >> 16) & 0xff;
		output[j + 3] = (input[i] >> 24) & 0xff;
	}
}






class TDaVinciAudioMenuItem : public TDaVinciMenuItem
{
public:
	GUI_XML_NAME("AudioMenuItem")
	PROPERTY_RTTI(TDaVinciAudioMenuItem, TDaVinciMenuItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnSetFocus();
	virtual void OnRemoveFocus();
	virtual void OnScreenSetFocus();
	virtual void SetRunTimeAlpha(float alpha);
	TDaVinciAudioMenuItem(TNewGui* pGui, TNewScreenItem* pParent);
	TDaVinciVolumeBar* m_pVolumeBar;
	AudioType m_eAudioType;
	int m_volumeLevel;
};









class TDaVinciPlatformSpecificText : public TLineWrappedTextScreenItem
{
public:
	GUI_XML_NAME("PlatformSpecificText")
	PROPERTY_RTTI(TDaVinciPlatformSpecificText, TLineWrappedTextScreenItem)
	virtual void Init();
	virtual void SetVisible(bool visible);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TDaVinciPlatformSpecificText(TNewGui* pGui, TNewScreenItem* pParent);
	bool m_bXBoxOnly;
	bool m_bPS2Only;
	bool m_bPCOnly;
};


class TDaVinciKeyboardConfigList : public TNewScreenItem
{
public:
	GUI_XML_NAME("KeyboardConfigList")
	PROPERTY_RTTI(TDaVinciKeyboardConfigList, TNewScreenItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnScreenSetFocus();
	TDaVinciKeyboardConfigList(TNewGui* pGui, TNewScreenItem* pParent);
	void UpdateLists();
	TArray<TNewScreenItem*> m_dCommandsList;
	int m_currentIndex;
};




class TDaVinciCodesItem : public TNewScreenItem
{
public:
	GUI_XML_NAME("CodesItem")
	PROPERTY_RTTI(TDaVinciCodesItem, TNewScreenItem)
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnScreenSetFocus();
	virtual void OnScreenRemoveFocus();
	TDaVinciCodesItem(TNewGui* pGui, TNewScreenItem* pParent);
};

#endif // SHELLOPTIONSMENUSCREEN_H
