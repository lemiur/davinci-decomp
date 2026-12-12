// flags: -inline auto,level=8,bottomup
#include "Std3DExport.h"
// Keep the array stream helpers out of line.
// Stand in for the vector-array stream instantiation from StdGlobalMaterial.cpp.
template TArchive& operator<< <TVector>(TArchive&, TArray<TVector>&);






































































































































































































































































void TGExpCamera::Serialize(TArchive& archive)
{
	archive << name;
	archive << dWorldTM;
	archive << dFOV;

	if (archive.version > 0xa0046)
	{
		archive << originalFPS;
	}
}


TArchive& operator<<(TArchive& archive, TGExpCamera& camera)
{
	camera.Serialize(archive);
	return archive;
}

void TGExpCamera::CreateCompactCameraData(TGExpCameraCompact& dst)
{



	int nFrames = dWorldTM.Length();


	dst.name = name;
	dst.dWorldRot.SetLength(nFrames);
	dst.dWorldTrans.SetLength(nFrames);

	for (int i = 0; i < nFrames; i++)
	{

		dst.dWorldRot[i] = MQuatFromMatrix3(reinterpret_cast<const TMatrix3&>(dWorldTM[i]));


		dst.dWorldTrans[i] = dWorldTM[i].rl;
	}


	bool mismatch = false;
	float target = dFOV[0];
	for (int i = 1; i < nFrames && !mismatch; i++)
	{
		mismatch = target != dFOV[i];
	}

	if (mismatch)
	{

		dst.dFOV.SetLength(nFrames);
		dst.dFOV = dFOV;
	}
	else
	{

		dst.dFOV.SetLength(1);
		dst.dFOV[0] = dFOV[0];
	}
}

void TGExpCameraCompact::Serialize(TArchive& archive)
{
	archive << name;
	archive << dWorldRot;
	archive << dWorldTrans;
	archive << dFOV;
}


TArchive& operator<<(TArchive& archive, TGExpCameraCompact& camera)
{
	camera.Serialize(archive);
	return archive;
}
