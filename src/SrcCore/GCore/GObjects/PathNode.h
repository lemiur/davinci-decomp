#ifndef PATHNODE_H
#define PATHNODE_H

#include "StdMathVector.h"
#include "StdDynArray.h"

class ICharacter;

class TPathNode
{
public:
	TVectorP vector;
	unsigned short indexConnection;
	unsigned char connectionCount;
	unsigned char flags;
	unsigned int obselete;
};

class TPathNodeConnection
{
public:
	unsigned short distance;
	unsigned char pathCoolDownTimer;
	unsigned int flags;
	unsigned short destinationNodeIndex;
	unsigned short pathCoolDownFlag;
	unsigned int utilityID;
	unsigned short stepHeight;
	unsigned short dropHeight;
};

class TDebugCylinder
{
public:
	TVectorP base;
	TVectorP top;
	float height;
	float radius;
};

class TCollision;
class TCollisionInterface;
class TPathSystem
{
public:
	unsigned int size;
	unsigned short offset_connection;
	unsigned short offset_node;
	unsigned short offset_group;
	unsigned short offset_tree;
	unsigned short offset_jump;
	unsigned short offset_patrolNode;
	unsigned short offset_nodePair;
	unsigned short offset_coverPoint;
	unsigned short count_connection;
	unsigned short count_node;
	unsigned short count_group;
	unsigned short count_tree;
	unsigned short count_jump;
	unsigned short count_patrolNode;
	unsigned short count_nodePair;
	unsigned short count_coverPoint;

	static unsigned short GetLastStepHeight();
	static bool GetIsLastLedgeGrabbable();
	static bool GetIsLastPrecludeStepUp();
	static void Debug_Render();
	static TPathSystem* GetGlobal();
	static TPathSystem* GetDummy();
	TPathNode* GetNodes() { return (TPathNode*)((char*)this + offset_node); }
	static bool DetectPoint(TCollision* pDst, const TVector& v1, const TVector& v2, TCollisionInterface* pCollision, TArray<TCollisionInterface*>* pdCollisions, bool (*pTest)(TCollision*, const TVector&, const TVector&, float, float), bool b);
	int QueryNearestToPoint(const TVector& v, ICharacter* pCharacter, bool bTowardsNode, bool* pbCompleted);
	int QueryNearestToPoint(const TVector& v, bool bTowardsNode, bool* pbCompleted, float maxStep, float maxDrop);
	int QueryNearestInNodeList(ICharacter* pCharacter, bool bWalkToNode, ICharacter* pDifferentWalker, bool* pbCompleted);
	void QueryAllInRange(TArray<int>& nodeIndexes, const TVector& v, float minRange, float maxRange);
};

class TPathConnectionUtility
{
public:
	class TPathConnectionUtilitySet
	{
	public:
		TArray<unsigned int> m_dObjects;
	};

	static TArray<TPathConnectionUtilitySet> s_dObjectSets;
	static void ResetStatics();
	static void AddObject(unsigned int* pUtilityID, unsigned int addObjectID);
	static TArray<unsigned int>& GetObjects(unsigned int utilityID);
};

#endif
