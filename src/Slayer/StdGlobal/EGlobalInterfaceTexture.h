#ifndef EGLOBALINTERFACETEXTURE_H
#define EGLOBALINTERFACETEXTURE_H

#include "EGlobalTextureProperties.h"
#include "StdDynArray.h"

class TImage;
class TFileName;
class TVector;
class TRGBA;
class TTextureVertexInfo;
























































































class TTextureInterface
{
public:
	TTextureInterface() : m_categorizeAsMesh(false), m_assignMemoryCategories(true) {}


	virtual ~TTextureInterface() {}
	virtual bool IsAsyncStreaming() const = 0;
	virtual void Cache_Loose_Asynchronous(const TFileName& name, void (*callback)(void*, int, int, void*), void* pCallbackData) = 0;
	virtual void Tick() = 0;
	virtual void* Cache(const TFileName& name, int* pGetWidth, int* pGetHeight, bool bLogErrors, bool ignoreResourceManager, bool useDefaultImageIfMissing) = 0;
	virtual void* ImageToTexture(TImage* pImage) = 0;
	virtual bool Uncache(void* texture) = 0;
	virtual bool Draw2D(const TVector& screenSpaceUL, const TVector& screenSpaceLR, void* texture, TRGBA color, bool setZBuffer, bool, float u1, float v1, float u2, float v2, bool addBlendMode) = 0;
	virtual bool Draw2D(const TTextureVertexInfo& aVertexInfo, void* texture, TRGBA color, bool setZBuffer, bool, bool addBlendMode, const TTextureVertexInfo* (*callback)(void*), void* pUserData, unsigned int numCallBackQuad) = 0;
	virtual bool Draw3D(const TVector& center, float width, float height, void* texture, TRGBA color, float u1, float v1, float u2, float v2) = 0;
	virtual TImage* AccessData(void* texture) = 0;
	virtual int GetCropWidth(void* texture) = 0;
	virtual TTextureMaterialType GetMaterialType(void* handle) = 0;
	virtual int GetFrameCount(void* handle) = 0;
	virtual void BorrowBumpMap(void*, void*) = 0;
	virtual void GetAllTextures(TArray<void*>& dOutput) = 0;

	bool m_categorizeAsMesh;
	bool m_assignMemoryCategories;
};

#endif
