#include "DaVinciSaveSystem.h"
#include "InstanceManager.h"







IMPLEMENT_INSTANCE(ISaveLinker, "IEntity")

ISaveLinker::ISaveLinker()
{

}


bool ISaveLinker::Init()
{
	return IObject::Init();
}



void ISaveLinker::Prop_Serialize()
{
	IObject::Prop_Serialize();
	__s_ISaveLinkerScriptDef.Prop_AddInstList("Serialized Objects", m_savedObjects, 1024, 0)->nSlayEdPropType = 2;
}









void ISaveLinker::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }












// UNWRITTEN: /* static */ void ISaveLinker::SerializeSaveData(TArchive& archive)
// {
//   int numObjects;
//   int i;
//   IObject* obj;
//   int i;
//   int i;
//   ICharacterDaVinci* ally;
//   TArray saveObjects;
//   int i;
//   int i;
//   int j;
//   int numObjects;
//   int i;
//   TArray objectList;
//   signed char @35266;




































































// }





// UNWRITTEN: /* static */ void ISaveLinker::SerializeObject(IObject* object, TArchive& archive)
// {
//   int id;
//   unsigned char objFlags;
//   int ownerId;
//   TString scriptName;
//   TMatrix4 world;
























































// }

// UNWRITTEN: /* static */ IObject* ISaveLinker::DeserializeObject(TArchive& archive)
// {
//   int id;
//   IObject* obj;
//   unsigned char objFlags;
//   unsigned char alive;
//   unsigned char dynamic;
//   TString scriptName;
//   TMatrix4 world;








































































// }
