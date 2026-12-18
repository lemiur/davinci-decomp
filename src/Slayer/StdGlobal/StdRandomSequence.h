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

#endif // STDRANDOMSEQUENCE_H
