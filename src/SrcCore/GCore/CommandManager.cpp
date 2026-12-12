#include "CommandManager.h"
#include "bindstrings.h"
#include "InstanceManager.h"
#include "ICharacter.h"
#include "IRumbleRecorder.h"
#include "GO.h"
#include "Standard.h"
#include "StdMathTrig.h"
// flags: -inline auto,deferred,level=8,bottomup
// BindToStream calls the command state container constructor out of line.
#include "EGInterface.h"
#include "StdGlobalParams.h"
#include "StdTimer.h"
#include "input.h"
#include "GameExec.h"
#include "CharScriptImplement.h"
#include "EngineMain.h"





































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


void TCommandManager::Update()
{


	m_ulInputFramesUsed = 0;
	m_ulInputFrames = g_pGInterface->pInput->GetInput(&m_rgFrames);


	UpdateCommands();
}
































































































































































































































































void TCommandManager::UpdateCommands()
{
	unsigned int ClockStamp = g_pGInterface->pTimer->GetClocks();


	for (unsigned int ulStream = 0; ulStream < INPUT_STREAM_COUNT; ++ulStream)
	{
		bool fAnyTriggered = false;
		bool fValidNonAxis = false;


		if (!m_InputStream[ulStream])
			continue;

		TInputStream* pStream = m_InputStream[ulStream];

		TCommandBinding* index = pStream->m_CommandBinds.Begin();
		TCommandBinding* end = pStream->m_CommandBinds.End();


		for (; index != end; ++index)
		{
			bool fTriggered = false;
			TCommandState& CommandStateUnbuffered = index->m_BoundCommandState;


			if (index->m_BindingInfo.m_Device != 0xff && index->m_BindingInfo.m_DeviceID != INVALID_DEVICE_ID)
			{

				fTriggered = GenericTrigger(pStream, *index, *m_rgFrames, &CommandStateUnbuffered);
				if (fTriggered)
				{
					fAnyTriggered = true;

					if (index->m_BindingInfo.m_InputObject != INPUT_AXIS)
						fValidNonAxis = true;
				}
			}

			UpdateCommandState(&CommandStateUnbuffered, fTriggered, ClockStamp);






			index->m_BindingInfo.m_DeviceID = pStream->m_bDevID;

		}


		if (fAnyTriggered)
			pStream->m_rLastUnbufferedTriggerTime = TGO::GetTotalElapsedGameTimeWithPause();

		if (fValidNonAxis)
		{
			IStandard->base.pIF->pStaticParams->demoTimeTotal = 0.0f;
			pStream->m_fUnbufferedTriggerThisFrame = true;
		}
		else

			pStream->m_fUnbufferedTriggerThisFrame = false;



		for (unsigned int ulCommand = 0; ulCommand < COMMAND_COUNT; ++ulCommand)
		{
			TCommandStateContainer& CommandMap = pStream->m_CommandBindsIndex[ulCommand];

			TCommandState& CommandState = CommandMap.m_CommandState;

			for (int j = 0; j < TCommandStateContainer::MAX_BINDINGS; ++j)
			{

				unsigned char CommandBindIndex = CommandMap.m_CommandStateIndex[j];


				if (CommandBindIndex == 0xff)
					break;





				TCommandState& BindCommandState = pStream->m_CommandBinds[CommandBindIndex].m_BoundCommandState;


				CommandState.m_quadData = BindCommandState.m_quadData;



				if (BindCommandState.m_Info.m_device != INVALID_DEVICE_ID)
					break;
			}


			if (pStream->m_buttonIgnore[ulCommand])
			{
				if (CommandState.m_Info.m_off)
				{
					for (int j = 0; j < TCommandStateContainer::MAX_BINDINGS; ++j)
					{
						unsigned char idx = CommandMap.m_CommandStateIndex[j];
						if (idx == 0xff)
							break;
						pStream->m_CommandBinds[idx].m_BoundCommandState.m_Info.m_on = 0;
					}


					pStream->m_buttonIgnore[ulCommand] = false;
					CommandState.m_Info.m_on = 0;
					break;
				}
			}
		}
	}
}


void TCommandManager::UpdateBufferedCommands()
{
	unsigned int ClockStamp = g_pGInterface->pTimer->GetClocks();



	++m_ulFrame;
	if (m_ulFrame >= MAX_INPUT_FRAMES)
		m_ulFrame = 0;


	for (unsigned int ulStream = 0; ulStream < INPUT_STREAM_COUNT; ++ulStream)
	{

		if (!m_InputStream[ulStream])
			continue;

		TInputStream* pStream = m_InputStream[ulStream];


		ICharacter* pCharacter = rtti_cast<ICharacter>(pStream->m_pConsumer);
		if (pCharacter && pCharacter->m_health.isDead)
			continue;

		bool fValidNonAxis = false;
		TCommandBinding* index = pStream->m_CommandBinds.Begin();
		TCommandBinding* end = pStream->m_CommandBinds.End();


		for (; index != end; ++index)
		{
			bool fTriggered = false;
			TCommandState& CommandState = index->m_BoundCommandStateBuffered;


			if (index->m_BindingInfo.m_Device != 0xff && index->m_BindingInfo.m_DeviceID != INVALID_DEVICE_ID)
			{

				fTriggered = GenericTrigger(pStream, *index, *m_rgFrames, &CommandState);
				if (fTriggered)
				{
					if (index->m_BindingInfo.m_InputObject != INPUT_AXIS)
						fValidNonAxis = true;
				}
			}



			UpdateCommandState(&CommandState, fTriggered, ClockStamp);
		}


		if (fValidNonAxis)
		{
			IStandard->base.pIF->pStaticParams->demoTimeTotal = 0.0f;
			pStream->m_rLastBufferedTriggerTime = TGO::TimeGetTotalElapsed();
			pStream->m_fBufferedTriggerThisFrame = true;
		}
		else

			pStream->m_fBufferedTriggerThisFrame = false;



		for (unsigned int ulCommand = 0; ulCommand < COMMAND_COUNT; ++ulCommand)
		{
			TCommandStateContainer& CommandMap = pStream->m_CommandBindsIndex[ulCommand];
			TCommandFrame& CommandFrame = CommandMap.m_CommandFrame[m_ulFrame];



			for (int j = 0; j < TCommandStateContainer::MAX_BINDINGS; ++j)
			{
				unsigned char CommandBindIndex = CommandMap.m_CommandStateIndex[j];
				if (CommandBindIndex == 0xff)
					break;





				TCommandState& BindCommandState = pStream->m_CommandBinds[CommandBindIndex].m_BoundCommandStateBuffered;


				CommandFrame.m_CommandState.m_quadData = BindCommandState.m_quadData;



				if (BindCommandState.m_Info.m_device != INVALID_DEVICE_ID)
					break;
			}


			if (pStream->m_buttonIgnore[ulCommand])
			{
				if (CommandFrame.m_CommandState.m_Info.m_off)
				{

					pStream->m_buttonIgnore[ulCommand] = false;
					break;
				}
			}
		}





		UpdateStickAngle(pStream);
	}
}


void TCommandManager::UpdateStickAngle(TInputStream* pStream) // NONMATCHING: frame indexing combines the four command base addresses
{
	if (!pStream->m_pConsumer)
		return;

	TCommandStateContainer& CommandMapUp = pStream->m_CommandBindsIndex[COMMAND_FORWARD];
	TCommandState& CommandUp = CommandMapUp.m_CommandFrame[m_ulFrame].m_CommandState;

	TCommandStateContainer& CommandMapDown = pStream->m_CommandBindsIndex[COMMAND_BACKWARD];
	TCommandState& CommandDown = CommandMapDown.m_CommandFrame[m_ulFrame].m_CommandState;

	TCommandStateContainer& CommandMapRight = pStream->m_CommandBindsIndex[COMMAND_RIGHT];
	TCommandState& CommandRight = CommandMapRight.m_CommandFrame[m_ulFrame].m_CommandState;

	TCommandStateContainer& CommandMapLeft = pStream->m_CommandBindsIndex[COMMAND_LEFT];
	TCommandState& CommandLeft = CommandMapLeft.m_CommandFrame[m_ulFrame].m_CommandState;

	float CtrlX = 0.0f;
	float CtrlZ = 0.0f;

	if (CommandUp.m_Info.m_on)
	{

		CtrlZ = CommandUp.m_Info.m_value;
	}
	else if (CommandDown.m_Info.m_on)
	{
		if (CommandLeft.m_Info.m_value > 0.0f) // QUIRK: Down uses the left command's sign.
			CtrlZ = -CommandDown.m_Info.m_value;
		else
			CtrlZ = CommandDown.m_Info.m_value;
	}

	if (CommandRight.m_Info.m_on)
	{

		CtrlX = CommandRight.m_Info.m_value;
	}
	else if (CommandLeft.m_Info.m_on)
	{
		if (CommandLeft.m_Info.m_value > 0.0f)
			CtrlX = -CommandLeft.m_Info.m_value;
		else
			CtrlX = CommandLeft.m_Info.m_value;
	}

	float CtrlAngle = 0.0f;
	float CtrlSpeed = 0.0f;

	if (MAbs(CtrlX) > 0.0f || MAbs(CtrlZ) > 0.0f)
	{



		CtrlSpeed = MSqrt(CtrlX * CtrlX + CtrlZ * CtrlZ);

		TVector InputVector(CtrlX, 0.0f, CtrlZ);
		TVector Facing;

		Matrix3Transform(&Facing, TGO::GetCamera()->Mtx_GetWorld().Get_Matrix3(), &InputVector);

		CtrlAngle = MATan(Facing.x, Facing.z) * 57.29578f;
	}























	pStream->m_StickSpeed[m_ulFrame] = CtrlSpeed;
	pStream->m_StickAngle[m_ulFrame] = CtrlAngle;
}


void TCommandManager::LockInputStream(INPUT_STREAM stream, bool lock, bool blockUntilRelease, const char*) // NONMATCHING: stream lock branching is three instructions longer
{
	if (stream < 0 || stream >= INPUT_STREAM_COUNT || !m_InputStream[stream] || !m_InputStream[stream]->m_pConsumer)
		return;

	ICharacter* pPlayer = rtti_cast<ICharacter>(m_InputStream[stream]->m_pConsumer);

	if (pPlayer)
	{
		if (lock)
		{
			++pPlayer->pScriptData->lCommandLockCount;
		}
		else if (pPlayer->pScriptData->lCommandLockCount > 0)
		{
			--pPlayer->pScriptData->lCommandLockCount;

			if (blockUntilRelease)
			{


				g_pGInterface->pInput->BlockAllDevicesUntilRelease(INPUT_DEVICE_INVALID);
			}
		}
	}


}


bool TCommandManager::GetActive(INPUT_STREAM stream) // NONMATCHING: active state test uses a different result register
{
	if (stream == INPUT_STREAM_INVALID || !m_InputStream[stream] ||
		m_InputStream[stream]->m_device == INPUT_DEVICE_INVALID ||
		m_InputStream[stream]->m_bDevID == INVALID_DEVICE_ID)
	{
		return false;
	}

	TInputDevice* pDevice = g_pGInterface->pInput->GetDevice(m_InputStream[stream]->m_device, m_InputStream[stream]->m_bDevID);
	return pDevice && pDevice->IsEnabled();
}


void TCommandManager::SetBinding(INPUT_STREAM stream, COMMAND command, INPUT_DEVICE device, unsigned char bDevID, INPUT_OBJECT object, unsigned char bBinding, float rMinRange, float rMaxRange, float rScaler, bool) // NONMATCHING: binding search holds its result in a2 instead of a1 and the loop emits an extra closing row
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

	int CommandBindIndex = pStream->AddBinding(CommandBind);


	TCommandStateContainer& CommandMap = pStream->m_CommandBindsIndex[command];


	int i = 0;
	while (i < TCommandStateContainer::MAX_BINDINGS)
	{
		if (CommandMap.m_CommandStateIndex[i] == 0xff)
		{
			CommandMap.m_CommandStateIndex[i] = CommandBindIndex;

			return;
		}
		++i;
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











// bool TCommandManager::GenericTrigger(TInputStream* pStream, TCommandBinding& CommandBinding, const TInputFrame& frame, TCommandState* pCommandState) // NONMATCHING: needs public TIF_Input::GetPortCount in input.h
// {






// 	pCommandState->m_Info.m_value = 0.0f;
// 	pCommandState->m_Info.m_device = INVALID_DEVICE_ID;

// 	const TBindingInfo& input = CommandBinding.m_BindingInfo;
// 	unsigned char bCount = g_pGInterface->pInput->GetPortCount((INPUT_DEVICE)input.m_Device);
// 	if (!bCount)
// 		return false;

// 	unsigned char bDevID = input.m_DeviceID == 0xfe ? 0 : input.m_DeviceID;
// 	do
// 	{



// 		if (!g_pGInterface->pInput->GetDevice((INPUT_DEVICE)input.m_Device, bDevID))
// 			continue;

// 		const TInputData& ie = frame.m_rgdEvents[input.m_Device][bDevID];

// 		bool fTriggered = false;


// 		switch (input.m_Device)
// 		{
// 		case INPUT_KEYBOARD:


// 			if (ie.KEYBOARD.m_rgcKeys[input.m_InputBinding >> 3] & (1 << (input.m_InputBinding & 7)))
// 			{
// 				pCommandState->m_Info.m_value = 1.0f;
// 				fTriggered = true;
// 			}
// 			break;

// 		case INPUT_CONTROLLER:

// 			switch (input.m_InputObject)
// 			{
// 			case INPUT_AXIS:

// 				switch (input.m_InputBinding)
// 				{

// 				case 0:
// 				{
// 					float v = 2.0f * ((1.0f / JOY_CENTER) * ie.CONTROLLER.m_rJoyLX) - 1.0f;
// 					if (CommandBinding.IsValid(v))
// 					{
// 						pCommandState->m_Info.m_value = v;
// 						fTriggered = true;
// 					}
// 					break;
// 				}
// 				case 1:
// 				{
// 					float v = 2.0f * ((1.0f / JOY_CENTER) * ie.CONTROLLER.m_rJoyLY) - 1.0f;
// 					if (CommandBinding.IsValid(v))
// 					{
// 						pCommandState->m_Info.m_value = v;
// 						fTriggered = true;
// 					}
// 					break;
// 				}
// 				case 2:
// 				{
// 					float v = 2.0f * ((1.0f / JOY_CENTER) * ie.CONTROLLER.m_rJoyLZ) - 1.0f;
// 					if (CommandBinding.IsValid(v))
// 					{
// 						pCommandState->m_Info.m_value = v;
// 						fTriggered = true;
// 					}
// 					break;
// 				}
// 				case 3:
// 				{
// 					float v = 2.0f * ((1.0f / JOY_CENTER) * ie.CONTROLLER.m_rJoyRX) - 1.0f;
// 					if (CommandBinding.IsValid(v))
// 					{
// 						pCommandState->m_Info.m_value = v;
// 						fTriggered = true;
// 					}
// 					break;
// 				}
// 				case 4:
// 				{
// 					float v = 2.0f * ((1.0f / JOY_CENTER) * ie.CONTROLLER.m_rJoyRY) - 1.0f;
// 					if (CommandBinding.IsValid(v))
// 					{
// 						pCommandState->m_Info.m_value = v;
// 						fTriggered = true;
// 					}
// 					break;
// 				}
// 				case 5:
// 				{
// 					float v = 2.0f * ((1.0f / JOY_CENTER) * ie.CONTROLLER.m_rJoyRZ) - 1.0f;
// 					if (CommandBinding.IsValid(v))
// 					{
// 						pCommandState->m_Info.m_value = v;
// 						fTriggered = true;
// 					}
// 					break;
// 				}
// 				}
// 				break;
// 			case INPUT_BUTTON:
// 				if (CommandBinding.IsValid(ie.CONTROLLER.GetButton(input.m_InputBinding)))
// 				{

// 					pCommandState->m_Info.m_value = ie.CONTROLLER.GetButton(input.m_InputBinding);

// 					fTriggered = true;
// 				}
// 				break;

// 			case INPUT_POV:
// 			{







// 				float v = (1.0f / 255.0f) * ie.CONTROLLER.m_rPov[(int)CommandBinding.m_MinRange][input.m_InputBinding];
// 				if (MAbs(v) > 0.0001f)
// 				{
// 					pCommandState->m_Info.m_value = v;
// 					fTriggered = true;
// 				}
// 				break;
// 			}
// 			}
// 			break;
// 		case INPUT_MOUSE:




// 			switch (input.m_InputObject)
// 			{
// 			case INPUT_AXIS:

// 				switch (input.m_InputBinding)
// 				{

// 				case 0:
// 					if (ie.MOUSE.lAxisX)
// 					{
// 						pCommandState->m_Info.m_value = (float)ie.MOUSE.lAxisX;
// 						fTriggered = true;
// 					}
// 					break;


// 				case 1:
// 					if (ie.MOUSE.lAxisY)
// 					{
// 						pCommandState->m_Info.m_value = (float)ie.MOUSE.lAxisY;
// 						fTriggered = true;
// 					}
// 					break;


// 				case 2:
// 					if (ie.MOUSE.lAxisZ)
// 					{
// 						pCommandState->m_Info.m_value = (float)ie.MOUSE.lAxisZ;
// 						fTriggered = true;
// 					}
// 					break;

// 				}
// 				break;
// 			case INPUT_BUTTON:
// 				if (ie.MOUSE.ulButtons & (1 << input.m_InputBinding))
// 				{
// 					pCommandState->m_Info.m_value = 1.0f;
// 					fTriggered = true;
// 				}
// 				break;
// 			}
// 			break;
// 		}






// 		if (fTriggered)
// 		{
// 			pCommandState->m_Info.m_device = input.m_Device;
// 			pCommandState->m_Info.m_value *= CommandBinding.m_Scaler;



// 			if (input.m_Device == INPUT_CONTROLLER && pStream->m_pConsumer == TGO::GetPlayer())
// 			{
// 				IStandard->base.pIF->pStaticParams->idxController = bDevID;
// 			}






// 			CommandBinding.m_BindingInfo.m_DeviceID = bDevID;




// 			pStream->m_bDevID = bDevID;
// 			pStream->m_device = (INPUT_DEVICE)input.m_Device;

// 			return true;
// 		}
// 	}
// 	while (input.m_DeviceID == 0xfe && bDevID++ < bCount);

// 	pCommandState->m_Info.m_device = INVALID_DEVICE_ID;
// 	pCommandState->m_Info.m_value = 0.0f;

// 	return false;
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

bool TCommandManager::PlayRumble(INPUT_STREAM stream, TRumble* pRumble) // NONMATCHING: rumble queue insertion is one instruction short
{















	if (!IStandard->base.pIF->pDynamicParams->rumble || IStandard->base.pIF->pDynamicParams->rumbleScale == 0.0f ||
		stream < 0 || stream > INPUT_STREAM_COUNT) // QUIRK: the upper bound admits stream 4.
	{
		return false;
	}

	INPUT_DEVICE device = m_InputStream[stream]->m_device;
	unsigned char bDevID = m_InputStream[stream]->m_bDevID;

	pRumble->m_stream = stream;
	pRumble->m_device = device;
	pRumble->m_bDevID = bDevID;
	pRumble->Init();
	m_dEffects.Add(pRumble);


	return true;
}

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

void TCommandManager::StopAllRumble()
{
	ClearAndDelete(m_dEffects);
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		if (m_InputStream[i])
		{
			g_pGInterface->pInput->SetMotorSpeed(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID, 0.0f, 0.0f);
		}
	}
}

void TCommandManager::UpdateCommandState(TCommandState* pCommandState, bool fOn, unsigned int ClockStamp) // NONMATCHING: press timing comparison and branch registers differ
{
	if (fOn)
	{

		float rDelta = g_pGInterface->pTimer->ConvertClocksToMs(ClockStamp - pCommandState->m_Info.m_last);

		if (!pCommandState->m_Info.m_on ||
			(pCommandState->m_Info.m_repeats == 1 && rDelta > m_rRepeatDelay) ||
			(pCommandState->m_Info.m_repeats >= 2 && rDelta > m_rRepeatRate))
		{
			pCommandState->m_Info.m_repeated = true;
			pCommandState->m_Info.m_last = ClockStamp;
			++pCommandState->m_Info.m_repeats;
		}
		else
		{
			pCommandState->m_Info.m_repeated = false;
		}


		++pCommandState->m_Info.m_on;



		pCommandState->m_Info.m_off = 0;
	}
	else
	{
		++pCommandState->m_Info.m_off;

		pCommandState->m_Info.m_on = 0;
		pCommandState->m_Info.m_repeats = 0;
		pCommandState->m_Info.m_last = 0;
		pCommandState->m_Info.m_repeated = false;
	}
}


void TCommandManager::BindToStream(ICharacter* pPlayer, INPUT_STREAM stream)
{
	if (stream == INPUT_STREAM_INVALID)
	{

		if (pPlayer->inputId != INPUT_STREAM_INVALID && m_InputStream[pPlayer->inputId])
			m_InputStream[pPlayer->inputId]->m_pConsumer = 0;
		pPlayer->inputId = INPUT_STREAM_INVALID;
		return;
	}



	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		if (m_InputStream[i] && m_InputStream[i]->m_pConsumer == pPlayer)
		{
			m_InputStream[i]->m_pConsumer = 0;
			break;
		}
	}


	if (!m_InputStream[stream])
	{
		m_InputStream[stream] = new TInputStream;
	}



	m_InputStream[stream]->m_pConsumer = pPlayer;
	pPlayer->inputId = stream;
}








































void TCommandManager::FlushStream(INPUT_STREAM stream, bool fBlock) // NONMATCHING: stream flush loop is one instruction short
{
	if (stream < 0 || stream >= INPUT_STREAM_COUNT)
		return;

	TInputStream* pInputStream = m_InputStream[stream];

	if (!pInputStream)
		return;


	TCommandBinding* Index = pInputStream->m_CommandBinds.Begin();

	TCommandBinding* End = pInputStream->m_CommandBinds.End();

	while (Index != End)
	{
		Index->m_BoundCommandState.m_quadData = 0;
		Index->m_BoundCommandStateBuffered.m_quadData = 0;
		++Index;
	}
	for (int i = 0; i < COMMAND_COUNT; ++i)
	{
		TCommandStateContainer& CommandMap = pInputStream->m_CommandBindsIndex[i];
		CommandMap.m_CommandState.m_quadData = 0;

		TCommandFrame* pCommandFrame = CommandMap.m_CommandFrame;

		for (int j = 0; j < MAX_INPUT_FRAMES; ++j)
		{
			pCommandFrame->m_CommandState.m_quadData = 0;
			++pCommandFrame;
		}
	}
	if (fBlock)
		g_pGInterface->pInput->BlockAllDevicesUntilRelease(INPUT_DEVICE_INVALID);
}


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









void TCommandManager::TickRumble() // NONMATCHING: rumble selection and sorting differ
{




	bool rumbleState = IStandard->base.pIF->pDynamicParams->rumble;
	if (m_lastRumbleState != rumbleState)
	{

		m_lastRumbleState = rumbleState;
		if (!rumbleState)
		{

			for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
			{
				if (m_InputStream[i])
					g_pGInterface->pInput->SetMotorSpeed(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID, 0.0f, 0.0f);
			}
			return;
		}
	}
	float currentGameSpeed = TGO::IsGameFrozen() ? 0.0f : 1.0f;

	if (currentGameSpeed == 0.0f && m_lastGameSpeed != 0.0f)
	{
		for (int n = 0; n < m_dEffects.Length(); ++n)
			m_dEffects[n]->m_bPaused = true;
	}
	else if (currentGameSpeed != 0.0f && m_lastGameSpeed == 0.0f)
	{
		for (int n = 0; n < m_dEffects.Length(); ++n)
			m_dEffects[n]->m_bPaused = false;
	}
	m_lastGameSpeed = currentGameSpeed;

	if (m_dEffects.Length() != 0)
	{

		for (int i = 0; i < m_dEffects.Length(); ++i)
		{
			if (!m_dEffects[i]->Tick())
			{
				delete m_dEffects[i];
				m_dEffects.Remove(i--);
				continue;
			}
			m_dEffects[i]->ApplyEnvelope();
			m_dEffects[i]->ComputeForce();
		}
	}

	TArray<TRumble*> dTemp;

	if (!TGO::GetPlayer())
	{

		for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
		{
			if (!m_InputStream[i])
				continue;

			m_InputStream[i]->m_fRumbling = false;

			for (int x = 0; x < m_dEffects.Length(); ++x)
			{
				if (m_dEffects[x]->m_bPaused)
					continue;

				if (m_dEffects[x]->m_stream == i)
				{
					m_InputStream[i]->m_fRumbling = true;
					dTemp.Add(m_dEffects[x]);
				}
			}
			if (dTemp.Length() != 0)
			{
				dTemp.Sort(SortEffectsByForce);
				dTemp[0]->Play();
			}
			else
			{

				g_pGInterface->pInput->SetMotorSpeed(m_InputStream[i]->m_device, m_InputStream[i]->m_bDevID, 0.0f, 0.0f);
			}
		}
	}
	else
	{
		static int tempHack = 0;
		for (int curStream = 0; curStream < INPUT_STREAM_COUNT; ++curStream)
		{
			int useRumble = 0;
			if (!m_InputStream[curStream])
				continue;


			if (m_dEffects.Length() != 0)
			{

				m_dEffects.Sort(SortEffectsByForce);

				while (useRumble < m_dEffects.Length())
				{
					if (m_dEffects[useRumble]->m_bPaused || m_dEffects[useRumble]->m_bDevID != m_InputStream[curStream]->m_bDevID || m_dEffects[useRumble]->m_device != m_InputStream[curStream]->m_device)


						useRumble++;
					else
						break;
				}
			}

			if (useRumble < m_dEffects.Length())
			{
				m_dEffects[useRumble]->Play();



				m_InputStream[m_dEffects[useRumble]->m_stream]->m_fRumbling = true;
			}
			else
			{

				if (!m_InputStream[curStream] || !m_InputStream[curStream]->m_fRumbling)
					continue;

				if (g_pGInterface->pInput->SetMotorSpeed(m_InputStream[curStream]->m_device, m_InputStream[curStream]->m_bDevID, 0.0f, 0.0f))
					m_InputStream[curStream]->m_fRumbling = false;
			}
		}








		if (TGO::GetPlayer())
		{
			INPUT_STREAM playerInputStream = static_cast<INPUT_STREAM>(static_cast<ICharacter*>(TGO::GetPlayer())->inputId);
			if (playerInputStream >= 0 && playerInputStream < INPUT_STREAM_COUNT && m_InputStream[playerInputStream])
			{

				tempHack++;
				if (tempHack > 30)
				{
					tempHack = 0;
					if (!m_InputStream[playerInputStream]->m_fRumbling)
						g_pGInterface->pInput->SetMotorSpeed(m_InputStream[playerInputStream]->m_device, m_InputStream[playerInputStream]->m_bDevID, 0.0f, 0.0f);
				}
			}
		}


	}
}






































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














































































































































































































































































































































































































































































































































































































































// void TRumble::Init() // NONMATCHING: needs public TIF_Input::m_motorScale in input.h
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

void TRumble::Play()
{






	float rMotor1 = m_rForce, rMotor2 = m_rForce;

	if (m_rPan > 0.0f)
		rMotor1 *= 1.0f - m_rPan;
	if (m_rPan < 0.0f)
		rMotor2 *= 1.0f + m_rPan;

	g_pGInterface->pInput->SetMotorSpeed(m_device, m_bDevID, rMotor1, rMotor2);
}



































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



void TRumbleRecorded::Play() { g_pGInterface->pInput->SetMotorSpeed(m_device, m_bDevID, m_readLeft, m_readRight); }





bool TRumbleRecorded::Tick() // NONMATCHING: fade calculations reuse elapsed time across comparisons
{
	m_timeElapsed += TTickTime::m_tickTime;
	bool bReturn = static_cast<IRumbleRecorder*>(IRumbleRecorder::GetSingleton())->Read(m_index, m_timeElapsed, m_timeToPlay, m_readLeft, m_readRight);

	float percent = 1.0f;

	if (m_timeElapsed < m_fadeUpTime)
		percent = m_timeElapsed / m_fadeUpTime;

	if (m_timeElapsed > m_timeToPlay - m_fadeDownTime)
		percent = 1.0f - (m_timeToPlay - m_timeElapsed) / m_fadeDownTime;

	percent = MClamp(percent, 0.0f, 1.0f);

	if (m_rumbleSource && m_range > 0.0f)
	{
		IObject* pRumbleSource = TGO::GetObject(m_rumbleSource);
		if (pRumbleSource && TGO::GetPlayer())
		{

			float playerRange = (TGO::GetPlayer()->Mtx_GetPosition() - pRumbleSource->Mtx_GetPosition()).Length();
			if (playerRange > m_range)
				percent = 0.0f;
			else if (playerRange > 0.5f * m_range)
			{
				float r = m_range - 0.5f * m_range;
				float d = playerRange - 0.5f * m_range;
				float factor = d / r;
				percent *= 1.0f - factor;
			}



		}
		else
		{
			m_rumbleSource = 0;
		}
	}

	m_readLeft *= percent;
	m_readRight *= percent;

	m_rForce = MMax(m_readLeft, m_readRight);

	return bReturn;
}







































































































inline void TCommandManager::SetDeadZone(float DeadZone)
{
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		TInputStream* stream = m_InputStream[i];
		if (stream && stream->m_device != INPUT_DEVICE_INVALID && stream->m_bDevID != INVALID_DEVICE_ID)
			if (TInputDevice* device = g_pGInterface->pInput->GetDevice(stream->m_device, stream->m_bDevID))
				device->SetDeadZone(DeadZone);
	}
}

inline void TCommandManager::SetSaturationZone(float SaturationZone)
{
	for (int i = 0; i < INPUT_STREAM_COUNT; ++i)
	{
		TInputStream* stream = m_InputStream[i];
		if (stream && stream->m_device != INPUT_DEVICE_INVALID && stream->m_bDevID != INVALID_DEVICE_ID)
			if (TInputDevice* device = g_pGInterface->pInput->GetDevice(stream->m_device, stream->m_bDevID))
				device->SetSaturationZone(SaturationZone);
	}
}

void TCommandManager::SetSaturationZone(void* pFloat) // NONMATCHING: saturation update callback is one instruction longer

{
	if (!pFloat)
		return;
	float SaturationZone = *static_cast<float*>(pFloat);

	static_cast<TCommandManager*>(GetSingleton())->SetSaturationZone(SaturationZone);
}


void TCommandManager::SetDeadZone(void* pFloat) // NONMATCHING: dead zone callback is one instruction longer

{
	if (!pFloat)
		return;
	float DeadZone = *static_cast<float*>(pFloat);

	static_cast<TCommandManager*>(GetSingleton())->SetDeadZone(DeadZone);
}
