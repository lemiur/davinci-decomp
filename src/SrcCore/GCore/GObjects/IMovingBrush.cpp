// Line table: IMovingBrush.h, StdDynArray.h, InstanceManager.h





















































// UNWRITTEN: char* IMovingBrush::GetScriptName() const { }
// UNWRITTEN: IMovingBrush::IMovingBrush()
// {




















// }

// UNWRITTEN: IMovingBrush::~IMovingBrush()
// {
// }

// UNWRITTEN: void IMovingBrush::Prop_Serialize()
// {
//   unsigned int iFlag;
//   unsigned int nIndex;
//   unsigned int iFlag;
//   unsigned int nIndex;


















// }

// UNWRITTEN: unsigned char IMovingBrush::Init()
// {
//   unsigned char bSuccess;






















// }

// UNWRITTEN: void IMovingBrush::ComputeChildData()
// {
//   TMatrix4 BrushMtx;
//   TMatrix4 BrushMtxInv;
//   TArray dChildren;
//   int c;
//   int len;
//   TMatrix4 ParRelMtx;









// }




































































// UNWRITTEN: void IMovingBrush::ReceiveMessage(TTriggerMessage*) { }

// UNWRITTEN: void IMovingBrush::Tick(const TGTickParams& params)
// {
//   float fCineTime;
//   float fDelta;
//   TMatrix4 BrushMtx;
//   int c;
//   int len;
//   TMatrix4 newChildMtx;




















































// }




// UNWRITTEN: void IMovingBrush::Event_GainChild(const TEventParams_GainChild& params)
// {
//   TMatrix4 BrushMtx;
//   TMatrix4 BrushMtxInv;
//   TMatrix4 ParRelMtx;








// }




// UNWRITTEN: void IMovingBrush::Event_LoseChild(const TEventParams_LoseChild& params)
// {
//   int c;
//   int len;











// }

// UNWRITTEN: void IMovingBrush::Event_CineEnd()
// {
















// }

// UNWRITTEN: CINESTATE IMovingBrush::Cine_Play(CINESTATE nNewState, bool bRelative)
// {








// }

// UNWRITTEN: void IMovingBrush::Trigger()
// {

// }

// UNWRITTEN: void IMovingBrush::UnTrigger()
// {

// }

// UNWRITTEN: void IMovingBrush::DoAction(unsigned int nAction)
// {
//   unsigned char bMoving;
//   unsigned char bDone;

































































// }

// UNWRITTEN: unsigned char IMovingBrush::SerializeSaveGame(TArchive& archive)
// {
//   TMatrix4 m;







// }
