#include "TFXMeshTemplate.h"

#define FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }



// UNWRITTEN: TFXMeshTemplate::TFXMeshTemplate()
// {













// }

// UNWRITTEN: TFXMeshTemplate::~TFXMeshTemplate()
// {





// }

// UNWRITTEN: unsigned char TFXMeshTemplate::PreCache()
// {
//   TString strMeshFileName;
//   unsigned char ret;
//   TMeshModelInterface* pIF;
//   signed char baseMesh;
//   TArray dMeshList;
//   int iMesh;
//   TMaterial* pMaterial;







































































// }

void TFXMeshTemplate::Prop_Serialize(TScriptDef* pScript)
{
	pScript->Prop_AddRes("Mesh Filename", "Effects\\Mesh\\Resources", "Effects\\Mesh\\Resources", ".msh", m_strMeshFilename, 0)->SetSlayEdPropType(2);
	pScript->Prop_AddStr("BoneAnim Filename", m_strBoneAnimFilename, 0)->SetSlayEdPropType(2);

	pScript->Prop_AddFlt("Lifetime", m_fLifetime, 0, 0.0f, 1.0e38f)->SetSlayEdPropType(2);

	pScript->_fl_Prop_AddGrp("Color", m_aColor, 0, __FILE__, __LINE__)->SetSlayEdPropType(2);
	pScript->_fl_Prop_AddGrp("Distortion (Screen Distortion, Normal based)", m_aDistortion, 0, __FILE__, __LINE__)->SetSlayEdPropType(2);
	pScript->_fl_Prop_AddGrp("Opacity", m_anOpacity, 0, __FILE__, __LINE__)->SetSlayEdPropType(2);
	pScript->_fl_Prop_AddGrp("Scale", m_aScale, 0, __FILE__, __LINE__)->SetSlayEdPropType(2);
	pScript->_fl_Prop_AddGrp("Offset", m_aOffset, 0, __FILE__, __LINE__)->SetSlayEdPropType(2);
	pScript->_fl_Prop_AddGrp("Rotation", m_aRotation, 0, __FILE__, __LINE__)->SetSlayEdPropType(2);
	pScript->_fl_Prop_AddGrp("Texture", m_aTextureCoords, 0, __FILE__, __LINE__)->SetSlayEdPropType(2);

	pScript->_fl_Prop_AddFlg_Begin("Options", m_flgOptions, 0, __FILE__, __LINE__);
	pScript->Prop_AddFlgBit("Additive Blend", m_flgOptions, 0, 1)->SetSlayEdPropType(2);
	pScript->Prop_AddFlgBit("Detach", m_flgOptions, 0, 2)->SetSlayEdPropType(2);
	pScript->Prop_AddFlgBit("Clamp Texture UVs", m_flgOptions, 0, 4)->SetSlayEdPropType(2);
	pScript->Prop_AddFlg_End();
}

// UNWRITTEN: void TFXMeshTemplate::Serialize(TArchive& aArchive)
// {
//   int nFlags;
























// }

TString TFXMeshTemplate::toString() const
{
	return TString("TFXMeshTemplate = %s\nMesh = %s\nLifetime = %0.3f\n", *m_strMeshName, *m_strMeshFilename, m_fLifetime) + TFXTemplate::toString();
}

// UNWRITTEN: /* static */ void* TFXMeshTemplate::ResourceSerialize(TArchive& aArchive, int, const TFileName&)
// {
//   IFXMeshTemplate aTemplate;
//   TProperty* pProperty;









// }

void TFXMeshTemplate::ResourceFree(void* pData)
{
	delete static_cast<TFXMeshTemplate*>(pData);
}



FX_IMPLEMENT_SCRIPT(IFXMeshTemplate, IGroupEntity)

IFXMeshTemplate::IFXMeshTemplate()
{
	m_pInstance = 0;
	GetScriptDef()->SetPersistent(true);
	managerFlags |= 0x400001;

}

// UNWRITTEN: IFXMeshTemplate::~IFXMeshTemplate()
// {


// }













































void IFXMeshTemplate::Prop_Serialize()
{
	IGroupEntity::Prop_Serialize();

	GetScriptDef()->_fl_Prop_AddGrp("IFXMeshTemplate", m_Template, 0, __FILE__, __LINE__)->nSlayEdPropType = 2;
}
