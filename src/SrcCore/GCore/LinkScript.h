#ifndef LINKSCRIPT_H
#define LINKSCRIPT_H

class TString;
class TEResInterface;
template <class T> class TArray;

// Script methods are not yet reconstructed.
class TScriptFunction_General {};
class TScriptFunction_Sound {};
class TScriptFunction_Mesh {};
class TScriptFunction_Item {};
class TScriptFunction_FX {};
class TScriptFunction_Health {};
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
