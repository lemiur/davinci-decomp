#include "GameAPIRender.h"

























TSceneWeatherParticleSys::TSceneWeatherParticleSys() : m_numParticles(128)
{

}


TSceneWeatherParticleSys::~TSceneWeatherParticleSys()
{
}


void TSceneWeatherParticleSys::InitVolume()
{
	m_weatherVolume.m_height = m_weatherVolume.m_ceiling + m_weatherVolume.m_floor;
}


bool TSceneWeatherParticleSys::UpdateVolume(const TMatrix4& cameraMatrix, float elapsedTime)
{
	if (elapsedTime <= 0.0f)
	{
		return false;
	}




	// The volume follows the camera.
	m_weatherVolume.m_vPosLo.x = cameraMatrix.rl.x;
	m_weatherVolume.m_vPosLo.y = cameraMatrix.rl.y;
	m_weatherVolume.m_vPosLo.z = cameraMatrix.rl.z;

	m_weatherVolume.m_vPosHi = m_weatherVolume.m_vPosLo;

	m_weatherVolume.m_vPosLo.y -= m_weatherVolume.m_floor;
	m_weatherVolume.m_vPosHi.y += m_weatherVolume.m_ceiling;

	return true;
}
