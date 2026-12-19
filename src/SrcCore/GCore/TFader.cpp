#include "TFader.h"
#include "ICinematicsManager.h"

TArray<TFader*> TFaderStack::s_dpFaders;
TArray<TFader*> TFaderStack::s_dpDelete;

// The fader classes that used to be defined here were stripped (see TFader.h).









































































void TFaderStack::Term()
{
	ClearAndDelete(s_dpFaders);
	ClearAndDelete(s_dpDelete);
}


























void TFaderStack::Tick(float rElapsed)
{

	if (static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->IsPaused())
		return;

	ClearAndDelete(s_dpDelete);

	if (s_dpFaders.Length())
	{
		// The Xbox build asserts s_dpFaders[0] here and pFader below.

		TFader* pFader = s_dpFaders[0];

		pFader->Tick(rElapsed);


		if (pFader->m_eState & 2)
		{
			s_dpDelete.Add(pFader);
			s_dpFaders.Remove(0);

			if (s_dpFaders.Length())
			{

				s_dpFaders[0]->Resume();
			}
		}
	}
}


void TFaderStack::Render()
{
	if (s_dpFaders.Length())
	{

		s_dpFaders[0]->Render();
	}
}
