#ifndef ITYPE_H
#define ITYPE_H
#include "ICharacterDaVinci.h"

// The Da Vinci Code's character types. Each one picks its ID, its information table and, for the
// types that share Info_BasicCharacter, the mesh it uses from that table's list.

class TEventParams_Bump; class TEventOutput_Bump;

extern TCharacterInformation Info_Robert;
extern TCharacterInformation Info_Sophie;
extern TCharacterInformation Info_Louvre_Patrol;
extern TCharacterInformation Info_Cop_Patrol;
extern TCharacterInformation Info_Monk;
extern TCharacterInformation Info_Teabing;
extern TCharacterInformation Info_Silas;
extern TCharacterInformation Info_Dog;
extern TCharacterInformation Info_British_Police_SWAT;
extern TCharacterInformation Info_Heavy_Merc;
extern TCharacterInformation Info_Light_Merc;
extern TCharacterInformation Info_BasicCharacter;
















class IRobert : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(IRobert, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	static TScriptDef* GetClassScriptDef();
	virtual void DefineControllers();
	IRobert()
	{
		m_CharacterID = 11;
		pBaseInformation = &Info_Robert;
		m_EnableBumpBounds = true;
	}
};
class ISophie : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(ISophie, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	static TScriptDef* GetClassScriptDef();
	virtual bool Init();
	virtual void HandleBumpWorld(const TEventParams_Bump& params, TEventOutput_Bump& output, bool bHitWall);
	virtual void DefineControllers();
	ISophie()
	{
		m_CharacterID = 12;
		pBaseInformation = &Info_Sophie;
		m_EnableBumpBounds = true;
	}
};
class ILouvre_Patrol : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(ILouvre_Patrol, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	ILouvre_Patrol()
	{
		m_CharacterID = 13;
		pBaseInformation = &Info_Louvre_Patrol;
	}
};
class ICop_Patrol : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(ICop_Patrol, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	ICop_Patrol()
	{
		m_CharacterID = 14;
		pBaseInformation = &Info_Cop_Patrol;
	}
};
class IMonk : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(IMonk, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void DefineControllers();
	IMonk()
	{
		m_CharacterID = 15;
		pBaseInformation = &Info_Monk;
		m_meshParts.Add(TMeshPart("monkasn_mask01", false));
		m_meshParts.Add(TMeshPart("monkasn_mask02", false));
		m_meshParts.Add(TMeshPart("monkasn_mask03", false));
		m_meshParts.Add(TMeshPart("monkasn_hood", false));
	}
};
class IRemy : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(IRemy, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	IRemy()
	{
		m_CharacterID = 16;
		pBaseInformation = &Info_BasicCharacter;
		m_MeshIdentifier = 3;
	}
};
class IDocent : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(IDocent, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	IDocent()
	{
		m_CharacterID = 17;
		pBaseInformation = &Info_BasicCharacter;
		m_MeshIdentifier = 7;
	}
};

class IFache : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(IFache, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	IFache()
	{
		m_CharacterID = 18;
		pBaseInformation = &Info_BasicCharacter;
		m_MeshIdentifier = 0;
	}
};
class ICinematic_Male : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(ICinematic_Male, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	ICinematic_Male()
	{
		m_CharacterID = 19;
		pBaseInformation = &Info_BasicCharacter;
		m_MeshIdentifier = 8;
	}
};
class ICinematic_Female : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(ICinematic_Female, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	ICinematic_Female()
	{
		m_CharacterID = 20;
		pBaseInformation = &Info_BasicCharacter;
		m_MeshIdentifier = 9;
	}
};
class ISister_Sandrine : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(ISister_Sandrine, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	ISister_Sandrine()
	{
		m_CharacterID = 21;
		pBaseInformation = &Info_BasicCharacter;
		m_MeshIdentifier = 1;
	}
};
class ISister_Margarite : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(ISister_Margarite, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	ISister_Margarite()
	{
		m_CharacterID = 22;
		pBaseInformation = &Info_BasicCharacter;
		m_MeshIdentifier = 2;
	}
};
class IVernet : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(IVernet, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	IVernet()
	{
		m_CharacterID = 23;
		pBaseInformation = &Info_BasicCharacter;
		m_MeshIdentifier = 5;
	}
};
class ICollete : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(ICollete, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	ICollete()
	{
		m_CharacterID = 24;
		pBaseInformation = &Info_BasicCharacter;
		m_MeshIdentifier = 6;
	}
};
class ITeabing : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(ITeabing, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	ITeabing()
	{
		m_CharacterID = 25;
		pBaseInformation = &Info_Teabing;
	}
};
class ISilas : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(ISilas, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	ISilas()
	{
		m_CharacterID = 26;
		pBaseInformation = &Info_Silas;
	}
};
class IDog : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(IDog, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	IDog()
	{
		m_CharacterID = 27;
		pBaseInformation = &Info_Dog;
		m_headTrack = false;
	}
};
class IBritish_Police_SWAT : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(IBritish_Police_SWAT, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	IBritish_Police_SWAT()
	{
		m_CharacterID = 28;
		pBaseInformation = &Info_British_Police_SWAT;
	}
};
class IHeavy_Merc : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(IHeavy_Merc, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	IHeavy_Merc()
	{
		m_CharacterID = 29;
		pBaseInformation = &Info_Heavy_Merc;
	}
};
class ILight_Merc : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(ILight_Merc, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	ILight_Merc()
	{
		m_CharacterID = 30;
		pBaseInformation = &Info_Light_Merc;
	}
};
class IBasicCharacter : public ICharacterDaVinci
{
public:
	ENTITY_RTTI(IBasicCharacter, ICharacterDaVinci)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void DefineControllers();
	IBasicCharacter()
	{
		m_CharacterID = 31;
		pBaseInformation = &Info_BasicCharacter;
	}
};

#endif
