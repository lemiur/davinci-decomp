// Line table: StdDynArray.hpp, StdSequenceOptimizers.h, StdOctTree.h, StdGlobalMaterial.hpp, StdDynArray.h, StdSequenceOptimizers.hpp
#include "TMaterialSplitter.h"
#include "StdArchive.h"
TArray<TMaterialSplitter::TSerializationEntry>* TMaterialSplitter::m_dSerializedNodes;
TArray<TMaterialSplitter::TSerializationEntry>* TMaterialSplitter::m_dSerializedObjects;


















































































































































































































































































































































































































































































































































































































/* static */ void TMaterialSplitter::SerializeSplitNodeOctTree(TArchive& archive, TOctTreeNode*& pRoot)
{
	if (archive.version > 0x90014)
	{
		if (archive.IsReading())
			pRoot = LoadOctTree(archive);
		else
			SaveOctTree(archive, pRoot);
	}


















}





/* static */ TOctTreeNode* TMaterialSplitter::LoadOctTree(TArchive& archive) // NONMATCHING: the header validity test (version below 2 or equal to 2) branches differently; 36/94 words
{
	TOctTreeHeaderData header;
	archive.Serialize(&header, sizeof(header));

	if (!header.IsValid())
		return 0;


	unsigned char* pDataBuffer = new unsigned char[header.totalBufferSize];
	archive.Serialize(pDataBuffer, header.totalBufferSize);


	unsigned char* pTreeBuffer = pDataBuffer;
	TOctTreeNode* pRootNode = 0;

	if (header.version == 2)
		BuildTreeFromFlatBuffer(header, pTreeBuffer, pRootNode);
	else if (header.version < 2)
	{


		static bool bWarned = false;

		if (!bWarned)
		{

			bWarned = true;
		}
		BuildTreeFromFlatBuffer_BackwardCompatible(header, pTreeBuffer, pRootNode);
		delete[] pDataBuffer;
	}
	else
	{

		return 0;
	}

	return pRootNode;
}





/* static */ void TMaterialSplitter::BuildTreeFromFlatBuffer(const TMaterialSplitter::TOctTreeHeaderData& header, unsigned char*& pNodeBufPtr, TOctTreeNode*& pNode)
{
	pNode = reinterpret_cast<TOctTreeNode*>(pNodeBufPtr);
	pNodeBufPtr += header.nodeSize;
	if (pNode->m_numObjects)
	{
		unsigned char* pCurrObj = pNodeBufPtr;
		pNode->m_dObjects = new TArray<TOctTreeDataInterface*>;
		pNode->m_dObjects->SetAllocLength(pNode->m_numObjects);

		for (unsigned int i = 0; i < pNode->m_numObjects; i++)
		{
			TSplitNodeOctTreeExportData* pThisExportedSplitNode = reinterpret_cast<TSplitNodeOctTreeExportData*>(pCurrObj);
			pNode->m_dObjects->Add(pThisExportedSplitNode);
			pCurrObj += header.objectSize;
		}
		pNodeBufPtr += header.objectSize * pNode->m_numObjects;
	}


	for (unsigned int i = 0; i < TOctTreeNode::NUM_CHILDREN; i++)
	{
		if (pNode->m_children[i])
		{

			BuildTreeFromFlatBuffer(header, pNodeBufPtr, pNode->m_children[i]);
		}
	}
}





// UNWRITTEN: /* static */ void TMaterialSplitter::BuildTreeFromFlatBuffer_BackwardCompatible(const TMaterialSplitter::TOctTreeHeaderData& header, unsigned char*& pNodeBufPtr, TOctTreeNode*& pNode)
// {
//   TOctTreeNode_Version1* pVersionControlledNode;
//   unsigned int i;
//   unsigned char* pCurrObj;
//   unsigned int i;
//   TSplitNodeOctTreeExportData* pThisExportedSplitNode;
//   TSplitNodeOctTreeExportData* pCreatedNode;
//   unsigned int i;



















































// }





// UNWRITTEN: /* static */ void TMaterialSplitter::SaveOctTree(TArchive& archive, TOctTreeNode* pRoot)
// {
//   unsigned char* pDataBuffer;
//   TOctTreeHeaderData octheader;
//   unsigned int i;
//   unsigned int i;










































// }




/* static */ void TMaterialSplitter::BuildNodeList(TOctTreeNode* pRoot)
{
	if (!pRoot)
		return;



	TSerializationEntry thisNodeEntry;
	thisNodeEntry.m_size = sizeof(TOctTreeNode);
	thisNodeEntry.m_pBuf = new unsigned char[thisNodeEntry.m_size];
	MemCpy(thisNodeEntry.m_pBuf, pRoot, sizeof(TOctTreeNode));


	if (pRoot->m_dObjects)
	{
		for (unsigned int i = 0; i < pRoot->m_dObjects->Length(); i++)
		{
			TSplitNode* pThisNode = static_cast<TSplitNode*>((*pRoot->m_dObjects)[i]);

			TSerializationEntry thisObjectEntry;
			thisObjectEntry.m_size = sizeof(TSplitNodeOctTreeExportData);
			thisObjectEntry.m_pBuf = new unsigned char[thisObjectEntry.m_size];
			MemCpy(thisObjectEntry.m_pBuf, &pThisNode->m_exportData, sizeof(TSplitNodeOctTreeExportData));

			thisNodeEntry.m_objectList.Add(m_dSerializedObjects->Length());
			m_dSerializedObjects->Add(thisObjectEntry);
		}
	}

	m_dSerializedNodes->Add(thisNodeEntry);



	for (unsigned int i = 0; i < TOctTreeNode::NUM_CHILDREN; i++)
	{
		if (pRoot->m_children[i])
			BuildNodeList(pRoot->m_children[i]);
	}

}




/* static */ void TMaterialSplitter::BuildFlatDataBuffer(unsigned char*& pDataBuffer, unsigned int& dataBufferSize)
{
	unsigned int totalNodeSize = 0;
	for (unsigned int i = 0; i < m_dSerializedNodes->Length(); i++)
		totalNodeSize += (*m_dSerializedNodes)[i].m_size;

	unsigned int totalObjectSize = 0;
	for (unsigned int i = 0; i < m_dSerializedObjects->Length(); i++)
		totalObjectSize += (*m_dSerializedObjects)[i].m_size;

	dataBufferSize = totalNodeSize + totalObjectSize;
	dataBufferSize = (dataBufferSize + 3) & ~3;


	pDataBuffer = new unsigned char[dataBufferSize];
	MemSet(pDataBuffer, 0, dataBufferSize);
	unsigned char* pCurr = pDataBuffer;
	for (unsigned int i = 0; i < m_dSerializedNodes->Length(); i++)
	{
		TSerializationEntry& thisNodeEntry = (*m_dSerializedNodes)[i];
		MemCpy(pCurr, thisNodeEntry.m_pBuf, thisNodeEntry.m_size);
		pCurr += thisNodeEntry.m_size;

		for (unsigned int j = 0; j < thisNodeEntry.m_objectList.Length(); j++)
		{
			TSerializationEntry& thisObjectEntry = (*m_dSerializedObjects)[thisNodeEntry.m_objectList[j]]; // not recorded in the debug info
			MemCpy(pCurr, thisObjectEntry.m_pBuf, thisObjectEntry.m_size);
			pCurr += thisObjectEntry.m_size;
		}
	}
}
