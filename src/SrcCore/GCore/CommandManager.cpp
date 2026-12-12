#include "CommandManager.h"
#include "bindstrings.h"
#include "InstanceManager.h"



















































IMPLEMENT_SINGLETON(TCommandManager, IObject)

TCommandManager::TCommandManager()
	: m_lastRumbleState(false),
	  m_ulFrame(0),
	  m_ulInputFrames(0),
	  m_ulInputFramesUsed(0),
	  m_rgFrames(0),
	  m_rRepeatDelay(500.0f),
	  m_rRepeatRate(125.0f),
	  m_lastGameSpeed(-1.0f)
{

	managerFlags |= MANAGER_SINGLETON;
	MemSet(m_InputStream, 0, sizeof(m_InputStream));
}


TCommandManager::~TCommandManager()
{
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		delete m_InputStream[i];
		m_InputStream[i] = 0;
	}
}


void TCommandManager::Tick()
{


	TickRumble();

	if (m_ulInputFramesUsed < m_ulInputFrames)
	{
		UpdateBufferedCommands();
		++m_ulInputFramesUsed;
	}
}


// void TCommandManager::Update() // NONMATCHING: needs TEInterface::pInput in EEngine.h
// {


// 	m_ulInputFramesUsed = 0;
// 	m_ulInputFrames = g_pGInterface->pInput->GetInput(&m_rgFrames);


// 	UpdateCommands();
// }
































































































































































































































































// UNWRITTEN: void TCommandManager::UpdateCommands()
// {
//   unsigned int ClockStamp;
//   unsigned int ulStream;
//   unsigned char fAnyTriggered;
//   unsigned char fValidNonAxis;
//   TInputStream* pStream;
//   TCommandBinding* index;
//   TCommandBinding* end;
//   unsigned char fTriggered;
//   TCommandState& CommandStateUnbuffered;
//   unsigned int ulCommand;
//   TCommandStateContainer& CommandMap;
//   TCommandState& CommandState;
//   int j;
//   unsigned char CommandBindIndex;
//   TCommandState& BindCommandState;
//   int j;
//   unsigned char idx;

































































































// }


// UNWRITTEN: void TCommandManager::UpdateBufferedCommands()
// {
//   unsigned int ClockStamp;
//   unsigned int ulStream;
//   TInputStream* pStream;
//   unsigned char fValidNonAxis;
//   TCommandBinding* index;
//   TCommandBinding* end;
//   unsigned char fTriggered;
//   TCommandState& CommandState;
//   unsigned int ulCommand;
//   TCommandStateContainer& CommandMap;
//   TCommandFrame& CommandFrame;
//   int j;
//   unsigned char CommandBindIndex;
//   TCommandState& BindCommandState;






























































































// }


// UNWRITTEN: void TCommandManager::UpdateStickAngle(TInputStream* pStream)
// {
//   TCommandStateContainer& CommandMapUp;
//   TCommandState& CommandUp;
//   TCommandStateContainer& CommandMapDown;
//   TCommandState& CommandDown;
//   TCommandStateContainer& CommandMapRight;
//   TCommandState& CommandRight;
//   TCommandStateContainer& CommandMapLeft;
//   TCommandState& CommandLeft;
//   float CtrlX;
//   float CtrlZ;
//   float CtrlAngle;
//   float CtrlSpeed;
//   TVector InputVector;
//   TVector Facing;








































































// }


// void TCommandManager::LockInputStream(INPUT_STREAM stream, bool lock, bool blockUntilRelease, const char*) // NONMATCHING: needs TEInterface::pInput in EEngine.h and TCharScriptData::lCommandLockCount in ICharacter.h
// {
// 	if (stream < 0 || stream >= INPUT_STREAM_COUNT || !m_InputStream[stream] || !m_InputStream[stream]->m_pConsumer)
// 		return;

// 	ICharacter* pPlayer = rtti_cast<ICharacter*>(m_InputStream[stream]->m_pConsumer);

// 	if (pPlayer)
// 	{
// 		if (lock)
// 		{
// 			++pPlayer->pScriptData->lCommandLockCount;
// 		}
// 		else if (pPlayer->pScriptData->lCommandLockCount > 0)
// 		{
// 			--pPlayer->pScriptData->lCommandLockCount;

// 			if (blockUntilRelease)
// 			{


// 				g_pGInterface->pInput->BlockAllDevicesUntilRelease(INPUT_DEVICE_INVALID);
// 			}
// 		}
// 	}


// }


// bool TCommandManager::GetActive(INPUT_STREAM stream) // NONMATCHING: needs TEInterface::pInput in EEngine.h and TIF_Input::GetDevice in input.h
// {
// 	if (stream == INPUT_STREAM_INVALID || !m_InputStream[stream] ||
// 		m_InputStream[stream]->m_device == INPUT_DEVICE_INVALID ||
// 		m_InputStream[stream]->m_bDevID == INVALID_DEVICE_ID)
// 	{
// 		return false;
// 	}

// 	TInputDevice* pDevice = g_pGInterface->pInput->GetDevice(m_InputStream[stream]->m_device, m_InputStream[stream]->m_bDevID);
// 	return pDevice && pDevice->IsEnabled();
// }


void TCommandManager::SetBinding(INPUT_STREAM stream, COMMAND command, INPUT_DEVICE device, unsigned char bDevID, INPUT_OBJECT object, unsigned char bBinding, float rMinRange, float rMaxRange, float rScaler, bool) // NONMATCHING: binding construction and array insertion produce a larger frame
{


	if (stream == INPUT_STREAM_INVALID)
		return;


	if (!m_InputStream[stream])
	{

		m_InputStream[stream] = new TInputStream;
	}



	TInputStream* pStream = m_InputStream[stream];


	if (pStream->m_device == INPUT_DEVICE_INVALID)
	{
		pStream->m_device = device;
		pStream->m_bDevID = bDevID;
	}



	TCommandBinding CommandBind;
	CommandBind.m_BindingInfo.m_Device = device;
	CommandBind.m_BindingInfo.m_InputObject = object;
	CommandBind.m_BindingInfo.m_DeviceID = bDevID;
	CommandBind.m_BindingInfo.m_InputBinding = bBinding;
	CommandBind.m_MinRange = rMinRange;
	CommandBind.m_MaxRange = rMaxRange;
	CommandBind.m_Scaler = rScaler;

	int index = pStream->AddBinding(CommandBind);


	TCommandStateContainer& CommandMap = pStream->m_CommandBindsIndex[command];


	for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; ++i)
	{
		if (CommandMap.m_CommandStateIndex[i] == 0xff)
		{
			CommandMap.m_CommandStateIndex[i] = index;
			break;
		}
	}







}


































void TCommandManager::AddBinding(INPUT_STREAM stream, COMMAND command, INPUT_DEVICE device, unsigned char bDevID, INPUT_OBJECT object, unsigned char bBinding, float rMinRange, float rMaxRange, float rScaler)
{
	SetBinding(stream, command, device, bDevID, object, bBinding, rMinRange, rMaxRange, rScaler, true);
}


void TCommandManager::SetConfigBinding(int deviceUID, int configID, COMMAND cmd, INPUT_DEVICE device, INPUT_OBJECT inputObj, unsigned char binding, float minRange, float maxRange, float scalar)
{

	m_bindConfigs[deviceUID][configID].Add(TCommandConfigRecord(cmd, device, inputObj, binding, minRange, maxRange, scalar));
}


void TCommandManager::ActivateConfig(INPUT_STREAM inputStream, int deviceUID, int configID) // NONMATCHING: register allocation differs across the binding loop
{


	TArray<TCommandConfigRecord>& dConfigs = m_bindConfigs[deviceUID][configID];

	if (dConfigs.Length() <= 0)
		return;




	TInputStream* pStream = m_InputStream[inputStream];
	if (!pStream)
		return;

	for (int i = 0; i < dConfigs.Length(); ++i)
	{
		const TCommandConfigRecord& config = dConfigs[i];

		TCommandBinding NewBind(config, pStream->m_bDevID);

		int index = pStream->AddBinding(NewBind);


		TCommandStateContainer& map = pStream->m_CommandBindsIndex[config.m_cmd];
		for (int i = 0; i < TCommandStateContainer::MAX_BINDINGS; ++i)
			map.m_CommandStateIndex[i] = 0xff;

		map.m_CommandStateIndex[0] = index;
	}
}







void TCommandManager::SetStreamDeviceID(INPUT_STREAM stream, INPUT_DEVICE device, unsigned char bDevID)
{
	if (!m_InputStream[stream])
		return;

	for (int j = 0; j < m_InputStream[stream]->m_CommandBinds.Length(); ++j)
	{
		if (m_InputStream[stream]->m_CommandBinds[j].m_BindingInfo.m_Device == (unsigned char)device)
			m_InputStream[stream]->m_CommandBinds[j].m_BindingInfo.m_DeviceID = bDevID;
	}


	m_InputStream[stream]->m_device = device;
	m_InputStream[stream]->m_bDevID = bDevID;










}



bool TCommandManager::GetCommandState(INPUT_STREAM stream, TCommandState** ppcs, COMMAND command, bool fBuffered, unsigned int ulBackTicks)
{
	if (stream == INPUT_STREAM_INVALID || command == COMMAND_INVALID || !m_InputStream[stream] || !ppcs)
	{
		return false;
	}







	TInputStream* pStream = m_InputStream[stream];
	TCommandStateContainer& CommandMap = pStream->m_CommandBindsIndex[command];

	if (pStream->m_CommandLocks[command] || pStream->m_buttonIgnore[command])
	{
		*ppcs = &m_BlankCommandState;
	}
	else if (fBuffered)
	{
		int frame = GetFrameIndex(-(int)ulBackTicks);





		*ppcs = &CommandMap.m_CommandFrame[frame].m_CommandState;
	}
	else
	{



		*ppcs = &CommandMap.m_CommandState;
	}


















	return !pStream->m_buttonIgnore[command];



}











// UNWRITTEN: /* static */ unsigned char TCommandManager::GenericTrigger(TInputStream* pStream, TCommandBinding& CommandBinding, const TInputFrame& frame, TCommandState* pCommandState)
// {
//   unsigned char bDevID;
//   unsigned char fTriggered;




































































































































































































































// }


void TCommandManager::IgnoreCommandUntilRelease(INPUT_STREAM stream, COMMAND command, bool ignore)
{
	if (stream == INPUT_STREAM_INVALID || stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT)
		return;

	TInputStream* pInputStream = m_InputStream[stream];
	if (!pInputStream)
		return;

	pInputStream->m_buttonIgnore[command] = ignore;
}

// UNWRITTEN: unsigned char TCommandManager::PlayRumble(INPUT_STREAM stream, TRumble* pRumble)
// {
//   INPUT_DEVICE device;
//   unsigned char bDevID;






























// }

bool TCommandManager::StopRumble(INPUT_STREAM, const char* pName)
{
	for (int n = m_dEffects.Length() - 1; n >= 0; --n)
	{
		if (!StrICmp(*m_dEffects[n]->m_name, pName))
		{
			TRumble* pRumble = m_dEffects[n];
			m_dEffects.Remove(n);
			delete pRumble;
		}
	}


	return true;
}

// void TCommandManager::StopAllRumble() // NONMATCHING: needs TEInterface::pInput in EEngine.h
// {
// 	ClearAndDelete(m_dEffects);
// 	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
// 	{
// 		if (m_InputStream[i])
// 		{
// 			g_pGInterface->pInput->SetMotorSpeed(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID, 0.0f, 0.0f);
// 		}
// 	}
// }

// void TCommandManager::UpdateCommandState(TCommandState* pCommandState, bool fOn, unsigned int ClockStamp) // NONMATCHING: needs TEInterface::pTimer in EEngine.h
// {
// 	if (fOn)
// 	{

// 		float rDelta = g_pGInterface->pTimer->ConvertClocksToMs(ClockStamp - pCommandState->m_Info.m_last);

// 		if (!pCommandState->m_Info.m_on ||
// 			(pCommandState->m_Info.m_repeats == 1 && rDelta > m_rRepeatDelay) ||
// 			(pCommandState->m_Info.m_repeats >= 2 && rDelta > m_rRepeatRate))
// 		{
// 			pCommandState->m_Info.m_repeated = true;
// 			pCommandState->m_Info.m_last = ClockStamp;
// 			++pCommandState->m_Info.m_repeats;
// 		}
// 		else
// 		{
// 			pCommandState->m_Info.m_repeated = false;
// 		}


// 		++pCommandState->m_Info.m_on;



// 		pCommandState->m_Info.m_off = 0;
// 	}
// 	else
// 	{
// 		++pCommandState->m_Info.m_off;

// 		pCommandState->m_Info.m_on = 0;
// 		pCommandState->m_Info.m_repeats = 0;
// 		pCommandState->m_Info.m_last = 0;
// 		pCommandState->m_Info.m_repeated = false;
// 	}
// }


// UNWRITTEN: void TCommandManager::BindToStream(ICharacter* pPlayer, INPUT_STREAM stream)
// {
//   int i;





























// }








































// void TCommandManager::FlushStream(INPUT_STREAM stream, bool fBlock) // NONMATCHING: needs TEInterface::pInput in EEngine.h
// {
// 	if (stream < 0 || stream >= INPUT_STREAM_COUNT)
// 		return;

// 	TInputStream* pInputStream = m_InputStream[stream];

// 	if (!pInputStream)
// 		return;


// 	TCommandBinding* Index = pInputStream->m_CommandBinds.Begin();

// 	TCommandBinding* End = pInputStream->m_CommandBinds.End();

// 	while (Index != End)
// 	{
// 		Index->m_BoundCommandState.m_quadData = 0;
// 		Index->m_BoundCommandStateBuffered.m_quadData = 0;
// 		++Index;
// 	}
// 	for (int i = 0; i < COMMAND_COUNT; ++i)
// 	{
// 		TCommandStateContainer& CommandMap = pInputStream->m_CommandBindsIndex[i];
// 		CommandMap.m_CommandState.m_quadData = 0;

// 		TCommandFrame* pCommandFrame = CommandMap.m_CommandFrame;

// 		for (int j = 0; j < MAX_INPUT_FRAMES; ++j)
// 		{
// 			pCommandFrame->m_CommandState.m_quadData = 0;
// 			++pCommandFrame;
// 		}
// 	}
// 	if (fBlock)
// 		g_pGInterface->pInput->BlockAllDevicesUntilRelease(INPUT_DEVICE_INVALID);
// }


void TCommandManager::LockCommand(INPUT_STREAM stream, COMMAND command, bool fLock)
{
	if (stream >= INPUT_STREAM_COUNT || command >= COMMAND_COUNT)
		return;
	if (!m_InputStream[stream])
		return;
	m_InputStream[stream]->m_CommandLocks[command] = fLock;
}

int SortEffectsByForce(TRumble* const* pOne, TRumble* const* pTwo)
{
	if ((*pOne)->GetForce() > (*pTwo)->GetForce())
		return -1;
	if ((*pOne)->GetForce() < (*pTwo)->GetForce())
		return 1;
	return 0;
}









// UNWRITTEN: void TCommandManager::TickRumble()
// {
//   unsigned char rumbleState;
//   int i;
//   int n;
//   int n;
//   int i;
//   TArray dTemp;
//   int i;
//   int x;
//   int curStream;
//   int useRumble;
//   INPUT_STREAM playerInputStream;
//   int tempHack;















































































































































// }






































unsigned int TCommandManager::CommandOn(INPUT_STREAM stream, COMMAND command, bool fBuffered, unsigned int ulBackTicks)
{
	if (stream == INPUT_STREAM_INVALID || command == COMMAND_INVALID || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
		return 0;

	return GetCommandState(stream, command, fBuffered, ulBackTicks).m_Info.m_on;
}





























float TCommandManager::CommandAmount(INPUT_STREAM stream, COMMAND command, bool fBuffered, unsigned int ulBackTicks)
{
	if (stream == INPUT_STREAM_INVALID || command == COMMAND_INVALID || !m_InputStream[stream] || ulBackTicks > MAX_INPUT_FRAMES)
		return 0.0f;

	return GetCommandState(stream, command, fBuffered, ulBackTicks).m_Info.m_value;
}
















































































bool TCommandManager::CommandWasOn(INPUT_STREAM stream, COMMAND Command, bool Buffered, unsigned int BackTicks)
{
	if (stream == INPUT_STREAM_INVALID || Command == COMMAND_INVALID)
		return false;

	TInputStream* pInputStream = m_InputStream[stream];
	if (!pInputStream)
		return false;

	TCommandStateContainer& CommandMap = pInputStream->m_CommandBindsIndex[Command];
	bool& ButtonIgnore = pInputStream->m_buttonIgnore[Command];

	if (Buffered)
	{


		if (BackTicks >= MAX_INPUT_FRAMES)
			BackTicks = MAX_INPUT_FRAMES - 1;

		int HistoryIndex = m_ulFrame;
		TCommandFrame* pCommandFrame = &CommandMap.m_CommandFrame[HistoryIndex];


		for (int i = 0; i < BackTicks; ++i)
		{





			TCommandState& CommandState = pCommandFrame->m_CommandState;

			if ((CommandState.m_Info.m_value != 0.0f || CommandState.m_Info.m_on) && ButtonIgnore)
				continue; // QUIRK: Ignored input advances the loop count without moving to the previous frame.


			if (ButtonIgnore)
			{
				ButtonIgnore = false;
				continue;

			}
			if (CommandState.m_Info.m_on > 0 && CommandState.m_Info.m_on < 2)
				return true;


			--pCommandFrame;
			--HistoryIndex;
			if (HistoryIndex < 0)
			{
				HistoryIndex += MAX_INPUT_FRAMES;
				pCommandFrame = &CommandMap.m_CommandFrame[HistoryIndex];
			}
		}
	}
	else
	{



		TCommandState& CommandState = CommandMap.m_CommandState;
		if ((CommandState.m_Info.m_value != 0.0f || CommandState.m_Info.m_on) && ButtonIgnore)
		{
			return false;
		}
		if (ButtonIgnore)
		{
			ButtonIgnore = false;
			return false;
		}

		if (CommandState.m_Info.m_on > 0 && CommandState.m_Info.m_on < 2)
			return true;
	}

	return false;
}




















































































































































































































































































































































































































































unsigned int TCommandManager::CommandTaps(INPUT_STREAM stream, COMMAND Command, int HoldTicks, int ReleaseTicks, int TickBegin, bool CountHeldButton, int FrameOffset)
{
	if (stream == INPUT_STREAM_INVALID || !m_InputStream[stream])
		return 0;

	TCommandState* pComandState = 0;
	bool WasOn = false;
	bool FoundOff = false;
	unsigned int NumberOfTaps = 0;
	unsigned int NumberOfFrames = TickBegin + 1;
	int InputFrame = GetFrameIndex(-(TickBegin + FrameOffset));


	TCommandStateContainer& CommandMap = m_InputStream[stream]->m_CommandBindsIndex[Command];
	TCommandFrame* pCommandFrame = &CommandMap.m_CommandFrame[InputFrame];

	while (NumberOfFrames)
	{
		pComandState = &pCommandFrame->m_CommandState;

		if (pComandState->m_Info.m_on)
		{


			if (FoundOff)
			{

				if (pComandState->m_Info.m_on >= HoldTicks)
					WasOn = true;
			}
		}
		else
		{


			if (!FoundOff)
				FoundOff = true;


			if (pComandState->m_Info.m_off >= ReleaseTicks)
			{
				if (WasOn)
				{
					++NumberOfTaps;
					WasOn = false;
				}
			}
		}


		++InputFrame;
		++pCommandFrame;
		if (InputFrame >= MAX_INPUT_FRAMES)
		{
			InputFrame = 0;
			pCommandFrame = CommandMap.m_CommandFrame;
		}

		--NumberOfFrames;
	}



	if (CountHeldButton && pComandState && pComandState->m_Info.m_on && WasOn)
		++NumberOfTaps;

	return NumberOfTaps;
}





































bool TCommandManager::GetStreamDeviceInfo(INPUT_STREAM stream, INPUT_DEVICE* pDevice, unsigned char* pbDevID)
{




	if (!m_InputStream[stream])
		return false;

	*pDevice = m_InputStream[stream]->m_device;
	*pbDevID = m_InputStream[stream]->m_bDevID;

	return true;
}


























bool TCommandManager::StringToInputDevice(INPUT_DEVICE* pid, const char* pszBuf)
{
	int iLen = GetSizeOfInpuDevicesStringArray() / sizeof(const char*);

	for (int i = 0; i < iLen; ++i)
	{
		if (!StrICmp(pszBuf, GetInpuDevicesStringArray()[i]))
		{
			*pid = (INPUT_DEVICE)i;
			return true;
		}
	}

	return false;
}








bool TCommandManager::StringToCommand(COMMAND* pcmd, const char* pszBuf)
{
	int iLen = GetSizeOfInpuCommandsStringArray() / sizeof(const char*);

	for (int i = 0; i < iLen; ++i)
	{
		if (!StrICmp(pszBuf, GetInpuCommandsStringArray()[i]))
		{
			*pcmd = (COMMAND)i;
			return true;
		}
	}

	return false;
}








bool TCommandManager::StringToBindTarget(unsigned char* pbBind, INPUT_OBJECT* pObject, INPUT_DEVICE device, const char* pszBuf)
{
	int iLen;

	switch (device)
	{
	case INPUT_KEYBOARD:

		iLen = GetSizeOfBindKeysStringArray() / sizeof(const char*);

		for (int i = 0; i < iLen; ++i)
		{
			if (GetBindKeysStringArray()[i] && !StrICmp(pszBuf, GetBindKeysStringArray()[i]))
			{
				*pbBind = (unsigned char)i;
				*pObject = INPUT_KEY;
				return true;
			}
		}
		break;


	case INPUT_MOUSE:
	case INPUT_CONTROLLER:
		iLen = GetSizeOfBindAxesStringArray() / sizeof(const char*);

		for (int i = 0; i < iLen; ++i)
		{
			if (!StrICmp(pszBuf, GetBindAxesStringArray()[i]))
			{
				*pbBind = (unsigned char)i;
				*pObject = INPUT_AXIS;
				return true;
			}
		}

		iLen = GetSizeOfBindButtonsStringArray() / sizeof(const char*);

		for (int i = 0; i < iLen; ++i)
		{
			if (!StrICmp(pszBuf, GetBindButtonsStringArray()[i]))
			{
				*pbBind = (unsigned char)i;
				*pObject = INPUT_BUTTON;
				return true;
			}
		}

		iLen = GetSizeOfBindPovStringArray() / sizeof(const char*);

		for (int i = 0; i < iLen; ++i)
		{
			if (!StrICmp(pszBuf, GetBindPovStringArray()[i]))
			{
				*pbBind = (unsigned char)i;
				*pObject = INPUT_POV;
				return true;
			}
		}

	default:
		break;
	}

	return false;
}














































































































































































































































































































































































































































































































































































































































// void TRumble::Init() // NONMATCHING: needs TEInterface::pInput and pDynamicParams in EEngine.h
// {
// 	m_rMag = m_rMagnitude;
// 	m_rForce = m_rMagnitude;

// 	g_pGInterface->pInput->m_motorScale = IStandard->base.pIF->pDynamicParams->rumbleScale;
// }

bool TRumble::Tick()
{
	if (!m_ulDuration)
		return false;

	if (--m_ulDuration == 0)
		return false;
	return true;

}






void TRumble::ApplyEnvelope()
{
	m_rMag = m_rMagnitude;


	if (m_ulAttackStep < m_ulAttackTime)
	{
		m_rMag += (1.0f - float(m_ulAttackStep) / m_ulAttackTime) * (m_rAttackLevel - m_rMagnitude);

		++m_ulAttackStep;
	}
	else if (m_ulDuration <= m_ulFadeTime && m_ulFadeStep < m_ulFadeTime)
	{
		++m_ulFadeStep;
		m_rMag += (float(m_ulFadeStep) / m_ulFadeTime) * (m_rFadeLevel - m_rMagnitude);
	}

}

// void TRumble::Play() // NONMATCHING: needs TEInterface::pInput in EEngine.h
// {






// 	float rMotor1 = m_rForce;
// 	float rMotor2 = m_rForce;
// 	if (m_rPan > 0.0f) rMotor1 *= 1.0f - m_rPan;
// 	if (m_rPan < 0.0f) rMotor2 *= 1.0f + m_rPan;
// 	g_pGInterface->pInput->SetMotorSpeed(m_device, m_bDevID, rMotor1, rMotor2);


// }




































TRumbleRecorded::TRumbleRecorded(const char* pName, int index, float time, float fadeUpTime, float fadeDownTime, bool bLoop, int rumbleSource, float range)
{

	m_bLoop = bLoop;
	if (bLoop)
		m_timeToPlay = 1.0e38f;
	else
		m_timeToPlay = time;

	m_name = pName;
	m_range = range;
	m_rumbleSource = rumbleSource;
	m_index = index;
	m_readRight = 0.0f;
	m_readLeft = 0.0f;
	m_timeElapsed = 0.0f;
	m_fadeUpTime = fadeUpTime;
	m_fadeDownTime = fadeDownTime;
}



void TRumbleRecorded::ComputeForce() { }



// void TRumbleRecorded::Play() { g_pGInterface->pInput->SetMotorSpeed(m_device, m_bDevID, m_readLeft, m_readRight); } // NONMATCHING: needs TEInterface::pInput in EEngine.h





// UNWRITTEN: unsigned char TRumbleRecorded::Tick()
// {
//   unsigned char bReturn;
//   float percent;
//   IObject* pRumbleSource;
//   float playerRange;
//   float r;
//   float d;
//   float factor;






































// }





























































































































// UNWRITTEN: /* static */ void TCommandManager::SetSaturationZone(void* pFloat)
// {
//   float SaturationZone;





// }


// UNWRITTEN: /* static */ void TCommandManager::SetDeadZone(void* pFloat)
// {
//   float DeadZone;





// }
