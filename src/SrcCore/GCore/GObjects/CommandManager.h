#ifndef COMMANDMANAGER_H
#define COMMANDMANAGER_H

#include "IObject.h"
#include "input.h"
#include "stdMemory.h"
#include "bindstrings.h"


#include "eetypes.h"
#include "StdMathTrig.h"
class TBindingInfo
{
public:
	TBindingInfo(INPUT_DEVICE device = INPUT_DEVICE_INVALID, unsigned char deviceID = INVALID_DEVICE_ID,
		INPUT_OBJECT object = INPUT_OBJECT_INVALID, unsigned char binding = 0)
		: m_Device(device), m_DeviceID(deviceID), m_InputObject(object), m_InputBinding(binding) {}

	unsigned char m_Device;
	unsigned char m_DeviceID;
	unsigned char m_InputObject;
	unsigned char m_InputBinding;
};


union TCommandState
{
	u_long128 m_quadData;
	struct
	{
		unsigned int m_last;
		unsigned short m_on;
		unsigned short m_off;
		unsigned short m_repeats;
		bool m_repeated;
		unsigned char m_device;
		float m_value;
	} m_Info;

	TCommandState()
	{
		m_Info.m_last = 0;
		m_Info.m_on = 0;
		m_Info.m_off = 0;
		m_Info.m_repeats = 0;
		m_Info.m_repeated = false;
		m_Info.m_device = INVALID_DEVICE_ID;
		m_Info.m_value = 0.0f;
	}
};

class TCommandConfigRecord
{
public:
	TCommandConfigRecord() {}
	TCommandConfigRecord(COMMAND cmd, INPUT_DEVICE device, INPUT_OBJECT inputObj, unsigned char binding, float minRange, float maxRange, float scalar)
		: m_cmd(cmd), m_device(device), m_inputObj(inputObj), m_binding(binding),
		  m_minRange(minRange), m_maxRange(maxRange), m_scalar(scalar) {}

	COMMAND m_cmd;
	INPUT_DEVICE m_device;
	INPUT_OBJECT m_inputObj;
	unsigned char m_binding;
	float m_minRange;
	float m_maxRange;
	float m_scalar;
};

class TCommandBinding
{
public:
	TCommandBinding() : m_MinRange(0), m_MaxRange(0), m_Scaler(1) {}

	TCommandBinding(const TCommandConfigRecord& config, unsigned char bDevID)
		: m_MinRange(config.m_minRange), m_MaxRange(config.m_maxRange), m_Scaler(config.m_scalar),
		  m_BindingInfo(config.m_device, bDevID, config.m_inputObj, config.m_binding) {}

	bool IsValid(float value) const
	{
		return value != 0.0f && MAbs(value) > 0.0001f && value >= m_MinRange && value <= m_MaxRange;
	}


	bool operator==(const TCommandBinding& other) const
	{
		return m_BindingInfo.m_DeviceID == other.m_BindingInfo.m_DeviceID &&
			m_BindingInfo.m_InputBinding == other.m_BindingInfo.m_InputBinding &&
			m_BindingInfo.m_Device == other.m_BindingInfo.m_Device &&
			m_BindingInfo.m_InputObject == other.m_BindingInfo.m_InputObject &&
			m_MinRange == other.m_MinRange && m_MaxRange == other.m_MaxRange && m_Scaler == other.m_Scaler;
	}

	float m_MinRange;
	float m_MaxRange;
	float m_Scaler;
	TBindingInfo m_BindingInfo;
	TCommandState m_BoundCommandState;
	TCommandState m_BoundCommandStateBuffered;
};

class TCommandFrame
{
public:
	TCommandState m_CommandState;
};

class TCommandStateContainer
{
public:
	enum { MAX_BINDINGS = 4 };
	unsigned char m_CommandStateIndex[MAX_BINDINGS];
	TCommandState m_CommandState;
	TCommandFrame m_CommandFrame[MAX_INPUT_FRAMES];
};

class TInputStream
{
public:
	TInputStream()
		: m_fBufferedTriggerThisFrame(false), m_fUnbufferedTriggerThisFrame(false), m_fRumbling(false),
		  m_bDevID(INVALID_DEVICE_ID), m_rLastUnbufferedTriggerTime(0), m_rLastBufferedTriggerTime(0),
		  m_device(INPUT_DEVICE_INVALID), m_pConsumer(0)
	{
		MemSet(m_CommandLocks, 0, sizeof(m_CommandLocks));
		for (int i = 0; i < COMMAND_COUNT; ++i)
		{
			m_buttonIgnore[i] = false;
			for (int j = 0; j < TCommandStateContainer::MAX_BINDINGS; ++j)
				m_CommandBindsIndex[i].m_CommandStateIndex[j] = 0xff;
		}
	}

	int AddBinding(const TCommandBinding& binding)
	{
		int index = -1;
		for (int i = 0; i < m_CommandBinds.Length(); ++i)
			if (binding == m_CommandBinds[i])
			{
				index = i;
				break;
			}
		if (index == -1)
			index = m_CommandBinds.Add(binding);
		return index;
	}


	bool m_fBufferedTriggerThisFrame;
	bool m_fUnbufferedTriggerThisFrame;
	bool m_fRumbling;
	bool m_CommandLocks[COMMAND_COUNT];
	bool m_buttonIgnore[COMMAND_COUNT];
	unsigned char m_bDevID;
	float m_rLastUnbufferedTriggerTime;
	float m_rLastBufferedTriggerTime;
	INPUT_DEVICE m_device;
	IObject* m_pConsumer;
	TArray<TCommandBinding> m_CommandBinds;
	TCommandStateContainer m_CommandBindsIndex[COMMAND_COUNT];
	float m_StickAngle[MAX_INPUT_FRAMES];
	float m_StickSpeed[MAX_INPUT_FRAMES];
};

class TRumble;
class TInputFrame;
































































































































































































































































































































class TCommandManager : public IObject
{
public:
	int GetFrameIndex(int offset) const
	{
		int index = m_ulFrame;
		if (!offset)
			return index;
		index = (index + offset) % MAX_INPUT_FRAMES;

		if (index < 0)
			index += MAX_INPUT_FRAMES;
		return index;
	}
	unsigned int CommandTaps(INPUT_STREAM stream, COMMAND Command, int HoldTicks, int ReleaseTicks, int TickBegin, bool CountHeldButton, int FrameOffset);
	TCommandState& GetCommandState(INPUT_STREAM stream, COMMAND command, bool fBuffered, unsigned int ulBackTicks)
	{
		TCommandStateContainer& CommandMap = m_InputStream[stream]->m_CommandBindsIndex[command];
		return fBuffered ? CommandMap.m_CommandFrame[GetFrameIndex(-(int)ulBackTicks)].m_CommandState : CommandMap.m_CommandState;
	}
	void BindToStream(ICharacter* pPlayer, INPUT_STREAM stream);
	bool GetCommandState(INPUT_STREAM stream, TCommandState** ppcs, COMMAND command, bool fBuffered, unsigned int ulBackTicks);
	unsigned int CommandOn(INPUT_STREAM stream, COMMAND command, bool fBuffered, unsigned int ulBackTicks);
	float CommandAmount(INPUT_STREAM stream, COMMAND command, bool fBuffered, unsigned int ulBackTicks);
	bool StopRumble(INPUT_STREAM stream, const char* pName);
	void StopAllRumble();
	bool CommandWasOn(INPUT_STREAM stream, COMMAND Command, bool Buffered, unsigned int BackTicks);
	PROPERTY_RTTI(TCommandManager, IObject) virtual bool IsEditorType() const { return false; }
	void Update();
	void UpdateCommands();
	bool GenericTrigger(TInputStream* pStream, TCommandBinding& CommandBinding, const TInputFrame& frame, TCommandState* pCommandState);
	void LockInputStream(INPUT_STREAM stream, bool lock, bool blockUntilRelease, const char*);
	void UpdateCommandState(TCommandState* pCommandState, bool fOn, unsigned int ClockStamp);
	void FlushStream(INPUT_STREAM stream, bool fBlock);
	TCommandManager();
	virtual ~TCommandManager();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	static IInstance* GetSingleton();
	void Tick();
	bool PlayRumble(INPUT_STREAM stream, TRumble* pRumble);
	bool GetActive(INPUT_STREAM stream);
	static void SetDeadZone(void* pFloat);
	static void SetSaturationZone(void* pFloat);
	void SetDeadZone(float DeadZone);
	void SetSaturationZone(float SaturationZone);
	void TickRumble();
	void UpdateBufferedCommands();
	void UpdateStickAngle(TInputStream* pStream);
	bool StringToInputDevice(INPUT_DEVICE* pid, const char* pszBuf);
	bool StringToCommand(COMMAND* pcmd, const char* pszBuf);
	bool StringToBindTarget(unsigned char* pbBind, INPUT_OBJECT* pObject, INPUT_DEVICE device, const char* pszBuf);
	void SetConfigBinding(int deviceUID, int configID, COMMAND cmd, INPUT_DEVICE device, INPUT_OBJECT inputObj, unsigned char binding, float minRange, float maxRange, float scalar);
	void LockCommand(INPUT_STREAM stream, COMMAND command, bool fLock);
	void IgnoreCommandUntilRelease(INPUT_STREAM stream, COMMAND command, bool ignore);
	void SetStreamDeviceID(INPUT_STREAM stream, INPUT_DEVICE device, unsigned char bDevID);
	void AddBinding(INPUT_STREAM stream, COMMAND command, INPUT_DEVICE device, unsigned char bDevID, INPUT_OBJECT object, unsigned char bBinding, float rMinRange, float rMaxRange, float rScaler);
	void SetBinding(INPUT_STREAM stream, COMMAND command, INPUT_DEVICE device, unsigned char bDevID, INPUT_OBJECT object, unsigned char bBinding, float rMinRange, float rMaxRange, float rScaler, bool add);
	bool GetStreamDeviceInfo(INPUT_STREAM stream, INPUT_DEVICE* pDevice, unsigned char* pbDevID);
	void ActivateConfig(INPUT_STREAM inputStream, int deviceUID, int configID);
	bool m_lastRumbleState;
	unsigned int m_ulFrame;
	TInputStream* m_InputStream[4];
	TArray<TRumble*> m_dEffects;
	unsigned int m_ulInputFrames;
	unsigned int m_ulInputFramesUsed;
	TInputFrame* m_rgFrames;
	float m_rRepeatDelay;
	float m_rRepeatRate;
	float m_lastGameSpeed;
	TCommandState m_BlankCommandState;
	TArray<TCommandConfigRecord> m_bindConfigs[5][10];
};

class TRumble
{
public:
	INPUT_DEVICE m_device;
	unsigned char m_bDevID;
	INPUT_STREAM m_stream;
	float m_rForce;
	float m_rMag;
	float m_rMotor1;
	float m_rMotor2;
	unsigned int m_ulAttackStep;
	unsigned int m_ulFadeStep;
	float m_rMagnitude;
	float m_rPan;
	unsigned int m_ulDuration;
	unsigned int m_ulSamplePeriod;
	float m_rAttackLevel;
	unsigned int m_ulAttackTime;
	float m_rFadeLevel;
	unsigned int m_ulFadeTime;
	TString m_name;
	bool m_bPaused;
	virtual bool Tick();
	virtual void Init();
	virtual void Play();
	virtual void ApplyEnvelope();
	virtual void ComputeForce() = 0;
	TRumble()
		: m_device(INPUT_DEVICE_INVALID), m_stream(INPUT_STREAM_INVALID),
		  m_rForce(0.0f), m_rMag(0.0f), m_rMotor1(0.0f), m_rMotor2(0.0f),
		  m_ulAttackStep(0), m_ulFadeStep(0), m_rMagnitude(0.0f), m_rPan(0.0f),
		  m_ulDuration(0), m_ulSamplePeriod(1), m_rAttackLevel(0.0f),
		  m_ulAttackTime(0), m_rFadeLevel(0.0f), m_ulFadeTime(0), m_bPaused(false)
	{
	}

	float GetForce() const { return m_rForce; }
};
class TRumbleRecorded : public TRumble
{
public:
	virtual bool Tick();
	virtual void Play();
	virtual void ComputeForce();
	int m_index;
	float m_readRight;
	float m_readLeft;
	float m_timeElapsed;
	float m_timeToPlay;
	float m_fadeUpTime;
	float m_fadeDownTime;
	int m_rumbleSource;
	bool m_bLoop;
	float m_range;
	TRumbleRecorded(const char* pName, int index, float time, float fadeUpTime, float fadeDownTime, bool bLoop, int rumbleSource, float range);
};

#endif
