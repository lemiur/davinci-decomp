#ifndef STANDARD_H
#define STANDARD_H

class TTickTime
{
public:
	static int m_tps;
	static float m_tickTime;
	static float TicksToTime(int ticks) { return static_cast<float>(ticks) / static_cast<float>(m_tps); }
	static int TimeToTicks(float time) { return static_cast<int>(time * static_cast<float>(m_tps)); }
};
#endif
