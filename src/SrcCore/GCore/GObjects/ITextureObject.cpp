#include "ITextureObject.h"
#include "InstanceManager.h"








IMPLEMENT_INSTANCE(ITextureObject, "IObject")

ITextureObject::ITextureObject() // NONMATCHING: TCSGModeController inlines TControllerInterface in place of the recorded call
{
	faceOptimize = true;
}

ITextureObject::~ITextureObject() // NONMATCHING: TCSGModeController inlines TControllerInterface in place of the recorded call
{

}

// UNWRITTEN: void ITextureObject::Prop_Serialize()
// {




// }
