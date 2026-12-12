#include "RenderInterface.h"
#include "StdMathVector.h"

static unsigned char* vertex_data;
static int vertex_size;

enum { VERTEX_RAW = 0x20, VERTEX_TEMP = 0x40, VERTEX_EXTERNAL = 0x400, INDEX_TEMP = 0x10 };
// flags: -inline noauto
// Generate calls Size and both temporary buffers call Generate out of line.
static inline int AlignVertexData(int size)
{
	return (size + 15) & ~15;
}
















int TRDefVertex::Size(int nVertex, int nVector, int nColor, int nNormal, unsigned int flags, int rawSize)
{
	int size = sizeof(TRDefVertex);
	if (flags & VERTEX_RAW)
		return size + rawSize * nVertex;

	int stride = VertexStride(flags);

	if (!(flags & VERTEX_EXTERNAL))
		size += nVertex * stride;
	size = AlignVertexData(size);
	size += nVector * sizeof(TVector);
	size += nNormal * sizeof(TVector);
	size += nColor * sizeof(TRGBA);

	return size;
}
TRDefVertex* TRDefVertex::Generate(int nVertex, int nVector, int nColor, int nNormal, unsigned int flags, void* pUseMemory)
{
	int size = Size(nVertex, nVector, nColor, nNormal, flags, 0);
	int stride = VertexStride(flags);





	unsigned char* pBuffer = pUseMemory ? (unsigned char*)pUseMemory : new unsigned char[size];

	TRDefVertex* pDst = (TRDefVertex*)pBuffer;

	pDst->size = size;
	pDst->rawSize = 0;
	pDst->flags = flags;

	pDst->pExternalVectorSource = 0;
	pDst->pExternalColorSource = 0;
	pDst->pExternalVertexSource = 0;
	pDst->pExternalNormalSource = 0;

	pDst->nVertex = nVertex;
	pDst->nVector = nVector;
	pDst->nColor = nColor;
	pDst->nNormal = nNormal;

	pDst->offsetVertex = sizeof(TRDefVertex);
	pDst->offsetVector = pDst->offsetVertex + ((flags & VERTEX_EXTERNAL) ? 0 : nVertex * stride);
	pDst->offsetVector = AlignVertexData(pDst->offsetVector);
	pDst->offsetNormal = pDst->offsetVector + nVector * sizeof(TVector);
	pDst->offsetColor = pDst->offsetNormal + nNormal * sizeof(TVector);

	return pDst;
}
TRDefVertex* TRDefVertex::GenerateTemporary(int nVertex, int nVector, int nColor, int nNormal, unsigned int flags)
{
	int size = Size(nVertex, nVector, nColor, nNormal, flags, 0);
	if (size > vertex_size)
	{


		delete[] vertex_data;
		vertex_data = new unsigned char[size];
		vertex_size = size;
	}



	return Generate(nVertex, nVector, nColor, nNormal, flags | VERTEX_TEMP, vertex_data);
}
void TRDefVertex::FreeTempMemory()
{
	delete[] vertex_data;
	vertex_data = 0;
	vertex_size = 0;
}


static unsigned char* index_data;
static int index_size;

static inline int IndexSize(int nIndex, int nPolygon)
{
	int size = sizeof(TRDefIndex);
	size += nIndex * sizeof(unsigned short);
	size += nPolygon;
	return size;
}





























TRDefIndex* TRDefIndex::Generate(int nIndex, int nPolygon, unsigned int primitive, unsigned short flags, void* pUseMemory)
{
	int size = IndexSize(nIndex, nPolygon);




	
	unsigned char* pBuffer = pUseMemory ? (unsigned char*)pUseMemory : new unsigned char[size];

	TRDefIndex* pDst = (TRDefIndex*)pBuffer;

	pDst->hintVertexData = 0;

	pDst->primitive = primitive;
	pDst->size = size;
	pDst->flags = flags;

	pDst->nIndex = nIndex;
	pDst->nPolygon = nPolygon;

	pDst->offsetIndex = sizeof(TRDefIndex);
	pDst->offsetPolygon = pDst->offsetIndex + nIndex * sizeof(unsigned short);

	pDst->pExternalIndexSource = 0;

	return pDst;
}
TRDefIndex* TRDefIndex::GenerateTemporary(int nIndex, int nPolygon, unsigned int primitive, unsigned short flags)
{
	int size = IndexSize(nIndex, nPolygon);
	if (size > index_size)
	{


		delete[] index_data;
		index_data = new unsigned char[size];
		index_size = size;
	}


	return Generate(nIndex, nPolygon, primitive, flags | INDEX_TEMP, index_data);
}
void TRDefIndex::FreeTempMemory()
{
	delete[] index_data;
	index_data = 0;
	index_size = 0;
}
