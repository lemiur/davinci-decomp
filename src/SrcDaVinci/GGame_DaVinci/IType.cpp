#include "IType.h"
#include "GameExec.h"
#include "EGInterface.h"
#include "EngineMain.h"
#include "GO.h"
#include "EGlobalTextureProperties.h"
#include "IFXHandleManager.h"
#include "IFXGroup.h"
#include "StdIDString.h"


// Set by ISophie::Init on the mansion map, where Sophie brushing a hedge plays an effect.
static bool IsMapM03;


IMPLEMENT_OBJECT(IRobert, ICharacterDaVinci)
IMPLEMENT_OBJECT(ISophie, ICharacterDaVinci)
IMPLEMENT_INSTANCE(ILouvre_Patrol, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(ICop_Patrol, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(IMonk, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(ITeabing, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(IRemy, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(IDocent, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(IFache, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(ICinematic_Male, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(ICinematic_Female, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(ISister_Sandrine, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(ISister_Margarite, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(IVernet, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(ICollete, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(ISilas, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(IDog, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(IBritish_Police_SWAT, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(IHeavy_Merc, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(ILight_Merc, "ICharacterDaVinci")
IMPLEMENT_INSTANCE(IBasicCharacter, "ICharacterDaVinci")


































































bool ISophie::Init()
{
	// The hedge maze is on the mansion map; nowhere else needs the hedge effect.
	if (StrICmp("m03_mansion", *g_pGInterface->pStaticParams->strLevelName) == 0)
	{




		IsMapM03 = true;
	}

	if (IsMapM03)
		IFXHandleManager::PreCacheEffect(TIDStringLiteral("IDS_FX_HEDGECOLLISION"));

	return ICharacterDaVinci::Init();
}

void ISophie::HandleBumpWorld(const TEventParams_Bump& params, TEventOutput_Bump& output, bool bHitWall)
{
	if (IsMapM03 && bHitWall)
	{
		TTextureMaterialType material = params.m_world.m_pTextureProperties ? params.m_world.m_pTextureProperties->nMaterial : MATERIAL_DEFAULT;
		if (material == MATERIAL_SHRUBBERY)
		{
			TFXHandle* pFX = IFXHandleManager::SpawnTransientEffect(TIDStringLiteral("IDS_FX_HEDGECOLLISION"));
			static int timer;
			timer--;
			if (pFX && timer < 0)
			{
				timer = 5;
				TMatrix4 mat;
				mat.rz = params.m_normal;
				mat.ry = g_vY;
				mat.rx = Cross(mat.ry, mat.rz);
				mat.rl = params.m_world.m_contactPoint;
				mat.rl.y = GetChestPosition().y;
				pFX->UpdatePosition(mat);
				pFX->ProcEvent(TFXEvent(PEM_TRIGGER));
			}
		}
	}

	ICharacter::HandleBumpWorld(params, output, bHitWall);
}




























































































bool IMonk::Init() { return ICharacterDaVinci::Init(); }

// Character information tables. The types that share Info_BasicCharacter choose their mesh by index.

TCharacterInformation Info_Robert =
{
	"Robert", 69, 12, 69, 10,
	{ 0 },
	{ 0 },
	{
		{ "Robert", "Robert\\Robert", 0, "RLN" },
		{ "RobertCVestLSleeves", "Robert\\RobertCVestLSleeves", 0, "RLN" },
		{ "RobertOVestLSleeves", "Robert\\RobertOVestLSleeves", 0, "RLN" },
		{ "RobertOVestSSleeves", "Robert\\Robert", 0, "RLN" },
	},
	0
};

TCharacterInformation Info_Sophie =
{
	"Sophie", 69, 12, 69, 10,
	{ 0 },
	{ 0 },
	{
		{ "Sophie", "Sophie\\Sophie", 0, "SNV" },
		{ "SophieCoat", "Sophie\\Sophie", 0, "SNV" },
		{ "SophieOpenShirt", "Sophie\\SophieOpenShirt", 0, "SNV" },
		{ "SophieShirt", "Sophie\\SophieShirt", 0, "SNV" },
	},
	0
};

TCharacterInformation Info_Louvre_Patrol =
{
	"Louvre_Patrol", 69, 12, 69, 10,
	{ 0 },
	{ 0 },
	{
		{ "Louvre_Patrol", "securityguard\\securityguard", 0, "LG1" },
		{ "Bank_Patrol", "BankPatrol\\BankPatrol", 0, "BG1" },
	},
	0
};

TCharacterInformation Info_Cop_Patrol =
{
	"Cop_Patrol", 69, 12, 69, 10,
	{ 0 },
	{ 0 },
	{
		{ "Cop_Patrol", "ParisPolice\\ParisPolice", 0, "PJ1" },
		{ "British_Cop_Patrol", "BritishPolice\\BritishPolice", 0, "BP1" },
		{ "DCPJ_Swat", "DCPJSwat\\DCPJSwat", 0, "PJ2" },
		{ "Brit_Gun", "BritishSwat\\BritishSwat", 0, "PS2" },
		{ "DCPJ_Gun", "PoliceDCPJ\\PoliceDCPJ", 0, "PJG" },
	},
	0
};

TCharacterInformation Info_Monk =
{
	"Monk", 69, 12, 69, 10,
	{ 0 },
	{ 0 },
	{
		{ "Monk", "MonkAsn\\MonkAsn", 0, "MK1" },
	},
	0
};

TCharacterInformation Info_Teabing =
{
	"Teabing", 69, 12, 69, 10,
	{ 0 },
	{ 0 },
	{
		{ "Teabing", "Teabing\\Teabing", 0, "TBG" },
		{ "Teabing_SJ", "Teabing\\Teabing_SJ", 0, "TBG" },
	},
	0
};

TCharacterInformation Info_Silas =
{
	"Silas", 69, 12, 69, 10,
	{ 0 },
	{ 0 },
	{
		{ "Silas", "Silas\\Silas", 0, "SLS" },
		{ "SilasHoodDown", "Silas\\SilasHoodDown", 0, "SLS" },
	},
	0
};

TCharacterInformation Info_Dog =
{
	"Dog", 30, 15, 250, 10,
	{ 0 },
	{ 0 },
	{
		{ "Dog", "germanshepherd\\GermanShepard", 0, "DOG" },
	},
	0
};

TCharacterInformation Info_British_Police_SWAT =
{
	"British_Police_SWAT", 69, 12, 69, 10,
	{ 0 },
	{ 0 },
	{
		{ "Brit_Turret", "BritishSwat\\BritishSwat", 0, "PS2" },
	},
	0
};

TCharacterInformation Info_Heavy_Merc =
{
	"Heavy_Merc", 69, 12, 69, 10,
	{ 0 },
	{ 0 },
	{
		{ "Heavy_Merc", "merc02\\Merc2", 0, "MC1" },
	},
	0
};

TCharacterInformation Info_Light_Merc =
{
	"Light_Merc", 69, 12, 69, 10,
	{ 0 },
	{ 0 },
	{
		{ "Light_Merc", "merc01\\Merc1", 0, "MC2" },
	},
	0
};

TCharacterInformation Info_BasicCharacter =
{
	"BasicCharacter", 69, 12, 69, 10,
	{ 0 },
	{ 0 },
	{
		{ "Fache", "Fache\\Fache", 0, "FCH" },
		{ "Sister_Sandrine", "SisterMercedes\\SisterMercedes", 0, "SIS" },
		{ "Sister_Margarite", "SisterMercedes\\SisterMercedes", 0, "SIM" },
		{ "Remy", "Remy\\Remy", 0, "RMY" },
		{ "Remy_Suit", "Remy\\Remy_Suit", 0, "RMY" },
		{ "Vernet", "Vernet\\Vernet", 0, "AVN" },
		{ "Collete", "Collet\\Collet", 0, "COL" },
		{ "Docent", "Docent\\Docent", 0, "DOC" },
		{ "Cinematic_Male", "Remy\\Remy", 0, "DG1" },
		{ "Cinematic_Female", "Remy\\Remy", 0, "PRS" },
		{ "Guardian", "Guardian\\Guardian", 0, "RSG" },
	},
	0
};
