#ifndef EGLOBALTEXTUREPROPERTIES_H
#define EGLOBALTEXTUREPROPERTIES_H

enum TTextureMaterialType
{
	TEXTURE_MATERIAL_DEFAULT = 0
};

class TRGB
{
public:
	float r;
	float g;
	float b;

	TRGB() : r(1.0f), g(1.0f), b(1.0f) {}
	void Set(float red, float green, float blue) { r = red; g = green; b = blue; }
};

class TTextureProperties
{
public:
	TTextureMaterialType nMaterial;
	bool bDXTCompress;
	TRGB rgbEnvMapBrightness;
	unsigned int nSetOptions;

	TTextureProperties();
};

#endif
