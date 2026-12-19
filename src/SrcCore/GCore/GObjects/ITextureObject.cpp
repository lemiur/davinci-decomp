#include "ITextureObject.h"
#include "InstanceManager.h"








IMPLEMENT_INSTANCE(ITextureObject, "IObject")

ITextureObject::ITextureObject()
{
	faceOptimize = true;
}

ITextureObject::~ITextureObject()
{

}

void ITextureObject::Prop_Serialize()
{
	IObject::Prop_Serialize();

	aCsgMode.Prop_Add(&__s_ITextureObjectScriptDef);
	__s_ITextureObjectScriptDef.Prop_AddBool("Face Optimize?", faceOptimize, 0);
}
