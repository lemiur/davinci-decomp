#ifndef ESMMODELSTATICINST_H
#define ESMMODELSTATICINST_H

#include "SceneMeshModelInstance.h"

class TESMModelStaticInst : public TMeshModelFullInstance
{
public:
	TESMModelStaticInst(TMeshModel* pTemplate);
	PROPERTY_RTTI(TESMModelStaticInst, TMeshModelFullInstance)
};

#endif
