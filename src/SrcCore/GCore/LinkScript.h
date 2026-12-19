#ifndef LINKSCRIPT_H
#define LINKSCRIPT_H

class TString;
class TEResInterface;
template <class T> class TArray;

// Script methods are not yet reconstructed.
class TScriptFunction_General {};
class TScriptFunction_Sound { public: static int PlayDialogLine(const char* pType, const char* pTag, bool bForce, bool bPlayDuringCine, const char* pConditionOverride); static void DisableDialogue(bool bDisable); static int giCacheSound(const char* pName); static int SoundPlayDB(int handle, float volume, int loopCount, float range, float pitch, float eventSoundRadius, unsigned int slot); static int SoundPlay(int handle, float volume, int loopCount, float range, int rampUpTicks, float eventSoundRadius, unsigned int slot); static void SoundStop(int handle, int rampDownTicks); };
class TScriptFunction_Mesh { public: static void Mesh_HideMaterial(const char* name); static void Mesh_ShowMaterial(const char* name); static int Mesh_Index(); };
class TScriptFunction_Item {};
class TScriptFunction_FX {};
class TScriptFunction_Health { public: static void Health_SetCritical(float critical); static bool Health_Critical(); static float Health_GetCriticalPoints(); static void Health_Setup(float health); static float Health_GetPercentage(); static float Health_Get(); static float Health_GetPoints(); static void Health_RestorePoints(float amount); static float TargetHealth_GetPercentage(); static float TargetHealth_GetPoints(int optionalID); static void Damage(float amount, int optionalType); static void Damage_Target(float amount); };
class TScriptFunction_Nav {};
class TScriptFunction_Physics {};
class TScriptFunction_Animation {};
class TScriptFunction_Input {};

class TScriptFunction : public TScriptFunction_General,
	public TScriptFunction_Sound,
	public TScriptFunction_Mesh,
	public TScriptFunction_Item,
	public TScriptFunction_FX,
	public TScriptFunction_Health,
	public TScriptFunction_Nav,
	public TScriptFunction_Physics,
	public TScriptFunction_Animation,
	public TScriptFunction_Input
{
public:
	int size;
};

class TLinkScript
{
public:
	static TScriptFunction* g_pScriptFunction;
	static void Init(); static void Term();
	static void SetGameName(const TString& name);
	static bool GetCharacterAnimationData(const TString& scriptName, TArray<TString>& dName, TEResInterface* pRes);
};

#endif
