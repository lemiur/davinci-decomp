#ifndef COMMANDMANAGER_H
#define COMMANDMANAGER_H

#include "IObject.h"
#include "input.h"

enum INPUT_STREAM { INPUT_STREAM_INVALID = -1, INPUT_STREAM_COUNT = 4 };
enum COMMAND { COMMAND_INVALID = -1, COMMAND_COUNT = 70 };

#include "eetypes.h"

class TBindingInfo
{
public:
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

class TCommandBinding
{
public:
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
	TCommandStateContainer();
	unsigned char m_CommandStateIndex[4];
	TCommandState m_CommandState;
	TCommandFrame m_CommandFrame[MAX_INPUT_FRAMES];
};

class TInputStream
{
public:
	bool m_fBufferedTriggerThisFrame;
	bool m_fUnbufferedTriggerThisFrame;
	bool m_fRumbling;
	bool m_CommandLocks[70];
	bool m_buttonIgnore[70];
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

class TCommandConfigRecord
{
public:
	TCommandConfigRecord(COMMAND cmd, INPUT_DEVICE device, INPUT_OBJECT inputObj, unsigned char binding,
		float minRange, float maxRange, float scalar)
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

	bool GetCommandState(INPUT_STREAM stream, TCommandState** ppcs, COMMAND command, bool fBuffered, unsigned int ulBackTicks);
	unsigned int CommandOn(INPUT_STREAM stream, COMMAND command, bool fBuffered, unsigned int ulBackTicks);
	float CommandAmount(INPUT_STREAM stream, COMMAND command, bool fBuffered, unsigned int ulBackTicks);
	bool StopRumble(INPUT_STREAM stream, const char* pName);
	void StopAllRumble();
	bool CommandWasOn(INPUT_STREAM stream, COMMAND Command, bool Buffered, unsigned int BackTicks);
	PROPERTY_RTTI(TCommandManager, IObject) virtual bool IsEditorType() const { return false; }
	TCommandManager();
	virtual ~TCommandManager();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	static IInstance* GetSingleton();
	void Tick();
	void TickRumble();
	void UpdateBufferedCommands();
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
