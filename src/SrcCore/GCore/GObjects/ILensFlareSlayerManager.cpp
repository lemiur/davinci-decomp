#include "ILensFlareSlayerManager.h"
#include "TFXParticleTemplate.h"
#define FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }

ILensFlareSlayerManager* ILensFlareSlayerManager::s_pLenFlareSlayerManager;




















// UNWRITTEN: /* static */ void TLensEffectStats::Init()
// {

// }

// UNWRITTEN: /* static */ void TLensEffectStats::Deinit()
// {

// }











// UNWRITTEN: void TLensSectorData::Render(float, const TMatrix4& tmCamera)
// {
//   TParticleRenderAttributes aRenderAttribs;
//   unsigned char wire;
//   int ii;
//   TParticleSynthBasic* pGlow;
//   int jj;














































// }

// UNWRITTEN: void TLensSectorData::Tick(float fElapsed)
// {
//   unsigned char bDone;
//   unsigned int i;
//   unsigned int num;

















// }

// UNWRITTEN: unsigned char TLensSectorData::EnableGlow(bool bEnable, bool EnableQueue)
// {
//   int ii;
//   TParticleSynthBasic* pGlow;
//   int jj;































// }

// UNWRITTEN: unsigned char TLensSectorData::EnableGlowTexture(bool bEnable, void* texture, bool EnableQueue)
// {
//   int ii;
//   TParticleSynthBasic* pGlow;
//   int jj;


































// }

// UNWRITTEN: void TLensSectorData::AllocParticles()
// {
//   int nKeyCount;
//   int jj;
//   int jj;
//   int nGlowCount;
//   int nActualAllocedGlows;
//   TParticleSynthBasic* pPtr;
//   int kk;
//   unsigned char alreadyWarned;












































// }




















// UNWRITTEN: void TLensSectorData::Cleanup()
// {




// }





FX_IMPLEMENT_SCRIPT(ILensFlareSlayerEnabler, IEntity)

// UNWRITTEN: unsigned char ILensFlareSlayerEnabler::Init()
// {













// }

// UNWRITTEN: void ILensFlareSlayerEnabler::Trigger()
// {
//   int zone;












// }

// UNWRITTEN: void ILensFlareSlayerEnabler::UnTrigger()
// {
//   int zone;












// }

// UNWRITTEN: void ILensFlareSlayerEnabler::Prop_Serialize()
// {
//   TArray dLensTextures;




// }




FX_IMPLEMENT_SCRIPT(ILensFlareSlayerManager, IObject)



// UNWRITTEN: ILensFlareSlayerManager::ILensFlareSlayerManager()
// {

















// }

ILensFlareSlayerManager::~ILensFlareSlayerManager()
{
	for (int ii = 0; ii < m_dLensFlareInitData.Length(); ++ii)
	{
		m_dLensFlareInitData[ii].Cleanup();
	}

	if (m_pLensFlareSectors) delete[] m_pLensFlareSectors;
	m_pLensFlareSectors = 0;
}





























TMaterial* ILensFlareSlayerManager::GetMaterial()
{
	return &sm_aMaterial;
}





// UNWRITTEN: /* static */ int ILensFlareSlayerManager::Sort_LensFlareSector_LessThan(const TLensFlare* p1, const TLensFlare* p2)
// {
//   int nSectorOfFirst;
//   int nSectorOfSecond;




// }




// UNWRITTEN: int ILensFlareSlayerManager::EnumerateAndCreateSectors()
// {
//   int nSectorCount;
//   int nSector;
//   int ii;
//   int ii;
//   int nSector;
//   int ii;































// }





// UNWRITTEN: void ILensFlareSlayerManager::Sort_LensFlaresBySector()
// {
//   int nCount;
//   int nSector;
//   int ii;
//   int nLensSector;
//   int nLastSector;
//   int ii;































// }

// UNWRITTEN: void ILensFlareSlayerManager::Sort_LensGlowsBySector()
// {
//   int nSector;
//   void* hndTexture;
//   int ii;
































// }





bool ILensFlareSlayerManager::Init()
{
	if (!IObject::Init())
		return false;

	s_pLenFlareSlayerManager = this;

	m_nSectorCount = EnumerateAndCreateSectors();

	if (m_nSectorCount > 0)
	{
		Sort_LensFlaresBySector();
		Sort_LensGlowsBySector();
		return true;
	}
	else
	{
		return false;
	}
}

// UNWRITTEN: void ILensFlareSlayerManager::Tick(const TGTickParams& params)
// {
//   int ii;




// }

// UNWRITTEN: void ILensFlareSlayerManager::Enable(bool bEnable, void* texture, int zone)
// {
//   int ii;
//   int ii;




























// }

// UNWRITTEN: void ILensFlareSlayerManager::RenderAsSectorManager(int iSector, bool alphaMode, bool, float fTimeElapsed)
// {
//   TMatrix4 tmCamera;
//   TGRenderParams params;
//   int nEndIdx;
//   int ii;



































// }

void ILensFlareSlayerManager::Prop_Serialize()
{
	IObject::Prop_Serialize();

	__s_ILensFlareSlayerManagerScriptDef._fl_Prop_AddGrpList("LensFlareInitData", m_dLensFlareInitData, 10000, 6, __FILE__, __LINE__);
	__s_ILensFlareSlayerManagerScriptDef._fl_Prop_AddGrpList("LensGlowInitData", m_dLensGlowInitData, 10000, 6, __FILE__, __LINE__);
}
