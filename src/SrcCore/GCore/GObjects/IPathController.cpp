#include "IPathController.h"
#include "InstanceManager.h"




















IMPLEMENT_INSTANCE(IPathController, "IPathNodeBase")

IPathController::IPathController()
{
	managerFlags |= 0x8;
	m_pParent = 0;
}

// UNWRITTEN: void IPathController::Event_Delete()
// {
//   TPathNodeConnection* pConnections;
//   TPathNode* pNodes;
//   int n;
//   TPathNode& node;
//   int i;





// }


// UNWRITTEN: void IPathController::Tick(const TGTickParams& params)
// {
//   TPathNode* pNodes;
//   int n;
//   TPathNode& node;














// }

// UNWRITTEN: unsigned char IPathController::Init()
// {









// }

void IPathController::MarkNodes()
{
	for (int n = 0; n < m_dpNode.Length(); n++)
		m_dpNode[n]->m_pPathController = this;
}

// UNWRITTEN: /* static */ TVector* IPathController::GetNodeVelocity(int nodeIndex)
// {
//   TArray dController;
//   int n;
//   int i;










// }


// UNWRITTEN: /* static */ TVector IPathController::GetNodeFuturePosition(int nodeIndex, float futureTime)
// {
//   TArray dController;
//   int n;
//   int i;
//   IBrushPersistent* pParentBrush;
//   TCinematic* pCinematic;
//   float time;
//   TMatrix4 futurePosM;































// }

// UNWRITTEN: void IPathController::CalculateOffsets()
// {
//   TPathNode* pNodes;
//   TMatrix4 inverse;
//   TMatrix4 world;
//   int n;
//   TVector localOffset;














// }














// UNWRITTEN: void IPathController::Serialize(TArchive& aArchive)
// {
//   int n;







// }

// UNWRITTEN: void IPathController::Prop_Serialize()
// {






// }
