// EGlobalTextureProperties.cpp -- defaults for texture imports
#include "EGlobalTextureProperties.h"


















































TTextureProperties::TTextureProperties()
{
	nMaterial = TEXTURE_MATERIAL_DEFAULT;
	bDXTCompress = false;
	rgbEnvMapBrightness.Set(0.2f, 0.2f, 0.2f);
	nSetOptions = 0;

}
