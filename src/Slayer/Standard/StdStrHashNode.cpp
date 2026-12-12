#include "StdStringManage.h"
#include "StdSimple.h"
#include "stdMemory.h"
#include <new>

namespace StringsManager
{
TStrHashNode::TStrHashNode(const char* value, int length)
	: m_Next(0), m_RefCount(1), m_Length(length)
{
	MemCpy(m_Value, value, length + 1);
}

static void FreeRawMemoryForStrHashNode(TStrHashNode* s)
{
	IStandard->base.MemCat_SetStrings(true);
	delete[] reinterpret_cast<char*>(s);
	IStandard->base.MemCat_SetStrings(false);
}

static void* AllocateRawMemoryForStrHashNode(int length)
{
	IStandard->base.MemCat_SetStrings(true);
	void* rawMemory = new char[TStrHashNode::ComputeRawMemorySize(length)];
	IStandard->base.MemCat_SetStrings(false);
	return rawMemory;
}




























unsigned int TStrHashNode::ComputeRawMemorySize(int length) { return sizeof(TStrHashNode) + length; }




void DestroyStrHashNode(TStrHashNode** p)
{
	TStrHashNode* s = *p;
	*p = s->m_Next;
	s->m_Next = 0;

	FreeRawMemoryForStrHashNode(s);
}





























void CreateStrHashNode(TStrHashNode** p, const char* value, int length)
{
	TTrivialMemoryPool* pSave = IStandard->base.m_pMemoryPool; IStandard->base.m_pMemoryPool = 0;

	void* rawMemory = AllocateRawMemoryForStrHashNode(length);




	TStrHashNode* s = new (rawMemory) TStrHashNode(value, length);
	*p = s;

	IStandard->base.m_pMemoryPool = pSave;
}
}
