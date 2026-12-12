#include "TStrippedStaticData.h"
#include "EGInterface.h"
#include "GameAPI.h"
#include "StdSimple.h"
#include "GMMesh.h"
#include "EGlobalMeshRenderTypes.h"
#include "IRenderDisabler.h"
#include "GO.h"

































TStrippedStaticDataBase::TStrippedStaticDataBase()
	: m_objectScale(1.0f),
	  m_staticLightingHandle(-1),
	  m_worldMat(true),
	  m_bLightingInitialized(false),
	  m_bApplyOnlyAmbientLighting(false),
	  m_bHasCollision(true),
	  m_autoGenerateBound(false),
	  m_bFadeMode(false),
	  m_alphaFadeWhenCharIsNear(false),
	  m_bAlwaysRenderInAlphaGroup(false),
	  m_applyStaticLighting(false),
	  m_addBlendMode(false),
	  m_dontSegment(false),
	  m_alwaysAlphaGroup(false),
	  m_bHasTransparency(false),
	  m_isCurrentVisibleStatus(1)
{

}



void TStrippedStaticDataBase::ComputeRenderMatrix(TMatrix4& output) const // NONMATCHING: vector scaling reuses the scale instead of reloading after each axis
{
	output = m_worldMat;
	if (m_objectScale != 1.0f) {
		output.rx *= m_objectScale;
		output.ry *= m_objectScale;
		output.rz *= m_objectScale;
	}
}





TStrippedStaticData_Serialized::TStrippedStaticData_Serialized()
	: m_textureVariationIndex(0),
	  m_fFadeOutStart(400.0f),
	  m_fFadeOutEnd(600.0f),
	  m_renderDisablerId(0),
	  m_drawPriority(1),
	  m_ambient(1, 0, 0, 0),
	  m_boostAmbient(1, 0, 0, 0),
	  m_rEst(0),
	  m_gEst(0),
	  m_bEst(0),
	  m_managedMeshID(0),
	  m_sectorID(-1),
	  m_sourceObjectID(0)
{


}





TStrippedStaticData_Serialized::~TStrippedStaticData_Serialized()
{
}



























































































// UNWRITTEN: void TStrippedStaticData_Serialized::Prop_Serialize(TScriptDef* pDef)
// {
























// }












TStrippedStaticData::TStrippedStaticData() // NONMATCHING: needs TProjectorLightCache default constructor in GameAPIRender.h
	: m_fFadeOutStart(400.0f),
	  m_fFadeOutEnd(600.0f),
	  m_bFirstRenderPass(true),
	  m_alreadyWarnedStaticLighting(false),
	  m_fDistanceFade(1.0f),
	  m_pMesh(0),
	  m_pTrivialMesh(0),
	  m_thisFrameAlpha(-1.0f),
	  m_renderDisabler(0)
{

	m_projectorMask = 0;

}

void TStrippedStaticData::Set(const TStrippedStaticData_Serialized* pSrc) // NONMATCHING: needs inline IRenderDisabler::GetRTTI in IEnabler.h
{
	TStrippedStaticDataBase::operator=(*pSrc);

	m_debugClr.Set(255, 0, 0, 0);
	m_ambientClr = pSrc->m_ambient;
	m_boostAmbientClr = pSrc->m_boostAmbient;
	m_estimated.Set(255, pSrc->m_rEst, pSrc->m_gEst, pSrc->m_bEst);
	m_managedMeshID = pSrc->m_managedMeshID;
	m_sectorID = pSrc->m_sectorID;
	m_textureVariationIndex = pSrc->m_textureVariationIndex;
	m_fFadeOutStart = pSrc->m_fFadeOutStart;
	m_fFadeOutEnd = pSrc->m_fFadeOutEnd;
	unsigned char priority = (unsigned char)pSrc->m_drawPriority; // QUIRK: lbu at 003f82e0 narrows the int before clamping.
	m_drawPriority = priority < 1 ? 1 : (priority > 255 ? 255 : priority);
	m_renderDisabler = rtti_cast<IRenderDisabler>(TGO::GetObject(pSrc->m_renderDisablerId));
}





// UNWRITTEN: unsigned char TStrippedStaticData::Init(TStaticManager* pManager, IObject* pEngineCallback)
// {
//   TMatrix4 renderMat;
//   TVector center;
//   float radius;
//   TQuadSphere localSphere;
//   TVector scaleVec;
//   float maxScale;
//   TBoundBox octTreeBoundingBox;
//   TArray dArray;
//   TBox generatedBound;
//   TBoundBox boundingBox;
//   TArray& meshBounds;
//   TArray boxBounds;
//   TArray sphereBounds;
//   TArray cylinderBounds;
//   int i;
//   TBox boxBound;
//   TMatrix4 transform;
//   TSphere sphereBound;
//   TCylinder cylinderBound;
//   TMatrix4 transform;
//   int i;
//   int i;
//   int i;



























































































// }








void TStrippedStaticData::ComputeRenderAmbientTerm() // NONMATCHING: bytes match but the sum has an extra line row
{
	if (m_applyStaticLighting && m_staticLightingHandle != -1)
	{
		TColor ambient;
		if (m_bApplyOnlyAmbientLighting || !m_pMesh->m_IF->BindToStaticLighting(m_pMesh->m_baseMesh, m_staticLightingHandle, ambient))
		{
			if (!m_bApplyOnlyAmbientLighting)
			{


				m_alreadyWarnedStaticLighting = true;
			}




			int intensity = m_estimated.r + m_boostAmbientClr.r; // QUIRK: all three channels share the red sum at 003f7068.
			m_ambientClr.r = intensity > 255 ? 255 : intensity;
			m_ambientClr.g = intensity > 255 ? 255 : intensity;
			m_ambientClr.b = intensity > 255 ? 255 : intensity;


			if (m_bApplyOnlyAmbientLighting)
				m_staticLightingHandle = -1;
		}
	}
}



bool TStrippedStaticData::CanBeTrivialMeshRendered() const
{
	if (m_pTrivialMesh)
	{
		if (m_bAlwaysRenderInAlphaGroup)
			return false;

		if (!m_addBlendMode)
		{
			if (m_bApplyOnlyAmbientLighting || m_applyStaticLighting)
			{

				if (m_pMesh->m_hAnim)
					return false;

				return true;
			}
		}
		return false;
	}
	return false;
}





// UNWRITTEN: void TStrippedStaticData::PreRenderSetup()
// {
//   TVector delta;
//   float lSquared;
//   float distance;
//   float newAlpha;





























// }


































































bool TStrippedStaticData::ComputeVisibilityState()
{
	m_isCurrentVisibleStatus = 1;

	if (m_pMesh)
	{
		m_isCurrentVisibleStatus = IStandard->base.pIF->pEngine->Context_ClipSphere(m_boundingSphere.m_Center, m_boundingSphere.m_Radius);
	}


	return m_isCurrentVisibleStatus != 1;
}

void TStrippedStaticData::ComputeProjectorLighting(int iSector)
{
	if (IStandard->base.pIF->pEngine->Scene_IsProjectorActive())
	{
		TVector center = m_boundingSphere.m_Center;

		IStandard->base.pIF->pEngine->Scene_GetProjector(m_projectorMask, center, m_boundingSphere.m_Radius, iSector, &m_staticLightMask);
	}
}





bool TStrippedStaticData::ComputeTransparencyState()
{
	m_bHasTransparency = m_alwaysAlphaGroup;
	if (!m_bHasTransparency && m_thisFrameAlpha * m_ambientClr.a * (1.0f / 255.0f) < 1.0f)
		m_bHasTransparency = true;
	return m_bHasTransparency;
}




// UNWRITTEN: unsigned char TStrippedStaticData::Render(bool alphaMode, bool, float fTimeElapsed)
// {
//   TRGBA renderAmbient;
//   TRGBA& sceneAmbient;
//   int zBias;


















































































// }
