#ifndef TMATERIALSPLITTER_H
#define TMATERIALSPLITTER_H

// TMaterialSplitter: static helpers that stream a material split oct-tree (TMaterialSplitter.cpp). The debug info
// records no data members for it.
#include "stdMemory.h"
#include "StdDynArray.h"
#include "StdOctTree.h"
#include "ps2_renderimplementation.h"
class TArchive;
class TOctTreeNode;

// A node of the material split tree, before it is flattened into the oct-tree export data.
class TSplitNode : public TOctTreeDataInterface
{
public:
	unsigned int m_nodeDepth;
	TBoundBox m_splitNodeBox;
	TArray<int> m_dVertices; // DWARF: element type not recorded
	TArray<int> m_dIndecies; // DWARF: element type not recorded
	TSplitNode* m_childNodes[2];
	float r;
	float g;
	float b;
	bool m_bLeafNode;
	unsigned int m_id;
	TSplitNodeOctTreeExportData m_exportData;
};

class TMaterialSplitter
{
public:
	class TOctTreeHeaderData
	{
	public:
		char stamp[4];
		unsigned int version;
		unsigned int totalBufferSize;
		unsigned int numNodes;
		unsigned int numObjects;
		unsigned int nodeSize;
		unsigned int objectSize;

		TOctTreeHeaderData()
		{
			StrCpy(stamp, "OCT");
			version = 2;
			totalBufferSize = numNodes = numObjects = nodeSize = objectSize = 0;
		}
		// the current layout is version 2; older trees load through the backward-compatible builder
		bool IsValid() const
		{
			if (StrICmp(stamp, "OCT") != 0)
				return false;
			if (version < 2)
				return true; // an older layout
			if (version == 2)
				return true;
			return false;
		}
	};
	class TSerializationEntry
	{
	public:
		unsigned char* m_pBuf;
		unsigned int m_size;
		TArray<unsigned int> m_objectList;
		TSerializationEntry() : m_pBuf(0), m_size(0) {}
	};
	static TArray<TSerializationEntry>* m_dSerializedNodes;
	static TArray<TSerializationEntry>* m_dSerializedObjects;

	static void SerializeSplitNodeOctTree(TArchive& archive, TOctTreeNode*& pRoot);
	static TOctTreeNode* LoadOctTree(TArchive& archive);
	static void BuildTreeFromFlatBuffer(const TOctTreeHeaderData& header, unsigned char*& pNodeBufPtr, TOctTreeNode*& pNode);
	static void BuildTreeFromFlatBuffer_BackwardCompatible(const TOctTreeHeaderData& header, unsigned char*& pNodeBufPtr, TOctTreeNode*& pNode);
	static void SaveOctTree(TArchive& archive, TOctTreeNode* pRoot);
	static void BuildNodeList(TOctTreeNode* pRoot);
	static void BuildFlatDataBuffer(unsigned char*& pDataBuffer, unsigned int& dataBufferSize);
};

#endif
