#ifndef INPUT_H
#define INPUT_H

#include "StdSimple.h"
#include "StdDynArray.h"
#include <eetypes.h>

#include "stdMemory.h"

// Device and object names inferred from their event layouts.
enum INPUT_DEVICE { INPUT_DEVICE_INVALID = -1, INPUT_DEVICE_KEYBOARD, INPUT_DEVICE_MOUSE, INPUT_DEVICE_CONTROLLER, INPUT_DEVICE_COUNT };
enum INPUT_OBJECT { INPUT_OBJECT_INVALID = -1, INPUT_OBJECT_KEY, INPUT_OBJECT_AXIS, INPUT_OBJECT_BUTTON, INPUT_OBJECT_POV, INPUT_OBJECT_COUNT };
enum { MAX_INPUT_FRAMES = 60, INPUT_AXES = 6, INPUT_BUTTONS = 26, JOY_CENTER = 127 };
enum { INPUT_VERSION = 0x10000, INVALID_DEVICE_ID = 0xff };

// A single port event stores one device view. The controller occupies 48 bytes.
struct TInputData
{
	union
	{
		struct tagCONTROLLER
		{
			unsigned char m_rJoyLX;
			unsigned char m_rJoyLY;
			unsigned char m_rJoyLZ;
			unsigned char m_rJoyRX;
			unsigned char m_rJoyRY;
			unsigned char m_rJoyRZ;
			unsigned char m_rgrButtons[INPUT_BUTTONS];
			unsigned char m_rPov[4][4];

			// GetButton
			float GetButton(int i) const { return (1.0f / 255.0f) * m_rgrButtons[i]; }
		} CONTROLLER;

		struct tagMOUSE
		{
			int lAxisX;
			int lAxisY;
			int lAxisZ;
			unsigned int ulButtons;
		} MOUSE;

		struct tagQword
		{
			u_long128 memInput[2];
		} RESETMEMORY;

		struct tagKEYBOARD
		{
			unsigned char m_rgcKeys[32];
		} KEYBOARD;
	};
	// MapFloat -- Pack a signed axis with neutral at JOY_CENTER.
	static unsigned char MapFloat(float value)
	{
		static const float half = JOY_CENTER;
		return half + value * half;
	}
	// SetButton -- Store normalized pressure as a byte.
	void SetButton(int index, float value) { CONTROLLER.m_rgrButtons[index] = 255.0f * value; }
	// ClearController -- Clear the event and center the analog axes.
	void ClearController()
	{
		MemSet(this, 0, sizeof(*this));
		CONTROLLER.m_rJoyLX = JOY_CENTER;
		CONTROLLER.m_rJoyLY = JOY_CENTER;
		CONTROLLER.m_rJoyLZ = JOY_CENTER;
		CONTROLLER.m_rJoyRX = JOY_CENTER;
		CONTROLLER.m_rJoyRY = JOY_CENTER;
		CONTROLLER.m_rJoyRZ = JOY_CENTER;
	}
};

class TInputFrame
{
public:
	TArray<TInputData> m_rgdEvents[INPUT_DEVICE_COUNT];
};

class TObjectState
{
public:
	int m_lOn;
	int m_lOff;
	float m_rValue;
	// TObjectState
	TObjectState() : m_lOn(0), m_lOff(0), m_rValue(0.0f) {}
	// Update -- Count consecutive active and inactive samples.
	void Update(float value)
	{
		if (value != 0.0f)
		{
			++m_lOn;
			m_lOff = 0;
		}
		else
		{
			m_lOn = 0;
			++m_lOff;
		}
		m_rValue = value;
	}
};

class TIF_Input;








// InputAxisValue -- Convert a packed axis back to the signed unit interval.
inline float InputAxisValue(unsigned char value)
{
	return 2.0f * ((1.0f / 254.0f) * value) - 1.0f;
}













































































































































































































class TInputDevice
{
	friend class TIF_Input;
protected:
	TIF_Input* m_lpInput;
	INPUT_DEVICE m_device;
	unsigned char m_bDevID;
	TInputData m_rgEvents[MAX_INPUT_FRAMES];
	int m_lEvents;
	TArray<TObjectState> m_dStates;
	bool m_fBlock;
	float m_fDeadZone;
	float m_fSaturationZone;

	void AdjustValueToZones(float& value);
	// ClearEvents
	void ClearEvents()
	{
		if (m_device == INPUT_DEVICE_CONTROLLER)
		{
			for (int i = 0; i < MAX_INPUT_FRAMES; ++i)
				m_rgEvents[i].ClearController();
		}
		else
			MemSet(m_rgEvents, 0, sizeof(m_rgEvents));
	}

public:
	TInputDevice(INPUT_DEVICE device, unsigned char bDevID, TIF_Input* lpInput);
	virtual ~TInputDevice();
	virtual bool Poll() = 0;
	virtual void Update();
	virtual void UpdateState(TInputFrame*) = 0;
	virtual TObjectState* GetObjectState(INPUT_OBJECT, unsigned int) = 0;
	virtual bool CanUnblock(TInputData&);


	void SetDeadZone(float value) { m_fDeadZone = value; }
	void SetSaturationZone(float value) { m_fSaturationZone = value; }














	// IsEnabled
	virtual bool IsEnabled() { return true; }




	// CanRumble
	virtual bool CanRumble() { return true; }
	virtual void PlayRumble() {}
};

class TIF_Input : public TIF_Standard
{
	friend class TInputDevice;
protected:
	int m_lFrames;
	int m_lQueued;
	TInputFrame m_rgFrames[MAX_INPUT_FRAMES];
	TArray<TInputDevice*> m_rgdlpDevices[INPUT_DEVICE_COUNT];
	void (*m_pCallback)(INPUT_DEVICE, unsigned char, bool);
	float m_motorScale;
	// GetPortCount
	unsigned char GetPortCount(INPUT_DEVICE device) const
	{
		if (device <= INPUT_DEVICE_INVALID || device >= INPUT_DEVICE_COUNT) return 0;
		return m_rgdlpDevices[device].Length();
	}
public:
	TIF_Input();
	virtual ~TIF_Input();
	virtual void Poll();
	virtual bool Init(void*);
	virtual void Update(int lMinFrames);
	virtual unsigned int GetInput(TInputFrame**);
	virtual unsigned int GetDebugKeys(unsigned char**);
	virtual bool SetMotorSpeed(INPUT_DEVICE, unsigned char, float, float);
	virtual unsigned char GetDeviceCount(INPUT_DEVICE);
	virtual void GetControllerChanges(unsigned int*, unsigned int*);
	virtual void GetControllerState(unsigned int*);
	virtual void SetDeviceChangeCallback(void (*)(INPUT_DEVICE, unsigned char, bool));
	virtual void BlockAllDevicesUntilRelease(INPUT_DEVICE);
	virtual void UnBlockAllDevices();
	virtual void ClearControllers();


	TInputDevice* GetDevice(INPUT_DEVICE device, unsigned char bDevID)
	{
		if (device <= INPUT_DEVICE_INVALID || device >= INPUT_DEVICE_COUNT)
			return 0;
		if (bDevID >= (unsigned int)m_rgdlpDevices[device].Length())
			return 0;
		return m_rgdlpDevices[device][bDevID];
	}

























	// HandleDeviceChanges
	virtual void HandleDeviceChanges() {}
};

TIF_Input* Input_ConstructInterface();
void InputSetCallback(void (*callback)());

#endif
