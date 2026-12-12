#include "IWallsplatTriggerBound.h"
#include "InstanceManager.h"

IMPLEMENT_INSTANCE(IWallsplatTriggerBound, "ITriggerBound")

IWallsplatTriggerBound::IWallsplatTriggerBound()
{
}

void IWallsplatTriggerBound::Event_WallSplat()
{
	ITriggerBound::Trigger();
}




void IWallsplatTriggerBound::Trigger() { }
