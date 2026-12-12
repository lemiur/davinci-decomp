#ifndef PS2_DMAHELPERBASE_HPP
#define PS2_DMAHELPERBASE_HPP
#include "ps2_dmamanager.h"

class TGifTag
{
public:
	union
	{
		struct
		{
			unsigned int NLOOP : 15;
			unsigned int EOP : 1;
			unsigned int pad16 : 16; // DWARF: pad16 at bit 16
			unsigned int id : 14;
			unsigned int PRE : 1;
			unsigned int PRIM : 11;
			unsigned int FLG : 2;
			unsigned int NREG : 4;
			unsigned int REGS0 : 4;
			unsigned int REGS1 : 4;
			unsigned int REGS2 : 4;
			unsigned int REGS3 : 4;
			unsigned int REGS4 : 4;
			unsigned int REGS5 : 4;
			unsigned int REGS6 : 4;
			unsigned int REGS7 : 4;
			unsigned int REGS8 : 4;
			unsigned int REGS9 : 4;
			unsigned int REGS10 : 4;
			unsigned int REGS11 : 4;
			unsigned int REGS12 : 4;
			unsigned int REGS13 : 4;
			unsigned int REGS14 : 4;
			unsigned int REGS15 : 4;
		} bits;
		unsigned long m_dWords[2];
		u_long128 m_quadword;
	};
};

class TGifDesc
{
public:
	TGifTag m_gifTag;
	TGifDesc();
};

class TDMABaseStream
{
protected:
	TDMAManager* m_pStream;
	DmaRefClass* m_pDmaTag;
	bool m_bIsUnpackingToVU;
	unsigned int* m_pCurrentWord;

	void InsertWord(const unsigned int& word) { *m_pCurrentWord++ = word; }
	void AlignGif()
	{
		*m_pCurrentWord++ = 0;
		while ((unsigned int)m_pCurrentWord & 15)
			*m_pCurrentWord++ = 0;
	}
	void InsertQWord(u_long128 value)
	{
		*(u_long128*)m_pCurrentWord = value;
		m_pCurrentWord += 4;
	}
	void ResetTag()
	{
		m_pDmaTag = 0;
		m_bIsUnpackingToVU = false;
	}
public:
	TDMABaseStream();
	void Reset();

	qwd128* CurrentBuffer() { return (qwd128*)m_pCurrentWord; }
	void Advance(unsigned int words) { m_pCurrentWord += words; }
	void WriteGSRegister(unsigned long data, unsigned long reg)
	{
		*(unsigned long*)m_pCurrentWord = data;
		m_pCurrentWord += 2;
		*(unsigned long*)m_pCurrentWord = reg;
		m_pCurrentWord += 2;
	}
	void Word(unsigned int word) { InsertWord(word); }
	void Float(float value) { *(float*)m_pCurrentWord++ = value; }
	void Quad(u_long128 value) { InsertQWord(value); }
	void CommitBlock() { m_pStream->m_dmaCurrentBucket->m_dmaPCurBuffer = (qwd128*)m_pCurrentWord; }

































	void SetCurrentDMABuff(qwd128* pBufferPtr)
	{
		m_pCurrentWord += (unsigned int*)pBufferPtr - m_pCurrentWord;
	}





















	qwd128* OpenUserDMABlock(const char*, unsigned int numQWords)
	{
		m_pStream->CheckBuffer(numQWords);

		m_pCurrentWord = (unsigned int*)m_pStream->m_dmaCurrentBucket->m_dmaPCurBuffer;

		return (qwd128*)m_pCurrentWord;
	}










	void CloseUserDMABlock()
	{
		m_pStream->m_dmaCurrentBucket->m_dmaPCurBuffer = (qwd128*)m_pCurrentWord;




		Reset();
	}
};

#endif
