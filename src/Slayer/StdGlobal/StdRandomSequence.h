#ifndef STDRANDOMSEQUENCE_H
#define STDRANDOMSEQUENCE_H
#include "StdSimple.h"
#include "EGInterface.h"
#include "StdTimer.h"

// Members and offsets from the debug info; reconstructed from TRandomSequence::Rand and the
// initialization loop in ITilePuzzle::Init: an MT19937-style generator.
class TRandomSequence
{
public:
	mutable int m_curIdx; // +0x0
	mutable unsigned int m_states[624]; // +0x4
	unsigned int m_seed; // +0x9c4 (no access in this unit; the recorded size fixes this word)
	// Seeded as in the MT19937 reference (init_genrand), with the index first set to N + 1.
	TRandomSequence() { Seed((unsigned int)IStandard->base.pIF->pTimer->GetClocks()); }
	TRandomSequence(unsigned int seed) { Seed(seed); }
	void Seed(unsigned int seed)
	{
		m_curIdx = 625; // QUIRK: N + 1, overwritten at once by the loop below; retail keeps the store
		m_states[0] = seed & 0xffffffffUL;
		for (m_curIdx = 1; m_curIdx < 624; m_curIdx++)
			m_states[m_curIdx] = 1812433253UL * (m_states[m_curIdx - 1] ^ (m_states[m_curIdx - 1] >> 30)) + m_curIdx;
		m_seed = seed;
	}
	unsigned int Rand() const;
};




































// genrand_int32 of the MT19937 reference (N = 624, M = 397), emitted out of line in ITilePuzzle.cpp,
// the one unit that includes this header.
unsigned int TRandomSequence::Rand() const // NONMATCHING: 115/121, retail names the static @LOCAL@Rand__15TRandomSequenceCFv@detSwitch (inline linkage) where ours is detSwitch$
{
	static unsigned int detSwitch[2] = { 0x0, 0x9908b0df };
	unsigned int ret;
	int ii;
	if (m_curIdx >= 624)
	{


		for (ii = 0; ii < 624 - 397; ii++)
		{
			ret = (m_states[ii] & 0x80000000UL) | (m_states[ii + 1] & 0x7fffffffUL);
			m_states[ii] = m_states[ii + 397] ^ (ret >> 1) ^ detSwitch[ret & 0x1UL];
		}

		for (; ii < 624 - 1; ii++)
		{
			ret = (m_states[ii] & 0x80000000UL) | (m_states[ii + 1] & 0x7fffffffUL);
			m_states[ii] = m_states[ii + (397 - 624)] ^ (ret >> 1) ^ detSwitch[ret & 0x1UL];
		}

		ret = (m_states[624 - 1] & 0x80000000UL) | (m_states[0] & 0x7fffffffUL);
		m_states[624 - 1] = m_states[397 - 1] ^ (ret >> 1) ^ detSwitch[ret & 0x1UL];

		m_curIdx = 0;
	}

	ret = m_states[m_curIdx++];

	// Tempering
	ret ^= (ret >> 11);
	ret ^= (ret << 7) & 0x9d2c5680UL;
	ret ^= (ret << 15) & 0xefc60000UL;
	ret ^= (ret >> 18);

	return ret;
}

#endif // STDRANDOMSEQUENCE_H
