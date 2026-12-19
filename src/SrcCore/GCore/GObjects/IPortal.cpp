// IPortal.cpp -- visibility portals between scene sectors.
// Line table: IPortal.h, InstanceManager.h

#include "IPortal.h"
#include "InstanceManager.h"








IMPLEMENT_INSTANCE(IPortal, "ITextureObject")

IPortal::IPortal()
{
	opacity = 1.0f;
	forceWholePortal = false;
}

IPortal::~IPortal()
{

}

void IPortal::Prop_Serialize()
{
	ITextureObject::Prop_Serialize();

	__s_IPortalScriptDef.Prop_ReadOnly(&aCsgMode, true);
	__s_IPortalScriptDef.Prop_AddFlt("Opacity", opacity, 0, 0.0f, 1.0f);
	__s_IPortalScriptDef.Prop_AddBool("Force whole portal?", forceWholePortal, 0);
}

void IPortal::SerializeProperties(TArchive& aArchive)
{
	ITextureObject::SerializeProperties(aArchive);

	if (aCsgMode.m_nTrait != 0) // a portal always adds
	{
		aCsgMode.SetTrait(0);
	}
}
