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

// UNWRITTEN: void TFXMeshTemplate::Prop_Serialize(TScriptDef* pScript)
// {


















// }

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
