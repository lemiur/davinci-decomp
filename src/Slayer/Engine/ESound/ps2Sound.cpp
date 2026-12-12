// ps2Sound.cpp -- SPU voices and streamed audio
#include "ps2Sound.h"
#include <sound.h>
#include "StdFileName.h"
#include "ps2StdFile.h"
#include "ps2_iop.h"
#include "StdMathTrig.h"
#include <stdlib.h>

float g_movieModeVolume;

const unsigned int MUSIC_SLOT = 0x80000040;

class TStreamInfo
{
public:
	unsigned int stream;
	SOUND_STREAM_INFO m_buffer;

	void Update(unsigned int channel)
	{
		stream = channel;
		SOUND_GetStreamInfo(stream, &m_buffer);
	}
	bool IsActive() const { return m_buffer.Status == 1 && m_buffer.Active != 0; }

	bool IsPlaying() const { return m_buffer.Status != 0; }
};

TStreamInfo streamInfo;

static inline float Min(float a, float b)
{
	if (b <= a)
		a = b;
	return a;
}

static inline float Max(float a, float b)
{
	if (!(b < a))
		a = b;
	return a;
}

static inline unsigned int StreamAddress(unsigned int stream)
{
	return 0x5040 + (stream - 1) * 0x4000;
}

static inline int FindFreeChannel(int first, int last)
{
	int channel = SOUND_FindFreeSPUChannel(first, last);
	if (CSoundBufferPS2::IsValidChannel(channel))
	{
		TSoundManager* manager = (TSoundManager*)GetSoundInterface(gI);
		for (int i = 0; i < manager->g_dSoundBuffers.Length(); i++)
		{
			CSoundBufferPS2* buffer = (CSoundBufferPS2*)manager->g_dSoundBuffers[i];
			if (buffer->m_channel == channel)
				buffer->Stop();
		}
	}
	return channel;
}

static inline bool IsZeroPosition(const TVector& pos)
{
	return pos.x == 0.0f && pos.y == 0.0f && pos.z == 0.0f;
}

static inline bool TransferSample(unsigned int source, unsigned int dest, unsigned int size)
{
	bool result = false;
	void* buffer = IopMemory_Alloc(size);
	if (buffer)
	{
		if (SOUND_TransferDataToIOP(source, (unsigned int)buffer, size, 1) >= 0)
		{
			SOUND_TransIOPToSPU((unsigned int)buffer, dest, size);
			SOUND_FlushIOPCommand(0);
			do
			{
				streamInfo.Update(0);
				SOUND_InitWaitUpdate();
				SOUND_SetWaitUpdate();
				while (SOUND_CheckForUpdate());
				SOUND_FlushIOPCommand(0);
				SOUND_CloseWaitUpdate();
			} while (streamInfo.m_buffer.UserTransferStatus);
			result = true;
		}
		IopMemory_Release(buffer);
	}
	return result;
}













// Dolby Pro Logic II left and right gains at each degree, including 360.
float PLII_Coeff[722] =
{
	0.707106769f, 0.707106769f,
	0.700909257f, 0.713250458f,
	0.694658399f, 0.719339788f,
	0.688354552f, 0.725374401f,
	0.681998372f, 0.731353700f,
	0.675590217f, 0.737277329f,
	0.669130623f, 0.743144810f,
	0.662620068f, 0.748955727f,
	0.656059027f, 0.754709601f,
	0.649448037f, 0.760405958f,
	0.642787635f, 0.766044438f,
	0.636078238f, 0.771624565f,
	0.629320383f, 0.777145982f,
	0.622514665f, 0.782608151f,
	0.615661502f, 0.788010776f,
	0.608761430f, 0.793353319f,
	0.601815045f, 0.798635483f,
	0.594822764f, 0.803856850f,
	0.587785244f, 0.809017003f,
	0.580702960f, 0.814115524f,
	0.573576450f, 0.819152057f,
	0.566406250f, 0.824126184f,
	0.559192896f, 0.829037547f,
	0.551936984f, 0.833885849f,
	0.544639051f, 0.838670552f,
	0.537299633f, 0.843391418f,
	0.529919267f, 0.848048091f,
	0.522498548f, 0.852640152f,
	0.515038073f, 0.857167304f,
	0.507538378f, 0.861629188f,
	0.500000000f, 0.866025388f,
	0.492423564f, 0.870355725f,
	0.484809607f, 0.874619722f,
	0.477158755f, 0.878817141f,
	0.469471574f, 0.882947564f,
	0.461748600f, 0.887010813f,
	0.453990489f, 0.891006529f,
	0.446197808f, 0.894934356f,
	0.438371152f, 0.898794055f,
	0.430511087f, 0.902585268f,
	0.422618270f, 0.906307817f,
	0.414693236f, 0.909961283f,
	0.406736642f, 0.913545430f,
	0.398749083f, 0.917060077f,
	0.390731126f, 0.920504868f,
	0.382683426f, 0.923879504f,
	0.374606580f, 0.927183867f,
	0.366501212f, 0.930417597f,
	0.358367950f, 0.933580399f,
	0.350207388f, 0.936672211f,
	0.342020154f, 0.939692616f,
	0.333806872f, 0.942641497f,
	0.325568140f, 0.945518553f,
	0.317304671f, 0.948323667f,
	0.309017003f, 0.951056540f,
	0.300705791f, 0.953716934f,
	0.292371690f, 0.956304729f,
	0.284015357f, 0.958819747f,
	0.275637358f, 0.961261690f,
	0.267238379f, 0.963630438f,
	0.258819044f, 0.965925813f,
	0.250380009f, 0.968147635f,
	0.241921902f, 0.970295727f,
	0.233445361f, 0.972369909f,
	0.224951059f, 0.974370062f,
	0.216439620f, 0.976296008f,
	0.207911685f, 0.978147626f,
	0.199367940f, 0.979924679f,
	0.190808997f, 0.981627166f,
	0.182235524f, 0.983254910f,
	0.173648179f, 0.984807730f,
	0.165047601f, 0.986285627f,
	0.156434461f, 0.987688363f,
	0.147809416f, 0.989015877f,
	0.139173105f, 0.990268052f,
	0.130526185f, 0.991444886f,
	0.121869341f, 0.992546141f,
	0.113203213f, 0.993571877f,
	0.104528464f, 0.994521916f,
	0.0958457515f, 0.995396197f,
	0.0871557444f, 0.996194720f,
	0.0784590989f, 0.996917307f,
	0.0697564706f, 0.997564077f,
	0.0610485412f, 0.998134792f,
	0.0523359552f, 0.998629510f,
	0.0436193869f, 0.999048233f,
	0.0348994955f, 0.999390841f,
	0.0261769481f, 0.999657333f,
	0.0174524058f, 0.999847710f,
	0.00872653536f, 0.999961913f,
	0.00000000f, 1.00000000f,
	-0.00872653536f, 0.999961913f,
	-0.0174524058f, 0.999847710f,
	-0.0261769481f, 0.999657333f,
	-0.0348994955f, 0.999390841f,
	-0.0436193869f, 0.999048233f,
	-0.0523359552f, 0.998629510f,
	-0.0610485412f, 0.998134792f,
	-0.0697564706f, 0.997564077f,
	-0.0784590989f, 0.996917307f,
	-0.0871557444f, 0.996194720f,
	-0.0958457515f, 0.995396197f,
	-0.104528464f, 0.994521916f,
	-0.113203213f, 0.993571877f,
	-0.121869341f, 0.992546141f,
	-0.130526185f, 0.991444886f,
	-0.139173105f, 0.990268052f,
	-0.147809416f, 0.989015877f,
	-0.156434461f, 0.987688363f,
	-0.165047601f, 0.986285627f,
	-0.173648179f, 0.984807730f,
	-0.182235524f, 0.983254910f,
	-0.190808997f, 0.981627166f,
	-0.199367940f, 0.979924679f,
	-0.207911685f, 0.978147626f,
	-0.216439620f, 0.976296008f,
	-0.224951059f, 0.974370062f,
	-0.233445361f, 0.972369909f,
	-0.241921902f, 0.970295727f,
	-0.250380009f, 0.968147635f,
	-0.258819044f, 0.965925813f,
	-0.267238379f, 0.963630438f,
	-0.275637358f, 0.961261690f,
	-0.284015357f, 0.958819747f,
	-0.292371690f, 0.956304729f,
	-0.300705791f, 0.953716934f,
	-0.309017003f, 0.951056540f,
	-0.317304671f, 0.948323667f,
	-0.325568140f, 0.945518553f,
	-0.333806872f, 0.942641497f,
	-0.342020154f, 0.939692616f,
	-0.350207388f, 0.936672211f,
	-0.358367950f, 0.933580399f,
	-0.366501212f, 0.930417597f,
	-0.374606580f, 0.927183867f,
	-0.382683426f, 0.923879504f,
	-0.390731126f, 0.920504868f,
	-0.398749083f, 0.917060077f,
	-0.406736642f, 0.913545430f,
	-0.414693236f, 0.909961283f,
	-0.422618270f, 0.906307817f,
	-0.430511087f, 0.902585268f,
	-0.438371152f, 0.898794055f,
	-0.446197808f, 0.894934356f,
	-0.453990489f, 0.891006529f,
	-0.461748600f, 0.887010813f,
	-0.469471574f, 0.882947564f,
	-0.477158755f, 0.878817141f,
	-0.484809607f, 0.874619722f,
	-0.492423564f, 0.870355725f,
	-0.500000000f, 0.866025388f,
	-0.507538378f, 0.861629188f,
	-0.515038073f, 0.857167304f,
	-0.522498548f, 0.852640152f,
	-0.529919267f, 0.848048091f,
	-0.537299633f, 0.843391418f,
	-0.544639051f, 0.838670552f,
	-0.551936984f, 0.833885849f,
	-0.559192896f, 0.829037547f,
	-0.566406250f, 0.824126184f,
	-0.573576450f, 0.819152057f,
	-0.580702960f, 0.814115524f,
	-0.587785244f, 0.809017003f,
	-0.594822764f, 0.803856850f,
	-0.601815045f, 0.798635483f,
	-0.608761430f, 0.793353319f,
	-0.615661502f, 0.788010776f,
	-0.622514665f, 0.782608151f,
	-0.629320383f, 0.777145982f,
	-0.636078238f, 0.771624565f,
	-0.642787635f, 0.766044438f,
	-0.649448037f, 0.760405958f,
	-0.656059027f, 0.754709601f,
	-0.662620068f, 0.748955727f,
	-0.669130623f, 0.743144810f,
	-0.675590217f, 0.737277329f,
	-0.681998372f, 0.731353700f,
	-0.688354552f, 0.725374401f,
	-0.694658399f, 0.719339788f,
	-0.700909257f, 0.713250458f,
	-0.707106769f, 0.707106769f,
	-0.713250458f, 0.700909257f,
	-0.719339788f, 0.694658399f,
	-0.725374401f, 0.688354552f,
	-0.731353700f, 0.681998372f,
	-0.737277329f, 0.675590217f,
	-0.743144810f, 0.669130623f,
	-0.748955727f, 0.662620068f,
	-0.754709601f, 0.656059027f,
	-0.760405958f, 0.649448037f,
	-0.766044438f, 0.642787635f,
	-0.771624565f, 0.636078238f,
	-0.777145982f, 0.629320383f,
	-0.782608151f, 0.622514665f,
	-0.788010776f, 0.615661502f,
	-0.793353319f, 0.608761430f,
	-0.798635483f, 0.601815045f,
	-0.803856850f, 0.594822764f,
	-0.809017003f, 0.587785244f,
	-0.814115524f, 0.580702960f,
	-0.819152057f, 0.573576450f,
	-0.824126184f, 0.566406250f,
	-0.829037547f, 0.559192896f,
	-0.833885849f, 0.551936984f,
	-0.838670552f, 0.544639051f,
	-0.843391418f, 0.537299633f,
	-0.848048091f, 0.529919267f,
	-0.852640152f, 0.522498548f,
	-0.857167304f, 0.515038073f,
	-0.861629188f, 0.507538378f,
	-0.866025388f, 0.500000000f,
	-0.870355725f, 0.492423564f,
	-0.874619722f, 0.484809607f,
	-0.878817141f, 0.477158755f,
	-0.882947564f, 0.469471574f,
	-0.887010813f, 0.461748600f,
	-0.891006529f, 0.453990489f,
	-0.894934356f, 0.446197808f,
	-0.898794055f, 0.438371152f,
	-0.902585268f, 0.430511087f,
	-0.906307817f, 0.422618270f,
	-0.909961283f, 0.414693236f,
	-0.913545430f, 0.406736642f,
	-0.917060077f, 0.398749083f,
	-0.920504868f, 0.390731126f,
	-0.923879504f, 0.382683426f,
	-0.927183867f, 0.374606580f,
	-0.930417597f, 0.366501212f,
	-0.933580399f, 0.358367950f,
	-0.936672211f, 0.350207388f,
	-0.939692616f, 0.342020154f,
	-0.942641497f, 0.333806872f,
	-0.945518553f, 0.325568140f,
	-0.948323667f, 0.317304671f,
	-0.951056540f, 0.309017003f,
	-0.953716934f, 0.300705791f,
	-0.956304729f, 0.292371690f,
	-0.958819747f, 0.284015357f,
	-0.961261690f, 0.275637358f,
	-0.963630438f, 0.267238379f,
	-0.965925813f, 0.258819044f,
	-0.968147635f, 0.250380009f,
	-0.970295727f, 0.241921902f,
	-0.972369909f, 0.233445361f,
	-0.974370062f, 0.224951059f,
	-0.976296008f, 0.216439620f,
	-0.978147626f, 0.207911685f,
	-0.979924679f, 0.199367940f,
	-0.981627166f, 0.190808997f,
	-0.983254910f, 0.182235524f,
	-0.984807730f, 0.173648179f,
	-0.986285627f, 0.165047601f,
	-0.987688363f, 0.156434461f,
	-0.989015877f, 0.147809416f,
	-0.990268052f, 0.139173105f,
	-0.991444886f, 0.130526185f,
	-0.992546141f, 0.121869341f,
	-0.993571877f, 0.113203213f,
	-0.994521916f, 0.104528464f,
	-0.995396197f, 0.0958457515f,
	-0.996194720f, 0.0871557444f,
	-0.996917307f, 0.0784590989f,
	-0.997564077f, 0.0697564706f,
	-0.998134792f, 0.0610485412f,
	-0.998629510f, 0.0523359552f,
	-0.999048233f, 0.0436193869f,
	-0.999390841f, 0.0348994955f,
	-0.999657333f, 0.0261769481f,
	-0.999847710f, 0.0174524058f,
	-0.999961913f, 0.00872653536f,
	-1.00000000f, 0.00000000f,
	-0.999961913f, -0.00872653536f,
	-0.999847710f, -0.0174524058f,
	-0.999657333f, -0.0261769481f,
	-0.999390841f, -0.0348994955f,
	-0.999048233f, -0.0436193869f,
	-0.998629510f, -0.0523359552f,
	-0.998134792f, -0.0610485412f,
	-0.997564077f, -0.0697564706f,
	-0.996917307f, -0.0784590989f,
	-0.996194720f, -0.0871557444f,
	-0.995396197f, -0.0958457515f,
	-0.994521916f, -0.104528464f,
	-0.993571877f, -0.113203213f,
	-0.992546141f, -0.121869341f,
	-0.991444886f, -0.130526185f,
	-0.990268052f, -0.139173105f,
	-0.989015877f, -0.147809416f,
	-0.987688363f, -0.156434461f,
	-0.986285627f, -0.165047601f,
	-0.984807730f, -0.173648179f,
	-0.983254910f, -0.182235524f,
	-0.981627166f, -0.190808997f,
	-0.979924679f, -0.199367940f,
	-0.978147626f, -0.207911685f,
	-0.976296008f, -0.216439620f,
	-0.974370062f, -0.224951059f,
	-0.972369909f, -0.233445361f,
	-0.970295727f, -0.241921902f,
	-0.968147635f, -0.250380009f,
	-0.965925813f, -0.258819044f,
	-0.963630438f, -0.267238379f,
	-0.961261690f, -0.275637358f,
	-0.958819747f, -0.284015357f,
	-0.956304729f, -0.292371690f,
	-0.953716934f, -0.300705791f,
	-0.951056540f, -0.309017003f,
	-0.948323667f, -0.317304671f,
	-0.945518553f, -0.325568140f,
	-0.942641497f, -0.333806872f,
	-0.939692616f, -0.342020154f,
	-0.936672211f, -0.350207388f,
	-0.933580399f, -0.358367950f,
	-0.930417597f, -0.366501212f,
	-0.927183867f, -0.374606580f,
	-0.923879504f, -0.382683426f,
	-0.920504868f, -0.390731126f,
	-0.917060077f, -0.398749083f,
	-0.913545430f, -0.406736642f,
	-0.909961283f, -0.414693236f,
	-0.906307817f, -0.422618270f,
	-0.902585268f, -0.430511087f,
	-0.898794055f, -0.438371152f,
	-0.894934356f, -0.446197808f,
	-0.891006529f, -0.453990489f,
	-0.887010813f, -0.461748600f,
	-0.882947564f, -0.469471574f,
	-0.878817141f, -0.477158755f,
	-0.874619722f, -0.484809607f,
	-0.870355725f, -0.492423564f,
	-0.866025388f, -0.500000000f,
	-0.861629188f, -0.507538378f,
	-0.857167304f, -0.515038073f,
	-0.852640152f, -0.522498548f,
	-0.848048091f, -0.529919267f,
	-0.843391418f, -0.537299633f,
	-0.838670552f, -0.544639051f,
	-0.833885849f, -0.551936984f,
	-0.829037547f, -0.559192896f,
	-0.824126184f, -0.566406250f,
	-0.819152057f, -0.573576450f,
	-0.814115524f, -0.580702960f,
	-0.809017003f, -0.587785244f,
	-0.803856850f, -0.594822764f,
	-0.798635483f, -0.601815045f,
	-0.793353319f, -0.608761430f,
	-0.788010776f, -0.615661502f,
	-0.782608151f, -0.622514665f,
	-0.777145982f, -0.629320383f,
	-0.771624565f, -0.636078238f,
	-0.766044438f, -0.642787635f,
	-0.760405958f, -0.649448037f,
	-0.754709601f, -0.656059027f,
	-0.748955727f, -0.662620068f,
	-0.743144810f, -0.669130623f,
	-0.737277329f, -0.675590217f,
	-0.731353700f, -0.681998372f,
	-0.725374401f, -0.688354552f,
	-0.719339788f, -0.694658399f,
	-0.713250458f, -0.700909257f,
	-0.707106769f, -0.707106769f,
};





void L_GetPLIICoeff(TVector v1, TVector v2, unsigned int& angle, bool& phase, float& l, float& r) // NONMATCHING: needs inline Normalize, Dot and Cross in ps2StdMathVector.h
{
	v1.y = v2.y = 0.0f;
	if (!v1.Normalize() || !v2.Normalize())
	{
		l = PLII_Coeff[0];
		r = PLII_Coeff[1];
		return;
	}


	float a = 57.29578f * MACos(Dot(v1, v2));

	if (Dot(v2, Cross(v1, g_vY)) >= 0.0f)
		a = 360.0f - a;

	unsigned int newAngle = (unsigned int)a % 360;

	if (abs((int)(newAngle - angle)) > 180)
		phase = !phase;

	angle = newAngle;
	if (phase)
	{
		newAngle = 360 - newAngle;
		l = PLII_Coeff[2 * newAngle + 1];
		r = PLII_Coeff[2 * newAngle];
	}
	else
	{
		newAngle *= 2;
		l = PLII_Coeff[newAngle];
		r = PLII_Coeff[newAngle + 1];
	}

}














































































































CSoundBufferPS2::~CSoundBufferPS2()
{
}




unsigned int CSoundBufferPS2::GetSoundBufferFlags() { return 0; }



void CSoundBufferPS2::ReleaseSoundBuffer() { Stop(); }



void CSoundBufferPS2::Stop() // NONMATCHING: channel range check allocates v1 and a0 in reverse order
{
	if (IsValidChannel(m_channel))
	{
		SOUND_SetChannelVolumeSmooth(m_channel, 0, 0);
		SOUND_StopSound(m_channel);
		m_channel = -1;
	}

}




bool CSoundBufferPS2::CreateSoundBuffer() { return true; }

bool CSoundBufferPS2::Play() // NONMATCHING: needs TEInterface::pSound in EEngine
{
	m_channel = FindFreeChannel(35, 47);
	if (IsValidChannel(m_channel))
	{
		SOUND_PlaySFXLoop(m_pSample->m_ID, m_channel, 0, 0, SOUND_HzToSPU(m_fPitch * m_pSample->m_rate), 0, 0, !m_bLooping);
		SOUND_SetChannelEffectOff(m_channel);
		Commit();

		return true;
	}


	return false;


}

float CSoundBufferPS2::GetPosition()
{
	return 0.0f;
}

bool CSoundBufferPS2::GetStatus() // NONMATCHING: short circuit does not preserve the status result in s0
{
	return IsValidChannel(m_channel) && SOUND_GetKeyStatus(m_channel);
}

void CSoundBufferPS2::Commit()
{
	if (IsValidChannel(m_channel))
	{
		float fVolume = GetVolume();

		m_iLogVolume = SPU_MAX_VOLUME * fVolume;
		SOUND_SetChannelVolumeSmooth(m_channel, m_iLogVolume, m_iLogVolume);
		SOUND_SetChannelPitch(m_channel, SOUND_HzToSPU(m_fPitch * m_pSample->m_rate));
	}
}

bool CSoundBufferPS2::Freeze(bool bFreeze)
{
	if (IsValidChannel(m_channel))
	{

		if (bFreeze)
			SOUND_PauseSPUChannels(m_channel, m_channel);
		else
			SOUND_ResumeSPUChannels(m_channel, m_channel);
	}
	return true;
}

TString CSoundBufferPS2::QueryDebugInfo()
{
	TString name = m_pSample->m_name;
	name.Path_GetName();
	return TString("2[ID:%2d CH:%2d LP:%d VL:%4X] %s", m_pSample->m_ID, m_channel, m_bLooping, m_iLogVolume, *name);
}























CMusicBufferPS2::~CMusicBufferPS2()
{
}

void CMusicBufferPS2::Stop() // NONMATCHING: channel range check allocates v1 and a0 in reverse order
{
	if (IsValidChannel(m_channel))
	{
		SetVolume(0);
		SOUND_StopStream(m_stream);
		SOUND_StopSound(m_channel);
		SOUND_StopSound(m_channel + 1);
		FlushIOPCommand(0);
		m_channel = m_stream = -1;
	}

}

bool CMusicBufferPS2::Play() // NONMATCHING: needs TEInterface::pSound in EEngine
{

	for (unsigned int i = 1; i < 6; i += 2)
	{
		m_channel = FindFreeChannel(24 + i, 24 + i);
		if (IsValidChannel(m_channel))
			break;
	}
	if (IsValidChannel(m_channel))
	{
		m_stream = m_channel - 24;
		SOUND_SetFileOffsetAndPlaySize(m_pSample->m_ID, m_pSample->m_offset, m_pSample->m_iLength);


		SOUND_PlayStream(m_pSample->m_ID, m_stream, m_channel, 0, 0, SOUND_HzToSPU(m_pSample->m_rate), !m_bLooping, 47, 31);


		SOUND_SetStreamParent_Int(m_stream, 0, 0x8000);


		SOUND_SetStreamChild_Int(m_stream + 1, m_stream, m_channel + 1, 1, 0, 0, StreamAddress(m_stream + 1));



		return true;
	}


	return false;


}

float CMusicBufferPS2::GetPosition()
{
	return tracker.GetPosition(m_pSample->GetLength());
}

bool CMusicBufferPS2::GetStatus()
{
	if (!IsValidChannel(m_channel))
		return false;
	streamInfo.Update(m_stream);
	if (SOUND_GetKeyStatus(m_channel) == 1 && streamInfo.IsActive())
	{


		tracker.Update(m_elapsed);
	}


	return streamInfo.IsPlaying();
}

void CMusicBufferPS2::Commit()
{
	if (IsValidChannel(m_channel))
	{
		float fVolume = GetVolume();
		if (m_iSlot == MUSIC_SLOT)
			fVolume *= 0.6f;
		else
			fVolume *= 0.7f;
		fVolume *= g_movieModeVolume;
		m_iLogVolume = SPU_MAX_VOLUME * fVolume;
		SetVolume(m_iLogVolume);
	}
}

bool CMusicBufferPS2::Freeze(bool bFreeze)
{
	if (IsValidChannel(m_channel))
	{

		if (bFreeze)
			SOUND_PauseSPUChannels(m_channel, m_channel + 1);
		else
			SOUND_ResumeSPUChannels(m_channel, m_channel + 1);
	}
	return true;
}

TString CMusicBufferPS2::QueryDebugInfo()
{
	TString name = m_pSample->m_name;
	name.Path_GetName();
	return TString("%s[ID:%2d CH:%2d LP:%d VL:%4X PS:%.2f] %s", m_iSlot == MUSIC_SLOT ? "M" : "A", m_pSample->m_ID, m_channel, m_bLooping, m_iLogVolume, GetPosition(), *name);
}






















CSoundBufferPS23D::~CSoundBufferPS23D()
{
}

float CSoundBufferPS23D::GetDistanceSquaredToListener(TVector& listenerPos) // NONMATCHING: needs inline TVector subtraction and LengthSquared in ps2StdMathVector.h
{
	return (m_position - listenerPos).LengthSquared();
}




unsigned int CSoundBufferPS23D::GetSoundBufferFlags() { return 0; }






bool CSoundBufferPS23D::CreateSoundBuffer() { return true; }

int CSoundBufferPS23D::ComputeDBVolume(float fVolume, float fader, bool)
{
	float vol = fader * (fVolume * GetMasterVolume());
	return SPU_MAX_VOLUME * vol;
}

bool CSoundBufferPS23D::Play() // NONMATCHING: needs TEInterface::pSound in EEngine
{
	m_channel = FindFreeChannel(3, 23);
	if (IsValidChannel(m_channel))
	{
		SOUND_PlaySFXLoop(m_pSample->m_ID, m_channel, 0, 0, SOUND_HzToSPU(m_fPitch * m_pSample->m_rate), 0, 0, !m_bLooping);
		SOUND_SetChannelEffectOn(m_channel);
		Commit();

		return true;
	}


	return false;


}

void CSoundBufferPS23D::Commit() // NONMATCHING: needs inline vector arithmetic and Normalize in ps2StdMathVector.h
{
	if (!TSoundManager::g_bCameraValid)
		return;

	CSoundBuffer3D::Commit();


	if (!m_positionId && IsZeroPosition(m_position))
		m_fAttenuation = 1.0f;

	float fVolume = m_bPause || m_bFreezed ? 0.0f : 0.01f * m_fVolume * m_fAttenuation * m_fObstruction.Get() * m_fOcclusion.Get();

	TVector pos = m_position;

	m_l = 0.9f;
	m_r = 0.9f;

	if (!IsZeroPosition(pos))
	{
		TVector dir = pos - TSoundManager::g_camera.rl;
		dir = dir + TSoundManager::g_camera.rz;
		if (dir.Normalize())
			L_GetPLIICoeff(TSoundManager::g_camera.rz, dir, m_angle, m_bPhase, m_l, m_r);
	}















	if (m_channel >= 0 && m_channel < SPU_CHANNELS)
	{
		m_iLogVolume = ComputeDBVolume(fVolume, m_Fader.m_fVolumeFactor, m_iSlot == 32);
		int left = m_iLogVolume * m_l;
		if (m_l < 0.0f)
			left += 0x7fff;
		int right = m_iLogVolume * m_r;
		if (m_r < 0.0f)
			right += 0x7fff;
		SOUND_SetChannelVolumeSmooth(m_channel, left, right);
		SOUND_SetChannelPitch(m_channel, SOUND_HzToSPU(m_fPitch * m_pSample->m_rate));
	}
}

void CSoundBufferPS23D::Set3DPosition(TVector& v)
{
	m_position = v;
}

bool CSoundBufferPS23D::GetStatus()
{
	if (IsValidChannel(m_channel))
	{
		int status = SOUND_GetKeyStatus(m_channel);
		if (status)
		{
			if (status != 1 || m_bDisableDrop)
				return true;
			return CSoundBuffer3D::GetStatus();
		}
	}
	return false;
}

TString CSoundBufferPS23D::QueryDebugInfo()
{
	TString name = m_pSample->m_name;
	name.Path_GetName();
	return TString("3[ID:%2d CH:%2d LP:%d VL:%4X L:%.2f R:%.2f A:%3d] %s", m_pSample->m_ID, m_channel, m_bLooping, m_iLogVolume, m_l, m_r, m_angle, *name);
}


















CDialogBufferPS23D::~CDialogBufferPS23D()
{



}

void CDialogBufferPS23D::Stop() // NONMATCHING: channel range check allocates v1 and a0 in reverse order
{
	if (IsValidChannel(m_channel))
	{
		SOUND_SetChannelVolumeSmooth(m_channel, 0, 0);
		SOUND_StopStream(m_stream);
		SOUND_StopSound(m_channel);



		FlushIOPCommand(0);
		m_channel = m_stream = -1;
	}

}

bool CDialogBufferPS23D::Play() // NONMATCHING: needs TEInterface::pSound in EEngine
{

	m_channel = FindFreeChannel(0, 3);



	if (IsValidChannel(m_channel))
	{
		m_stream = m_channel + 7;
		SOUND_SetFileOffsetAndPlaySize(m_pSample->m_ID, m_pSample->m_offset + 48, m_pSample->m_iLength - 48);

		SOUND_PlayStream(m_pSample->m_ID, m_stream, m_channel, SPU_MAX_VOLUME, 0, SOUND_HzToSPU(m_pSample->m_rate), 1, 21, 21);

		SOUND_SetChannelEffectOn(m_channel);

		Commit();

		return true;
	}


	return false;


}

float CDialogBufferPS23D::GetPosition()
{
	return tracker.GetPosition(m_pSample->GetLength());
}

bool CDialogBufferPS23D::GetStatus()
{
	if (!IsValidChannel(m_channel))
		return false;
	streamInfo.Update(m_stream);
	if (SOUND_GetKeyStatus(m_channel) == 1 && streamInfo.IsActive())
	{


		tracker.Update(m_elapsed);
	}


	return streamInfo.IsPlaying();
}

TString CDialogBufferPS23D::QueryDebugInfo()
{
	TString name = m_pSample->m_name;
	name.Path_GetName();
	return TString("D[ID:%2d CH:%2d LP:%d VL:%4X PS:%.2f] %s", m_pSample->m_ID, m_channel, m_bLooping, m_iLogVolume, GetPosition(), *name);
}












CSoundListenerPS2::~CSoundListenerPS2()
{
}



void CSoundListenerPS2::CreateListener() {}






void CSoundListenerPS2::Commit() {}








TPS2SoundManager::TPS2SoundManager(const TString& soundFXDirectory, bool systemEnabled, const TString* pSoundDevice, int numChannels, void* pWindow)
	: TSoundManager(soundFXDirectory, systemEnabled, pSoundDevice, numChannels, pWindow)
{
}



TPS2SoundManager::~TPS2SoundManager()
{
	Shutdown();
}



void* TPS2SoundManager::CookSample(void* pMemory, unsigned int size, const TFileName& name, int offset, const char* subName) // NONMATCHING: speech branch loads the sample in the delay slot instead of the common return
{
	CSample* pSample = 0;

	if (!size)
	{
		SOUND_MIH_INFO buffer;



		SOUND_GetMIHInfo((unsigned int)pMemory, &buffer, 0);

		unsigned int numberOfFiles = buffer.NumberOfFiles;
		unsigned int rate = buffer.Pitch;

		if (buffer.TrackSize != 0x8000 || numberOfFiles != 2)
		{




			return 0;
		}

		TFileName nameMIB(name);
		nameMIB.SetExt("MIB");



		unsigned int fileID;
		const char* hashFileName = nameMIB.GetFullFilePath();
		TPS2PakFileEntryInfo fileInfo;
		if (!PakFileFind(hashFileName, fileInfo))
		{
			IStandard->base.pAbort(TString("Can not find music file %s in pack file!\n", hashFileName).GetBufPtr());

			return 0;
		}

		size = fileInfo.size;
		offset = fileInfo.offset;
		fileID = fileInfo.pakFileNum;






















		pSample = new CSample(nameMIB.GetFile(), fileID, size, offset, rate, true);
		if (!pSample)
		{


			IStandard->base.pAbort(TString("PS2SoundManager: Could not create new music sample. Failed to load '%s'", name.GetFile()).GetBufPtr());

			return 0;
		}
		g_dSamples.Add(pSample);


		return pSample;
	}
	else if (!pMemory)
	{









		int fileID;
		const char* hashFileName = name.GetFullFilePath();
		TPS2PakFileEntryInfo fileInfo;
		if (!PakFileFind(hashFileName, fileInfo))
			return 0;

		offset += fileInfo.offset;

		fileID = fileInfo.pakFileNum;






		pSample = new CSample(subName, fileID, size, offset, 22050, false);
		if (!pSample)
		{

			return 0;
		}
		g_dSamples.Add(pSample);



	}
	else
	{



		unsigned int EEAddress = (unsigned int)pMemory + 48;

		unsigned int rate = (((unsigned char*)pMemory)[18] << 8) + ((unsigned char*)pMemory)[19];

		if (m_SPUBaseAddress + (size - 48) <= 0x1e7f80)
		{

			if (TransferSample(EEAddress, m_SPUBaseAddress, size - 48))
			{

				m_FXID++;
				if (m_FXID < 400)
				{

					pSample = new CSample(0, m_FXID, name.GetFile(), size - 48, m_SPUBaseAddress, rate);

					SOUND_PatchSFX(m_FXID, m_SPUBaseAddress);

					FlushIOPCommand(0);




					m_SPUBaseAddress += size - 48;
				}
				else
				{

					m_FXIDOverflow++;
				}
			}

		}
		else
		{

			m_SPUBaseAddressOverflow += size - 48;
		}



		if (!pSample)
		{

			pSample = new CSample(0, 400, name.GetFile(), size - 48, 0, rate);
		}
		if (!pSample)
		{

			return 0;
		}

		g_dSamples.Add(pSample);

		delete[] (unsigned char*)pMemory;
	}
	return pSample;
}



bool InitMultiStream()
{

	if (SOUND_InitIOP() < 0)
	{

		return false;
	}
	SOUND_InitSPU();









	SOUND_InitCD(2);



	SOUND_InitStreamData(0, 100, 400);


	SOUND_SetMaxStreamLimit(11);


	SOUND_SetEffectBufferAddress(0, 0);

	SOUND_AllChannelEffectsOff(0);
	SOUND_AllChannelEffectsOff(1);
	SOUND_DisableEffects(0);
	SOUND_DisableEffects(1);
	SOUND_SetEffectMasterVolume(0, 0, 0);
	SOUND_SetEffectMasterVolume(1, 0, 0);




	return true;
}



bool TPS2SoundManager::Init()
{
	if (!g_bSoundOn)
		return true;

	if (!TSoundManager::Init())
		return false;

	g_iMaxSoundBuffers = 24;
	g_bUpdate.m_iFrequency = 3;


	g_pListener = new CSoundListenerPS2;
	g_pListener->CreateListener();








	for (unsigned int i = 1; i < 7; i += 2)
	{
		SOUND_AllocateStreamBuffer(i, StreamAddress(i), 0x20000);

		SOUND_ResizeSPUBuffer(i, 0x4000);

	}
	for (unsigned int i = 7; i < 11; i++)
	{
		SOUND_AllocateStreamBuffer(i, StreamAddress(i), 0x10000);

		SOUND_ResizeSPUBuffer(i, 0x4000);

	}







	FlushIOPCommand(0);

	m_SPUBaseAddress = StreamAddress(11);
	m_FXID = 0;



	m_FileID = 0;
	TFileName gamePakName(*pPS2DiskPakFile, CASE_KEEP);
	TString gamePakString("%s_0.PK2", gamePakName.GetFullFilePath());
	SOUND_CreateFileInfo(0, gamePakString.GetBufPtr(), 0);
	TString gamePakString1("%s_1.PK2", gamePakName.GetFullFilePath());
	SOUND_CreateFileInfo(1, gamePakString1.GetBufPtr(), 0);






	FlushIOPCommand(0);





	m_streamBlockLoadRequested = -1;


	m_FXIDOverflow = 0;
	m_FileIDOverflow = 0;
	m_SPUBaseAddressOverflow = 0;

	m_bMovieMode = false;
	g_movieModeVolume = 1.0f;

	return true;
}



bool TPS2SoundManager::Shutdown()
{
	if (!g_bSoundOn)
		return true;















	SOUND_CloseEverything();


	FlushIOPCommand(0);





	return TSoundManager::Shutdown();
}



void TPS2SoundManager::KillAll()
{
	TSoundManager::KillAll();
	ServeStreams(0.0f);
}




















































int TPS2SoundManager::DataStreamOpen(const char*, unsigned int, void*, unsigned int, unsigned int) { return -1; }














void TPS2SoundManager::DataStreamClose(int) {  }









void TPS2SoundManager::DataStreamRequestBlock(int) {  }










int TPS2SoundManager::DataStreamGetCurrentBlock() { return -1; }





void TPS2SoundManager::ServeStreams(float)
{


	if (!g_bSoundOn)
		return;








	static unsigned int lastIOPCheck;
	unsigned int newIOPCheck = SOUND_GetIOPCounter();

	SOUND_GetIOPCounter(); // QUIRK: the second read is discarded, lastIOPCheck receives the first.





















































	SOUND_HandleCDErrors();


	FlushIOPCommand(1);
	lastIOPCheck = newIOPCheck;
}



void TPS2SoundManager::SubmitPrepared()
{
	FlushIOPCommand(1);
}



void TPS2SoundManager::SetMovieMode(bool bOn)
{
	if (bOn != m_bMovieMode)
	{

		if (bOn)
		{
			SOUND_SetFastLoadMode(0);
		}
		else
		{
			SOUND_SetFastLoadMode(1);
		}
		FlushIOPCommand(1);

		m_bMovieMode = bOn;
	}
}



bool TPS2SoundManager::UpdateStatus(const TMatrix4* pCamera, float elapsed)
{
	if (TSoundManager::UpdateStatus(pCamera, elapsed))
	{











		if (m_bMovieMode)
		{
			g_movieModeVolume = Max(g_movieModeVolume - 0.1f, 0.0f);
		}
		else
		{
			g_movieModeVolume = Min(0.1f + g_movieModeVolume, 1.0f);
		}



		ServeStreams(elapsed);
		return true;
	}
	return false;
}



CSoundBuffer* TPS2SoundManager::CreateSoundBuffer(void* sample, const TSoundParams& params, unsigned int)
{
	CSample* pSample = (CSample*)sample;
	CSoundBuffer* pSoundBuffer = 0;


	if (pSample->m_bMusic)
	{

		pSoundBuffer = new CMusicBufferPS2(pSample);

	}
	else if (pSample->m_bSpeech)
	{

		TSoundSourceI3D source = params.I3DSource;
		source.ObstructionHF = source.OcclusionHF = 0.0f;
		pSoundBuffer = new CDialogBufferPS23D(pSample, params.position, params.objectID, params.minRange, params.range, params.obstructionRange, source);

	}
	else
	{

		if (pSample->m_ID < 400)
		{

			if (params.is2D)
			{
				pSoundBuffer = new CSoundBufferPS2(pSample);

			}
			else
			{
				TSoundSourceI3D source = params.I3DSource;
				pSoundBuffer = new CSoundBufferPS23D(pSample, params.position, params.objectID, params.minRange, params.range, params.obstructionRange, source);
			}
		}
	}

	return pSoundBuffer;
}



bool TPS2SoundManager::IsSoundBlockingFileIO()
{
	streamInfo.Update(0);
	return streamInfo.m_buffer.CDStatus != 0;
}



void TPS2SoundManager::SetReverb(TAudioReverbParams& params) // NONMATCHING: core argument is loaded in the volume clamp branch delay slot
{
	g_currentReverbParams = params;

	if (!params.m_type)
	{
		SOUND_AllChannelEffectsOff(0);
		SOUND_DisableEffects(0);
		SOUND_SetEffectMasterVolume(0, 0, 0);
		return;
	}

	float volume = Min(params.m_volume, 0.1f);
	SOUND_AllChannelEffectsOn(0);
	SOUND_EnableEffects(0, params.m_type, 0, 0, (int)params.m_delay, (int)params.m_feedback);
	int vol = 32767 * volume;
	SOUND_SetEffectMasterVolume(0, vol, vol);

}
