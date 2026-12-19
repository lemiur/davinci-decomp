#include "TFXParticleTemplate.h"
#include "StdArchive.h"








// A colour property defaults to opaque white.
TColorProperty::TColorProperty()
{ r = 255; g = 255; b = 255; a = 255;
}

TColorProperty::~TColorProperty()
{

}
void TColorProperty::Serialize(TArchive& aArchive)
{
	aArchive << b;
	aArchive << g;
	aArchive << r;
	aArchive << a;
}

// A colour links to no instances.


void TColorProperty::UpdateIDLinks(TIDLinkHash&) {}




bool TColorProperty::IsInstanceRef(IInstance*) { return false; }




void TColorProperty::UpdateInstanceRef(IInstance*, IInstance*) {}



void TColorProperty::AccumulateInstanceRef(TArray<IInstance*>&) {}
