#include "TStrippedStaticData.h"








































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

// UNWRITTEN: void TStrippedStaticData::Set(const TStrippedStaticData_Serialized* pSrc)
// {













// }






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








// UNWRITTEN: void TStrippedStaticData::ComputeRenderAmbientTerm()
// {
//   TColor ambient;
























// }



// UNWRITTEN: unsigned char TStrippedStaticData::CanBeTrivialMeshRendered() const
// {



















// }





// UNWRITTEN: void TStrippedStaticData::PreRenderSetup()
// {
//   TVector delta;
//   float lSquared;
//   float distance;
//   float newAlpha;





























// }


































































// UNWRITTEN: unsigned char TStrippedStaticData::ComputeVisibilityState()
// {









// }

// UNWRITTEN: void TStrippedStaticData::ComputeProjectorLighting(int iSector)
// {
//   TVector center;





// }





// UNWRITTEN: unsigned char TStrippedStaticData::ComputeTransparencyState()
// {




// }




// UNWRITTEN: unsigned char TStrippedStaticData::Render(bool alphaMode, bool, float fTimeElapsed)
// {
//   TRGBA renderAmbient;
//   TRGBA& sceneAmbient;
//   int zBias;


















































































// }
