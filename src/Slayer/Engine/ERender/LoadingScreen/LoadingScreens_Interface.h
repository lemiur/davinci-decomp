#ifndef LOADINGSCREENS_INTERFACE_H
#define LOADINGSCREENS_INTERFACE_H

class TIF_Render_Implement;

class TLoadingProcess
{
public:
	bool m_fDelete;
	float m_soundVolume;

	TLoadingProcess();






























	virtual ~TLoadingProcess() {}
	virtual void Init(bool initSimple) = 0;
	virtual void Cleanup() = 0;
	virtual bool Render(TIF_Render_Implement*, float, float) = 0;
	virtual void CriticalMemory() = 0;
	virtual void End() = 0;
};

#endif
