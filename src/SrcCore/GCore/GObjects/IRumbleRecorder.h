#ifndef IRUMBLERECORDER_H
#define IRUMBLERECORDER_H
#include "IEntity.h"
#include "CommandManager.h"































class IRumbleRecorder : public IEntity
{
public:
	PROPERTY_RTTI(IRumbleRecorder, IEntity)
	static IInstance* GetSingleton();
	virtual bool PlayRumble(INPUT_STREAM stream, const char* pName, float time, float fadeUpTime, float fadeDownTime, bool bLoop, int rumbleSource, float range);
	virtual bool StopRumble(INPUT_STREAM stream, const char* pName);
	virtual bool Read(int index, float time, float timeToPlay, float& left, float& right);
	// Later slots and recording data not yet reconstructed.
};
#endif
