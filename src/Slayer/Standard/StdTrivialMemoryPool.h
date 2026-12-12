#ifndef STDTRIVIALMEMORYPOOL_H
#define STDTRIVIALMEMORYPOOL_H

#include "StdArchive.h"
#include "stdMemory.h"

class TTrivialMemoryPool
{
public:
	struct TOverview
	{
		int m_uniqueIdentifier;
		unsigned int m_absoluteLimit;
		unsigned int m_monitoredLimit;
		bool m_limitViolated;
		unsigned int m_bytesUsed;
		unsigned int m_bytesUsed_IncludingAlignment;
		unsigned int m_bytesAvail;
		unsigned int m_allocations;
		unsigned int m_frees;
		unsigned int m_measurePeakUsed;
		void* m_preAssignedAddress;
		bool m_ownedMemory;

		void Reset()
		{
			m_limitViolated = false;
			m_bytesUsed = m_bytesUsed_IncludingAlignment = 0;
			m_bytesAvail = m_absoluteLimit;
			m_allocations = m_frees = 0;
			m_measurePeakUsed = 0;
		}
	};

	struct TAssetReference
	{
		const char* m_pName;
		int m_totalBytes;
		short m_totalAllocations;
		short m_totalFrees;

		void Init(const char* pName)
		{
			m_pName = pName;
			m_totalBytes = m_totalAllocations = m_totalFrees = 0;
		}
	};

	struct TAllocationNode
	{
		TAllocationNode* m_pNext;
		TAllocationNode* m_pPrev;
		int m_size;
		unsigned int m_pad;
	};

	TTrivialMemoryPool(int uniqueIdentifierIndex, unsigned int absoluteLimit, unsigned int monitoredLimit);
	TTrivialMemoryPool(int uniqueIdentifierIndex, void* pBaseAddress, void* pTopAddress, unsigned int monitoredLimit);
	~TTrivialMemoryPool();
	void Init();
	void UnInit();
	void BeginAsset(const char* pName, bool lookForRepeats);
	void EndAsset();
	void* Allocate(unsigned int size, int alignment);
	void* AssignMarkedTrailingBufferForSerialize(int bytes);
	void Reset();
	void InitializeMemory(void* pData, int size, int sizeIncludingAlignment);
	static void MeasureMemory(TTrivialMemoryPool* pPool, int iSegment);
	static void MeasureMemory_Output(const TString&, bool);

	void AdvanceTrailingBuffer(int len)
	{
		m_pStartTrailingBuffer += len;
		m_trailingBufferBytesRead += len;
		m_trailingBufferSize -= len;
	}

	void ClearTrailingBuffer()
	{
		m_pStartTrailingBuffer = 0;
		m_trailingBufferSize = 0;
		m_trailingBufferBytesRead = 0;
	}

	unsigned char* m_pStartTrailingBuffer;
	int m_trailingBufferSize;
	int m_trailingBufferBytesRead;
	TOverview m_overview;
	TAssetReference m_dAsset[500];
	int m_nAsset;
	TAssetReference* m_pCurrentAsset;
	TTrivialMemoryPool* m_pChainNext;
	int m_userData;
	bool m_initialized;
	TAllocationNode* m_pFreeList;
	void* m_pRawBlock;

	static TTrivialMemoryPool* s_dInstances[16];
	static unsigned int s_dBoundedMemory[16][2];
	static unsigned int s_nBoundedMemory;
	static bool s_measurePeak;
	static bool s_forceDelete;
	static bool s_dMeasureIsDouble[32];
	static unsigned int s_dMeasureBytes[32];
	static int s_iMaxMeasureSegment;
	void ValidateNode(TAllocationNode* node);
























































	static bool IsAllocationManaged(unsigned int address) // NONMATCHING: inlined in StdHeap delete operators, no standalone copy
	{
		if (s_forceDelete) return false;

		for (unsigned int i = 0; i < s_nBoundedMemory; ++i)
			if (address >= s_dBoundedMemory[i][0] && address < s_dBoundedMemory[i][1])
			{
				++s_dInstances[i]->m_overview.m_frees;
				return true;
			}

		return false;
	}

















};

class TArchiveMemoryPoolTrailingBlock : public TArchive
{
public:
	TArchiveMemoryPoolTrailingBlock();
	virtual ~TArchiveMemoryPoolTrailingBlock();
	void Init(TTrivialMemoryPool* pPool, int bytes);
	void* GetStartBuffer();
	void Done();


	virtual bool IsReading() { return true; } // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual TArchive& operator<<(bool& b);
	virtual TArchive& operator<<(int& v) { Read(v); return *this; } // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual TArchive& operator<<(unsigned int& v) { Read(v); return *this; } // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual TArchive& operator<<(char& v) { Read(v); return *this; } // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual TArchive& operator<<(unsigned char& v) { Read(v); return *this; } // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual TArchive& operator<<(short& v) { Read(v); return *this; } // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual TArchive& operator<<(unsigned short& v) { Read(v); return *this; } // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual TArchive& operator<<(float& v) { Read(v); return *this; } // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual TArchive& operator<<(double&) { return *this; } // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual TArchive& operator<<(char*&) { return *this; } // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual void Serialize(void* pBuffer, int len);

	virtual bool Tag(const char*) { return true; } // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual void LabelBegin(const char*) {} // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual void LabelEnd() {} // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual void Flush() {} // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual unsigned int Pos() { return m_pos; } // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual unsigned int Length() { return m_size; } // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
	virtual bool SeekPosition(int offset);
	virtual const char* GetName() { return "<memory pool streaming>"; }
	virtual int SizePush() { return 0; }
	virtual int SizePop() { return 0; }
	virtual void MarkPushLocation() {}
	virtual void MarkPopLocation() {}
	virtual void MarkSkip(bool) {}

private:
	template <class T> void Read(T& v)
	{
		MemCpy(&v, m_pSource, sizeof(v));
		m_pSource += sizeof(v);
		m_pPool->AdvanceTrailingBuffer(sizeof(v));
		m_pos += sizeof(v);
	}

	unsigned char* m_pSource;
	int m_pos;
	int m_size;
	TTrivialMemoryPool* m_pPool;
};

#endif
