#ifndef LEGACY_DATA_H
#define LEGACY_DATA_H

#include "stdMemory.h"
#include "StdColor.h"
#include "StdMathVector.h"
class TRenderingEffectData
{
public:
	void* crystalGlowTexture;
	TVector2 crystalUVScale;
	TVector2 crystalUVBias;
};

class TOldMaterialAttributes
{
public:
	char m_materialName[32];
	void* m_texture;
	void* m_secondaryTexture;
	unsigned int m_flags;
	signed char m_combine;
	unsigned char m_unlit;
	unsigned char m_noDepthWrite;
	signed char m_depthCompare;
	float m_mixAmount;
	float m_ambientAmnt;
	TRGB m_ambientColor;
	float m_diffuseAmnt;
	TRGB m_diffuseColor;
	float m_specularAmnt;
	TRGB m_specularColor;
	float m_specularExponent;
	float m_selfIllumAmnt;
	float m_opacityAmnt;
	float m_bumpAmnt;
	float m_reflectionAmnt;
	float m_alphaCutoff;
	TVector2 m_uvScale;
	TVector2 m_uvBias;
	TVector2 m_uvVelocity;
	float m_silhouetteAngle1;
	float m_silhouetteAngle2;
	unsigned char m_hasGlossMap;
	unsigned char m_hasBumpMap;
	unsigned char m_applyCrystalGlow;
	void* m_crystalGlowTexture;
	unsigned char m_dirty;
	void* m_materialCache;
	bool m_bEnableLightBloom;
	TOldMaterialAttributes();
	const char* GetName() const;
	void* GetTexture() const;
	void* GetSecondaryTextureMipmap() const;
	signed char GetCombine() const;
	unsigned char GetDepthWrite() const;
	signed char GetDepthCompare() const;
	float GetDiffuse() const;
	float GetSpecularAmnt() const;
	float GetBumpAmnt() const;
	float GetReflectionAmnt() const;
	const TVector2& GetUVScale() const;
	const TVector2& GetUVBias() const;
	unsigned char GetApplyCrystalGlow() const;
	void* GetCrystalGlowTexture() const;
	bool GetLightBloom() const;
};

class TNewMaterialAttributes
{
public:
	char name[32];
	TRGB ambient;
	float diffuse;
	float specular;
	float rim;
	float environment;
	float shininess;
	float alphaCutoff;
	signed char combine;
	bool unlit;
	bool twoSided;
	TVector2 uvVelocity;
	TVector2 uvBias;
	signed char depthCompare;
	bool depthWrite;
	signed char textureClamp;
	bool wireframe;
	unsigned char dirty;
	void* texture;
	void* secondaryTextureMipmap;
	void* cachedMaterial;
	void* driverInfo;
	unsigned int effect;
	TRenderingEffectData effectData;
	bool m_bEnableLightBloom;

	TNewMaterialAttributes();
	char* GetName();
	void SetAlphaCutoff(float newAlphaCutoff);
	float GetAlphaCutoff() const;
	void SetAmbient(const TRGB& newAmbient);
	TRGB GetAmbient() const;
	void SetDiffuse(float newDiffuse);
	float GetDiffuse() const;
	void SetSpecular(float newSpecular);
	float GetSpecular() const;
	void SetRim(float newRim);
	float GetRim() const;
	void SetEnvironment(float newEnvironment);
	float GetEnvironment() const;
	void SetShininess(float newShininess);
	float GetShininess() const;
	void SetTexture(void* newTexture);
	void SetCombine(signed char newCombine);
	signed char GetCombine() const;
	void SetUnlit(bool newUnlit);
	bool GetUnlit() const;
	void SetTwoSided(bool newTwoSided);
	bool GetTwoSided();
	void SetUVVelocity(const TVector2& newUVVelocity);
	const TVector2& GetUVVelocity() const;
	void SetUVBias(const TVector2& newUVBias);
	TVector2 GetUVBias() const;
	void SetDepthCompare(signed char newDepthCompare);
	signed char GetDepthCompare() const;
	void SetDepthWrite(bool newDepthWrite);
	bool GetDepthWrite() const;
	void SetTextureClamp(signed char newTextureClamp);
	signed char GetTextureClamp();
	void SetWireframe(bool newWireframe);
	bool GetWireframe() const;
	void SetRenderingEffect(unsigned int newEffect);
	unsigned int GetRenderingEffect() const;
	void SetRenderingEffectData(const TRenderingEffectData* newData);
	void SetSecondaryTextureMipmap(void* newTextureMipmap);
	bool GetLightBloom() const;
	void SetLightBloom(bool lightBloom);
};


class TRDefMaterial;
class TMMaterialShadowData;
#include "StdString.h"
#include "StdDynArray.h"
#include "EMClasses.h"
class TMNewRenderableMaterial
{
public:
	TString textureMapName;
	int lightmapIndex;
	TRDefMaterial* pOverrideMaterial;
	TArray<TMGroup*> dGroupList;
	TMeshVertexGroup vertexGroup;
	TMMaterialShadowData* pShadowData;
	unsigned char tmpIsACopy;
	TNewMaterialAttributes defaultAttributes;
	TMNewRenderableMaterial();
};
class TMOldRenderableMaterial : public TOldMaterialAttributes
{
public:
	TString textureMapName;
	unsigned char multitexture;
	unsigned char reverseTextureOrder;
	TColor referenceColor;
	TRDefMaterial* pOverrideMaterial;
	int lightmapIndex;
	TArray<TMGroup*> dGroupList;
	TMeshVertexGroup vertexGroup;
	~TMOldRenderableMaterial() { ClearAndDelete(dGroupList); delete pOverrideMaterial; }
	TMOldRenderableMaterial();
};
#include "Std3DGeneric.h"
class TMMeshFrame_Legacy
{
public:
	float time;
	TArray<TCompVector> dVectors;
	TBoundBox range;

	void SetVectors(TArray<TVector>& vects, float t)
	{
		range.Reset();
		range.Add(vects.Data(), vects.Length());
		dVectors.SetLength(vects.Length(), TCompVector());
		for (int i = 0; i < dVectors.Length(); i++)
			dVectors[i].Set(vects[i], range);
		time = t;
	}
};
class TMBone_Legacy
{
public:
	TString name;
	TMatrix4 baseTMInv;
	TArray<unsigned short> dChildIndices;
};
inline TArchive& operator<<(TArchive& archive, TMBone_Legacy*& V)
{
	if (archive.IsReading())
		V = new TMBone_Legacy;
	archive << V->name;
	archive << V->baseTMInv;
	archive << V->dChildIndices;
	return archive;
}
































































































































































































































































































































































































































































































































































































































































inline TOldMaterialAttributes::TOldMaterialAttributes() { MemSet(m_materialName, 0, sizeof(m_materialName)); m_texture = 0; m_secondaryTexture = 0; m_flags = 0; m_noDepthWrite = 0; m_depthCompare = 0; m_combine = 0; m_unlit = 0; m_ambientAmnt = 0.0f; m_diffuseAmnt = 1.0f; m_specularAmnt = 0.0f; m_specularExponent = 0.0f; m_alphaCutoff = 0.0f; m_selfIllumAmnt = 0.0f; m_opacityAmnt = 0.0f; m_bumpAmnt = 0.0f; m_reflectionAmnt = 0.0f; m_uvScale.Set(1.0f, 1.0f); m_uvBias.Set(0.0f, 0.0f); m_uvVelocity.Set(0.0f, 0.0f); m_silhouetteAngle1 = 0.0f; m_silhouetteAngle2 = 0.0f; m_hasGlossMap = 0; m_applyCrystalGlow = 0; m_dirty = 1; m_materialCache = 0; m_bEnableLightBloom = 0; }
inline const char* TOldMaterialAttributes::GetName() const { return m_materialName; }



inline void* TOldMaterialAttributes::GetTexture() const { return m_texture; }


inline void* TOldMaterialAttributes::GetSecondaryTextureMipmap() const { return m_secondaryTexture; }








inline signed char TOldMaterialAttributes::GetCombine() const { return m_combine; }





inline unsigned char TOldMaterialAttributes::GetDepthWrite() const { return !m_noDepthWrite; }


inline signed char TOldMaterialAttributes::GetDepthCompare() const { return m_depthCompare; }











inline float TOldMaterialAttributes::GetDiffuse() const { return m_diffuseAmnt; }





inline float TOldMaterialAttributes::GetSpecularAmnt() const { return m_specularAmnt; }














inline float TOldMaterialAttributes::GetBumpAmnt() const { return m_bumpAmnt; }


inline float TOldMaterialAttributes::GetReflectionAmnt() const { return m_reflectionAmnt; }










inline const TVector2& TOldMaterialAttributes::GetUVScale() const { return m_uvScale; }


inline const TVector2& TOldMaterialAttributes::GetUVBias() const { return m_uvBias; }

















inline unsigned char TOldMaterialAttributes::GetApplyCrystalGlow() const { return m_applyCrystalGlow; }


inline void* TOldMaterialAttributes::GetCrystalGlowTexture() const { return m_crystalGlowTexture; }






inline bool TOldMaterialAttributes::GetLightBloom() const { return m_bEnableLightBloom; }




























































inline TNewMaterialAttributes::TNewMaterialAttributes()
{
	MemSet(name, 0, sizeof(name));

	ambient = TRGB(0.0f, 0.0f, 0.0f);

	diffuse = 1.0f;
	specular = 0.0f;
	rim = 0.0f;

	environment = 0.0f;

	shininess = 64.0f;
	alphaCutoff = 0.01f;

	combine = 0;
	unlit = 0;
	twoSided = 0;

	uvVelocity.Set(0.0f, 0.0f);
	uvBias.Set(0.0f, 0.0f);


	depthCompare = 0;
	depthWrite = 1;
	textureClamp = 1;
	wireframe = 0;


	dirty = 1;
	texture = 0;

	driverInfo = 0;
	cachedMaterial = 0;




	effect = 0;

	secondaryTextureMipmap = 0;


	m_bEnableLightBloom = 0;
}























inline char* TNewMaterialAttributes::GetName() { return name; }

















inline void TNewMaterialAttributes::SetAlphaCutoff(float newAlphaCutoff) { alphaCutoff = newAlphaCutoff; }
inline float TNewMaterialAttributes::GetAlphaCutoff() const { return alphaCutoff; }



inline void TNewMaterialAttributes::SetAmbient(const TRGB& newAmbient)
{
	if (ambient != newAmbient)
	{
		ambient = newAmbient;
		dirty = true;
	}
}

inline TRGB TNewMaterialAttributes::GetAmbient() const { return ambient; }


inline void TNewMaterialAttributes::SetDiffuse(float newDiffuse)
{
	if (newDiffuse < 0.0f)
		newDiffuse = 0.0f;

	if (diffuse == newDiffuse)
		return;
	diffuse = newDiffuse;
	dirty = true;

}

inline float TNewMaterialAttributes::GetDiffuse() const { return diffuse; }


inline void TNewMaterialAttributes::SetSpecular(float newSpecular)
{
	if (newSpecular < 0.0f)
		newSpecular = 0.0f;

	if (specular == newSpecular)
		return;
	specular = newSpecular;
	dirty = true;

}

inline float TNewMaterialAttributes::GetSpecular() const { return specular; }


inline void TNewMaterialAttributes::SetRim(float newRim)
{
	if (newRim < 0.0f)
		newRim = 0.0f;

	if (rim == newRim)
		return;
	rim = newRim;
	dirty = true;

}

inline float TNewMaterialAttributes::GetRim() const { return rim; }


inline void TNewMaterialAttributes::SetEnvironment(float newEnvironment)
{
	if (newEnvironment < 0.0f)
		newEnvironment = 0.0f;

	if (environment == newEnvironment)
		return;
	environment = newEnvironment;
	dirty = true;

}

inline float TNewMaterialAttributes::GetEnvironment() const { return environment; }


inline void TNewMaterialAttributes::SetShininess(float newShininess)
{
	if (shininess == newShininess)
		return;
	shininess = newShininess;
	dirty = true;

}

inline float TNewMaterialAttributes::GetShininess() const { return shininess; }


inline void TNewMaterialAttributes::SetTexture(void* newTexture) { texture = newTexture; dirty = true; }



inline void TNewMaterialAttributes::SetCombine(signed char newCombine)
{
	if (combine == newCombine)
		return;
	combine = newCombine;
	dirty = true;

}

inline signed char TNewMaterialAttributes::GetCombine() const { return combine; }



inline void TNewMaterialAttributes::SetUnlit(bool newUnlit) { unlit = newUnlit; dirty = true; }
inline bool TNewMaterialAttributes::GetUnlit() const { return unlit; }

inline void TNewMaterialAttributes::SetTwoSided(bool newTwoSided) { twoSided = newTwoSided; dirty = true; }
inline bool TNewMaterialAttributes::GetTwoSided() { return twoSided; }

inline void TNewMaterialAttributes::SetUVVelocity(const TVector2& newUVVelocity) { uvVelocity = newUVVelocity; dirty = true; }
inline const TVector2& TNewMaterialAttributes::GetUVVelocity() const { return uvVelocity; }

inline void TNewMaterialAttributes::SetUVBias(const TVector2& newUVBias)
{
	uvBias = newUVBias;
	dirty = true;
}

inline TVector2 TNewMaterialAttributes::GetUVBias() const { return uvBias; }








inline void TNewMaterialAttributes::SetDepthCompare(signed char newDepthCompare)
{
	depthCompare = newDepthCompare;
	dirty = true;
}

inline signed char TNewMaterialAttributes::GetDepthCompare() const { return depthCompare; }



inline void TNewMaterialAttributes::SetDepthWrite(bool newDepthWrite)
{
	depthWrite = newDepthWrite;
	dirty = true;
}

inline bool TNewMaterialAttributes::GetDepthWrite() const { return depthWrite; }



inline void TNewMaterialAttributes::SetTextureClamp(signed char newTextureClamp)
{
	textureClamp = newTextureClamp;
	dirty = true;
}

inline signed char TNewMaterialAttributes::GetTextureClamp() { return textureClamp; }




inline void TNewMaterialAttributes::SetWireframe(bool newWireframe)
{
	if (wireframe == newWireframe)
		return;
	wireframe = newWireframe;
	dirty = true;

}

inline bool TNewMaterialAttributes::GetWireframe() const { return wireframe; }


inline void TNewMaterialAttributes::SetRenderingEffect(unsigned int newEffect) { effect = newEffect; dirty = true; }

inline unsigned int TNewMaterialAttributes::GetRenderingEffect() const { return effect; }


inline void TNewMaterialAttributes::SetRenderingEffectData(const TRenderingEffectData* newData)
{
	MemCpy(&effectData, newData, sizeof(effectData));
	dirty = true;
}







inline void TNewMaterialAttributes::SetSecondaryTextureMipmap(void* newTextureMipmap)
{
	secondaryTextureMipmap = newTextureMipmap;
	dirty = true;
}



inline bool TNewMaterialAttributes::GetLightBloom() const { return m_bEnableLightBloom; }
inline void TNewMaterialAttributes::SetLightBloom(bool lightBloom) { m_bEnableLightBloom = lightBloom; }































inline TMNewRenderableMaterial::TMNewRenderableMaterial()
{
	lightmapIndex = -1;
	pOverrideMaterial = 0;
	tmpIsACopy = 0;

	pShadowData = 0;
}

















































inline TMOldRenderableMaterial::TMOldRenderableMaterial()
{
	referenceColor.Set(255, 255, 255, 255);
	reverseTextureOrder = 0; multitexture = 0;
	pOverrideMaterial = 0;
	lightmapIndex = -1;
}


































































































































TArchive& operator<<(TArchive& archive, TMGroup& V);
inline TArchive& operator<<(TArchive& archive, TMGroup*& V)
{
	if (archive.IsReading())
		V = new TMGroup;
	archive << *V;
	return archive;
}
TArchive& operator<<(TArchive& archive, TMeshVertexGroup& V);
TArchive& operator<<(TArchive& archive, TMOldRenderableMaterial& V)
{
	if (archive.version < 0x48005)
	{
		TString str;
		archive << str;
		StrCpy(V.m_materialName, *str);
	}
	else
		archive.Serialize(V.m_materialName, 32);

	V.m_unlit = StrNICmp(V.m_materialName, "Unlit", 5) == 0;

	archive << V.m_flags;
	archive << (unsigned char&)V.m_combine;
	archive << V.m_noDepthWrite;
	archive << V.m_mixAmount;

	archive << V.m_ambientAmnt;
	archive << V.m_ambientColor;
	archive << V.m_diffuseAmnt;
	archive << V.m_diffuseColor;
	archive << V.m_specularAmnt;
	archive << V.m_specularColor;
	archive << V.m_specularExponent;
	archive << V.m_selfIllumAmnt;
	archive << V.m_opacityAmnt;
	archive << V.m_bumpAmnt;
	archive << V.m_reflectionAmnt;

	archive << V.textureMapName;

	if (archive.IsReading())
		V.textureMapName.ReplaceCharacter(':', '\\');

	if (archive.version < 0x90001)
	{
		TArray<TMGroup*> dDynamicGroup;
		archive << dDynamicGroup;
		ClearAndDelete(dDynamicGroup);
	}
	archive << V.dGroupList;
	if (archive.version >= 0x90002)
		archive << V.vertexGroup;

	if (archive.IsReading())
	{
		if (V.m_diffuseAmnt == -1.0f)
			V.m_diffuseAmnt = 1.0f;
	}

	if (archive.version >= 0x52025)
	{
		bool secondaryMaterial = V.pOverrideMaterial != 0;
		archive << secondaryMaterial;
		if (secondaryMaterial)
		{
			int size = 36;
			archive << size;

			archive << V.lightmapIndex;
			if (archive.IsReading())
				V.pOverrideMaterial = new TRDefMaterial;
			archive.Serialize(V.pOverrideMaterial, size);
		}
	}

	V.m_diffuseColor = TRGB(1.0f, 1.0f, 1.0f);
	V.m_mixAmount = 0.0f;

	V.m_hasGlossMap = 0;

	return archive;
}
#include "EMClasses_Serialization.h"
TArchive& operator<<(TArchive& archive, TMNewRenderableMaterial& V)
{
	TNewMaterialAttributes& attrs = V.defaultAttributes;



	archive << attrs;


	archive << V.textureMapName;
	if (archive.IsReading())
		V.textureMapName.ReplaceCharacter(':', '\\');
	if (archive.version < 0x90001)
	{
		TArray<TMGroup*> dDynamicGroup;
		archive << dDynamicGroup;
		ClearAndDelete(dDynamicGroup);
	}
	archive << V.dGroupList;
	if (archive.version >= 0x90002)
		archive << V.vertexGroup;

	if (archive.version >= 0x52025)
	{
		bool secondaryMaterial = V.pOverrideMaterial != 0;
		archive << secondaryMaterial;
		if (secondaryMaterial)
		{
			int size = 36;
			archive << size;

			archive << V.lightmapIndex;
			if (archive.IsReading())
				V.pOverrideMaterial = new TRDefMaterial;
			archive.Serialize(V.pOverrideMaterial, size);
		}
	}

	return archive;
}
#endif
