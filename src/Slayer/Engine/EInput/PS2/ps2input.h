#ifndef PS2INPUT_H
#define PS2INPUT_H

#include "input.h"

extern void (*gInputCallBack)();
class TIF_Input_Implement : public TIF_Input
{
public:
	// TIF_Input_Implement
	TIF_Input_Implement() : m_ulPortCount(0), m_ulControllerState(0), m_ulLockCount(0)
	{
		gInputCallBack = 0;
	}
	virtual ~TIF_Input_Implement();
	virtual bool Init(void*);
	virtual void Update(int);
	virtual unsigned int GetDebugKeys(unsigned char**);
	virtual bool SetMotorSpeed(INPUT_DEVICE, unsigned char, float, float);
	virtual void GetControllerState(unsigned int*);
	virtual void HandleDeviceChanges();

private:
	unsigned int m_ulPortCount;
	unsigned int m_ulControllerState;
	unsigned int m_ulLockCount;
};

class TInputDeviceController : public TInputDevice
{
	friend class TIF_Input_Implement;
public:
	TInputDeviceController(unsigned char, unsigned int, TIF_Input_Implement*);
	virtual bool Poll();
	virtual void UpdateState(TInputFrame*);
	virtual TObjectState* GetObjectState(INPUT_OBJECT, unsigned int);
	virtual bool CanUnblock(TInputData&);
	bool EnableController();






	// IsEnabled
	virtual bool IsEnabled() { return enable; }

private:
	int m_portId;
	bool enable;
	int lastState;
	int m_controllerType;
	int m_isPressureSupported;
};

#endif
