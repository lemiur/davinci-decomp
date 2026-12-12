// ps2input.cpp -- controller polling, connection changes and vibration
#include "ps2input.h"

// libpad entry points
extern "C"
{
	int scePadInit(int);
	int scePadEnd();
	int scePadPortOpen(int, int, void*);
	int scePadGetState(int, int);
	int scePadGetReqState(int, int);
	int scePadRead(int, int, unsigned char*);
	int scePadSetActDirect(int, int, unsigned char*);
	int scePadSetActAlign(int, int, unsigned char*);
	int scePadSetMainMode(int, int, int, int);
	int scePadInfoMode(int, int, int, int);
	int scePadInfoPressMode(int, int);
	int scePadEnterPressMode(int, int);
	int scePrintf(const char*, ...);
}

enum { PAD_PORTS = 2, PAD_BUTTONS = 16, PRESSURE_BUTTONS = 12, PAD_ACTUATORS = 6 };
enum { PAD_DISCONNECTED = 0, PAD_FINDCTP1 = 2, PAD_STABLE = 6, PAD_BUSY = 2 };
enum { PAD_DIGITAL = 4, PAD_ANALOG = 7, PRESSURE_ENABLED = 2 };
enum { MAX_MODE_RETRIES = 30, MAX_MODE_POLLS = 50000 };

void (*gInputCallBack)();
static unsigned char padDmaBuf[PAD_PORTS][256] __attribute__((aligned(64)));
static unsigned char actuatorDirect[PAD_ACTUATORS];
static unsigned char gPressure_remap_table[14] = { 5, 7, 4, 6, 12, 13, 14, 15, 10, 11, 8, 9 };

static inline float PadAxis(int value)
{
	value -= 128;
	return value >= 0 ? value / 127.0f : value / 128.0f;
}















TIF_Input* Input_ConstructInterface()
{
	return new TIF_Input_Implement;
}








void InputSetCallback(void (*callback)(void)) { gInputCallBack = callback; }












TIF_Input_Implement::~TIF_Input_Implement()
{
	scePadEnd();





}



/*
bool TIF_Input_Implement::Init(void* lpvWindowHandle) // NONMATCHING: needs pointer array SetLength in StdDynArray.h
{









	scePadInit(0);









	m_rgdlpDevices[INPUT_CONTROLLER].SetLength(PAD_PORTS);





	for (int a = 0; a < PAD_PORTS; ++a)
	{
		m_rgdlpDevices[INPUT_CONTROLLER][a] = new TInputDeviceController(a, a, this);
	}





















	HandleDeviceChanges();


	unsigned char actuatorAlign[PAD_ACTUATORS];
	actuatorAlign[0] = 0;
	actuatorAlign[1] = 1;
	for (int i = 2; i < PAD_ACTUATORS; ++i)
		actuatorAlign[i] = 0xff;

	scePadSetActAlign(0, 0, actuatorAlign);
	scePadSetActAlign(1, 0, actuatorAlign);




	return TIF_Input::Init(lpvWindowHandle);
}
*/
void TIF_Input_Implement::HandleDeviceChanges()
{

































	for (int a = 0; a < PAD_PORTS; ++a)
	{
		TInputDeviceController* controller = static_cast<TInputDeviceController*>(m_rgdlpDevices[INPUT_CONTROLLER][a]);

		int result = scePadGetState(controller->m_portId, 0);

		if (controller->lastState != result)
		{
			controller->lastState = result;

			if (result == PAD_DISCONNECTED)
			{

				controller->enable = false;

				m_ulControllerState &= ~(controller->m_portId + 1);

				if (m_pCallback)
					m_pCallback(INPUT_CONTROLLER, a, false);

				controller->m_controllerType = -1;
				controller->m_isPressureSupported = 0;


			}
			else if (result == PAD_STABLE || result == PAD_FINDCTP1)
			{
				if (result == PAD_STABLE)
				{
					if (controller->EnableController())
					{
						controller->enable = true;
						m_ulControllerState |= controller->m_portId + 1;

						if (m_pCallback)
							m_pCallback(INPUT_CONTROLLER, a, true);
					}
					else

					{
						controller->lastState = PAD_DISCONNECTED;
					}
				}



				else
				{
					controller->enable = false;

					m_ulControllerState &= ~(controller->m_portId + 1);

					if (m_pCallback)
						m_pCallback(INPUT_CONTROLLER, a, false);


					controller->m_controllerType = -1;
					controller->m_isPressureSupported = 0;
				}
			}
		}
	}
}

bool TIF_Input_Implement::SetMotorSpeed(INPUT_DEVICE device, unsigned char bDevID, float rMotor1, float rMotor2) // NONMATCHING: actuatorDirect uses GP-relative addressing
{




	TInputDeviceController* lpController = static_cast<TInputDeviceController*>(GetDevice(device, bDevID));




	if (!lpController) return false;






	actuatorDirect[0] = actuatorDirect[1] = 0;


	if (m_motorScale < 0.5f)
	{

		actuatorDirect[0] = 0;
	}

	else
		if (rMotor1 < 0.2f)
			actuatorDirect[0] = 0;
		else
			actuatorDirect[0] = 1;



	float motor2Scale = rMotor2 * m_motorScale;
	if (motor2Scale < 0.0f)
		motor2Scale = 0.0f;
	if (motor2Scale > 1.0f)
		motor2Scale = 1.0f;
	actuatorDirect[1] = 255.0f * motor2Scale;

	scePadSetActDirect(lpController->m_portId, 0, actuatorDirect);

	return true;
}

void TIF_Input_Implement::GetControllerState(unsigned int* lpulState)
{




	HandleDeviceChanges();

	*lpulState = m_ulControllerState;
}

















unsigned int TIF_Input_Implement::GetDebugKeys(unsigned char**) { return 0; }
























void TIF_Input_Implement::Update(int lMinFrames)
{
	TIF_Input::Update(lMinFrames);
	HandleDeviceChanges();



}






/*
TInputDeviceController::TInputDeviceController(unsigned char bDevID, unsigned int ulPort, TIF_Input_Implement* lpInput) // NONMATCHING: needs SetLength in StdDynArray.hpp
	: TInputDevice(INPUT_CONTROLLER, bDevID, lpInput)
{
	m_fDeadZone = 0.2f;
	m_fSaturationZone = 0.85f;

	enable = false;

	m_portId = ulPort;

	lastState = -1;

	m_dStates.SetLength(INPUT_AXES + PAD_BUTTONS);

	scePadPortOpen(m_portId, 0, padDmaBuf[m_portId]);

	m_dStates[0].Update(0.0f);
	m_dStates[1].Update(0.0f);
	m_dStates[2].Update(0.0f);
	m_dStates[3].Update(0.0f);
	m_dStates[4].Update(0.0f);
	m_dStates[5].Update(0.0f);

	for (int i = INPUT_AXES; i < m_dStates.Length(); ++i)
	{
		m_dStates[i].Update(0.0f);
	}

	m_controllerType = -1;
	m_isPressureSupported = 0;

}
*/
void TInputDeviceController::UpdateState(TInputFrame* lpFrame)
{
	TInputData& ie = lpFrame->m_rgdEvents[m_device][m_bDevID];


	m_dStates[0].Update(InputAxisValue(ie.CONTROLLER.m_rJoyLX));
	m_dStates[1].Update(InputAxisValue(ie.CONTROLLER.m_rJoyLY));
	m_dStates[2].Update(InputAxisValue(ie.CONTROLLER.m_rJoyLZ));
	m_dStates[3].Update(InputAxisValue(ie.CONTROLLER.m_rJoyRX));
	m_dStates[4].Update(InputAxisValue(ie.CONTROLLER.m_rJoyRY));
	m_dStates[5].Update(InputAxisValue(ie.CONTROLLER.m_rJoyRZ));


	for (int i = INPUT_AXES; i < m_dStates.Length(); ++i)
	{
		m_dStates[i].Update(ie.CONTROLLER.GetButton(i - INPUT_AXES));
	}
}

TObjectState* TInputDeviceController::GetObjectState(INPUT_OBJECT object, unsigned int ulIdentifier)
{
	if (object <= INPUT_INVALID || object >= INPUT_OBJECT_COUNT)
		return 0;

	if (object == INPUT_AXIS)
	{

		return ulIdentifier >= INPUT_AXES ? 0 : &m_dStates[ulIdentifier];
	}
	else
	{

		return ulIdentifier >= PAD_BUTTONS ? 0 : &m_dStates[INPUT_AXES + ulIdentifier];
	}
}
































bool TInputDeviceController::CanUnblock(TInputData& data)
{
	for (int i = 0; i < INPUT_BUTTONS; ++i)
	{
		if (data.CONTROLLER.GetButton(i) > 0.0f)
			return false;
	}
	return true;
}








bool TInputDeviceController::Poll() // NONMATCHING: MapFloat half uses GP-relative loads and button registers differ
{

	int paddata;
	unsigned char rdata[32];

	TInputData* event = &m_rgEvents[m_lEvents++];
	event->ClearController();


	if (!enable) return false;

	if (scePadRead(m_portId, 0, rdata))
	{
		paddata = (rdata[2] | (rdata[3] << 8)) ^ 0xffff;


		for (int a = 0; a < 31; ++a)
		{
			event->SetButton(a, (paddata >> a) & 1); // QUIRK: also writes the first five POV bytes.
		}


		if (m_isPressureSupported == PRESSURE_ENABLED)
		{
			for (unsigned int i = 0; i < PRESSURE_BUTTONS; ++i)
			{
				if (rdata[i + 8])
				{
					float v = rdata[i + 8] / 255.0f;

					if (v > 0.1f)

						event->SetButton(gPressure_remap_table[i], v);
				}

			}
		}

		event->CONTROLLER.m_rJoyLX = TInputData::MapFloat(PadAxis(rdata[6]));
		event->CONTROLLER.m_rJoyLY = TInputData::MapFloat(-PadAxis(rdata[7]));
		event->CONTROLLER.m_rJoyLZ = TInputData::MapFloat(0.0f);
		event->CONTROLLER.m_rJoyRX = TInputData::MapFloat(PadAxis(rdata[4]));
		event->CONTROLLER.m_rJoyRY = TInputData::MapFloat(-PadAxis(rdata[5]));
		event->CONTROLLER.m_rJoyRZ = TInputData::MapFloat(PadAxis(rdata[4])); // QUIRK: RZ repeats RX.











		float adjusted;

		adjusted = InputAxisValue(event->CONTROLLER.m_rJoyLX);
		AdjustValueToZones(adjusted);
		event->CONTROLLER.m_rJoyLX = TInputData::MapFloat(adjusted);

		adjusted = InputAxisValue(event->CONTROLLER.m_rJoyLY);
		AdjustValueToZones(adjusted);
		event->CONTROLLER.m_rJoyLY = TInputData::MapFloat(adjusted);

		adjusted = InputAxisValue(event->CONTROLLER.m_rJoyLZ);
		AdjustValueToZones(adjusted);
		event->CONTROLLER.m_rJoyLZ = TInputData::MapFloat(adjusted);

		adjusted = InputAxisValue(event->CONTROLLER.m_rJoyRX);
		AdjustValueToZones(adjusted);
		event->CONTROLLER.m_rJoyRX = TInputData::MapFloat(adjusted);

		adjusted = InputAxisValue(event->CONTROLLER.m_rJoyRY);
		AdjustValueToZones(adjusted);
		event->CONTROLLER.m_rJoyRY = TInputData::MapFloat(adjusted);

		adjusted = InputAxisValue(event->CONTROLLER.m_rJoyRZ);
		AdjustValueToZones(adjusted);
		event->CONTROLLER.m_rJoyRZ = TInputData::MapFloat(adjusted);


	}

	return true;
}

bool TInputDeviceController::EnableController()
{
	enable = false;




	int state = scePadGetState(m_portId, 0);

	while (state != PAD_STABLE)
	{
		if (state == PAD_DISCONNECTED)
		{

			return false;
		}
		state = scePadGetState(m_portId, 0);
	}

	int bigcount = 0;




	while (bigcount < MAX_MODE_RETRIES)
	{
		scePadSetMainMode(m_portId, 0, 1, 3);

		int count = 0;
		while (count < MAX_MODE_POLLS && (state = scePadGetReqState(m_portId, 0)) == PAD_BUSY)
		{
			if (gInputCallBack) gInputCallBack();

			++count;
		}

		if (count < MAX_MODE_POLLS)
			break;







		++bigcount; // QUIRK: a failed request after timeout consumes a second retry below.
		if (state == 1)
		{

			++bigcount;
		}
		else
			break;


	}
	if (bigcount >= MAX_MODE_RETRIES)
	{

		return false;
	}

	enable = true;




	int id = scePadInfoMode(m_portId, 0, 1, 0);
	int supported = 0;

	if (id)
	{
		int id_extended = scePadInfoMode(m_portId, 0, 2, 0);

		if (id_extended > 0) id = id_extended;

		scePadInfoMode(m_portId, 0, 4, -1);



		if (id != PAD_DIGITAL && id != PAD_ANALOG)
		{

			scePrintf("Unsupported controller %d detected!, returning false.", id);
			return false;
		}

		if (id == PAD_DIGITAL) m_controllerType = 0;
		if (id == PAD_ANALOG) m_controllerType = 1;

		if (m_controllerType == 1)
		{

			supported = scePadInfoPressMode(m_portId, 0);

			if (supported == 1)
			{
				scePadEnterPressMode(m_portId, 0);
			}
		}



	}
	else
	{

		return false;
	}

	state = scePadGetState(m_portId, 0);

	while (state != PAD_STABLE)
	{
		if (state == PAD_DISCONNECTED)
		{

			return false;
		}
		state = scePadGetState(m_portId, 0);

		if (gInputCallBack) gInputCallBack();
	}

	if (supported) m_isPressureSupported = PRESSURE_ENABLED;



	return enable;
}
