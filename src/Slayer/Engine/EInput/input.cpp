#include "input.h"

/* TIF_Input::TIF_Input() // NONMATCHING: needs TIF_Standard(int, const char*, unsigned int, int) in StdFileName.h
	: TIF_Standard(0x10000, "Input interface", 0, sizeof(TIF_Input)),
	  m_lFrames(0), m_lQueued(0), m_pCallback(0)

{

	MemSet(m_rgFrames, 0, sizeof(m_rgFrames));
} */

TIF_Input::~TIF_Input()
{
	for (int i = 0; i < INPUT_DEVICE_COUNT; ++i)
	{
		ClearAndDelete(m_rgdlpDevices[i]);
	}
}
/*
bool TIF_Input::Init(void*) // NONMATCHING: needs SetLength in StdDynArray.hpp
{



	for (int i = 0; i < INPUT_DEVICE_COUNT; ++i)
	{
		unsigned char count = GetDeviceSlots(i);

		if (count)
		{
			for (int j = 0; j < MAX_INPUT_FRAMES; ++j)
				m_rgFrames[j].m_rgdEvents[i].SetLength(count);
		}
	}
	return true;
}
*/
void TIF_Input::BlockAllDevicesUntilRelease(INPUT_DEVICE)
{
	for (int i = 0; i < INPUT_DEVICE_COUNT; ++i)
	{
		for (int j = 0; j < m_rgdlpDevices[i].Length(); ++j)
		{
			if (m_rgdlpDevices[i][j])
				m_rgdlpDevices[i][j]->m_fBlock = true;
		}
	}

	for (int q = 0; q < m_lFrames; ++q)
	{
		for (int r = 0; r < INPUT_DEVICE_COUNT; ++r)
		{
			if (r == INPUT_CONTROLLER)
			{
				TArray<TInputData>& events = m_rgFrames[q].m_rgdEvents[r];
				for (int i = 0; i < events.Length(); ++i)
					events[i].ClearController();
			}
			else
			{
				MemSet(m_rgFrames[q].m_rgdEvents[r].pData, 0, m_rgFrames[q].m_rgdEvents[r].Length() * sizeof(TInputData));
			}
		}
	}

}

void TIF_Input::UnBlockAllDevices()
{
	for (int i = 0; i < INPUT_DEVICE_COUNT; ++i)
	{
		for (int j = 0; j < m_rgdlpDevices[i].Length(); ++j)
		{
			if (m_rgdlpDevices[i][j])
				m_rgdlpDevices[i][j]->m_fBlock = false;
		}
	}
}

void TIF_Input::ClearControllers()
{
	for (int i = 0; i < INPUT_DEVICE_COUNT; ++i)
	{
		for (int j = 0; j < m_rgdlpDevices[i].Length(); ++j)
		{
			if (i == INPUT_CONTROLLER)
			{
				for (int k = 0; k < MAX_INPUT_FRAMES; ++k)
					m_rgFrames[k].m_rgdEvents[i][j].ClearController();
			}
		}
	}
}

void TIF_Input::Update(int lMinFrames)
{
	if (lMinFrames < 1)
		lMinFrames = 1;
	if (lMinFrames > MAX_INPUT_FRAMES)
		lMinFrames = MAX_INPUT_FRAMES;


	while (m_lQueued < lMinFrames)
		Poll();


	for (int i = 0; i < INPUT_DEVICE_COUNT; ++i)
	{
		for (int j = 0; j < m_rgdlpDevices[i].Length(); ++j)
		{
			if (m_rgdlpDevices[i][j])
			{
				m_rgdlpDevices[i][j]->Update();
				m_rgdlpDevices[i][j]->UpdateState(m_rgFrames);
			}
			else
			{
				if (i == INPUT_CONTROLLER)
				{
					for (int k = 0; k < m_lQueued; ++k)
						m_rgFrames[k].m_rgdEvents[i][j].ClearController();
				}
				else
				{
					for (int k = 0; k < m_lQueued; ++k)
						MemSet(&m_rgFrames[k].m_rgdEvents[i][j], 0, sizeof(TInputData));
				}
			}
		}
	}

	m_lFrames = m_lQueued;
	m_lQueued = 0;
}


unsigned int TIF_Input::GetInput(TInputFrame** lplpFrame)
{
	*lplpFrame = m_rgFrames;
	return m_lFrames;
}


unsigned char TIF_Input::GetDeviceCount(INPUT_DEVICE device)
{
	unsigned char bCount = 0;

	for (int i = 0; i < m_rgdlpDevices[device].Length(); ++i)
	{
		if (m_rgdlpDevices[device][i])
			++bCount;
	}

	return bCount;
}




unsigned int TIF_Input::GetDebugKeys(unsigned char**) { return 0; }




bool TIF_Input::SetMotorSpeed(INPUT_DEVICE, unsigned char, float, float) { return false; }

void TIF_Input::Poll()
{
	if (m_lQueued < MAX_INPUT_FRAMES)
	{

		for (int i = 0; i < INPUT_DEVICE_COUNT; ++i)
		{
			for (int j = 0; j < m_rgdlpDevices[i].Length(); ++j)
			{
				if (m_rgdlpDevices[i][j])
					m_rgdlpDevices[i][j]->Poll();
			}
		}

		++m_lQueued;
	}
}



void TIF_Input::GetControllerChanges(unsigned int*, unsigned int*) {  }



void TIF_Input::GetControllerState(unsigned int*) {  }




void TIF_Input::SetDeviceChangeCallback(void (*pCallback)(INPUT_DEVICE, unsigned char, bool)) { m_pCallback = pCallback; }






TInputDevice::TInputDevice(INPUT_DEVICE device, unsigned char bDevID, TIF_Input* lpInput)
	: m_lpInput(lpInput),
	  m_device(device),
	  m_bDevID(bDevID),
	  m_lEvents(0),
	  m_fDeadZone(0.0f),
	  m_fSaturationZone(1.0f)

{
	ClearEvents();
	MemSet(m_rgEvents, 0, sizeof(m_rgEvents)); // QUIRK: the second clear overwrites the centered axes.
}

TInputDevice::~TInputDevice()
{
}

























bool TInputDevice::CanUnblock(TInputData&) { return true; }

void TInputDevice::Update() // NONMATCHING: event assignment emits quadword copies instead of a byte loop
{

	int lEvent = 0;

	if (m_fBlock)
	{
		while (lEvent < m_lEvents)
		{
			if (CanUnblock(m_rgEvents[lEvent]))
			{
				m_lpInput->m_rgFrames[lEvent].m_rgdEvents[m_device][m_bDevID] = m_rgEvents[lEvent];

				m_fBlock = false;
				break;
			}

			if (m_device == INPUT_CONTROLLER)
			{
				m_lpInput->m_rgFrames[lEvent].m_rgdEvents[m_device][m_bDevID].ClearController();
			}
			else
			{





				TInputData* input = &m_lpInput->m_rgFrames[lEvent].m_rgdEvents[m_device][m_bDevID];
				for (unsigned int j = 0; j < 2; ++j)
				{
					input->RESETMEMORY.memInput[j] = 0;
				}


			}
			++lEvent;
		}
	}

	while (lEvent < m_lEvents && lEvent < MAX_INPUT_FRAMES)
	{





		TInputData* input = &m_lpInput->m_rgFrames[lEvent].m_rgdEvents[m_device][m_bDevID];
		for (unsigned int j = 0; j < 2; ++j)
		{
			input->RESETMEMORY.memInput[j] = m_rgEvents[lEvent].RESETMEMORY.memInput[j];
		}


		++lEvent;
	}



	while (lEvent < m_lpInput->m_lQueued && lEvent < MAX_INPUT_FRAMES)
	{
		if (m_device == INPUT_CONTROLLER)
		{
			m_lpInput->m_rgFrames[lEvent].m_rgdEvents[m_device][m_bDevID].ClearController();
		}
		else
		{





			TInputData* input = &m_lpInput->m_rgFrames[lEvent].m_rgdEvents[m_device][m_bDevID];
			for (unsigned int j = 0; j < 2; ++j)
			{
				input->RESETMEMORY.memInput[j] = 0;
			}


		}
		++lEvent;
	}

	m_lEvents = 0;
}

void TInputDevice::AdjustValueToZones(float& value)
{
	float sign;

	if (value < 0.0f)
	{
		sign = -1.0f;
		value = -value;
	}
	else
		sign = 1.0f;


	if (value <= m_fDeadZone)
	{
		value = 0.0f;

	} else if (value <= m_fSaturationZone)
	{

		value = (value - m_fDeadZone) / (m_fSaturationZone - m_fDeadZone);
	}
	else
	{
		value = 1.0f;
	}


	value *= sign;
}
