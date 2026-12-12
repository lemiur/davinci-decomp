#ifndef PS2_MESHDISTORTION_H
#define PS2_MESHDISTORTION_H

class PS2Surface;

namespace TPS2MeshDistortion
{
	extern PS2Surface* s_pFXTexture;
	void Init();
	void PreProcess();
	void PostProcess();
}

#endif
