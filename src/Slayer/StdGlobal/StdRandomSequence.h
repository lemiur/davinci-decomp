#ifndef STDRANDOMSEQUENCE_H
#define STDRANDOMSEQUENCE_H

// Members and offsets from the debug info; reconstructed from TRandomSequence::Rand and the
// initialization loop in ITilePuzzle::Init: an MT19937-style generator.
class TRandomSequence
{
public:
	mutable int m_curIdx; // +0x0
	mutable unsigned int m_states[624]; // +0x4
	unsigned int m_seed; // +0x9c4 (no access in this unit; the recorded size fixes this word)
	unsigned int Rand() const;
};

#endif // STDRANDOMSEQUENCE_H
