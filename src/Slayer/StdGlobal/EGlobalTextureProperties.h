#ifndef EGLOBALTEXTUREPROPERTIES_H
#define EGLOBALTEXTUREPROPERTIES_H
#include "StdColor.h"
enum TTextureMaterialType {};
const TTextureMaterialType TEXTURE_MATERIAL_DEFAULT = TTextureMaterialType(0);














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
