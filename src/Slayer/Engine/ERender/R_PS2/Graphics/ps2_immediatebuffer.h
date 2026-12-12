#ifndef PS2_IMMEDIATEBUFFER_H
#define PS2_IMMEDIATEBUFFER_H

#include "ps2_vu0.h"
#include <sifdev.h>

#include "ps2_debug.h"

class TImmediateBuffer
{
public:
	enum { MainBufferSize = 25000, MaxAdditionalBuffers = 3 };
	static TImmediateBuffer sMainBuffer;
	static TImmediateBuffer* sAdditionalBuffer[MaxAdditionalBuffers];
	static TImmediateBuffer* sActiveBuffer;
	static TImmediateBuffer* sBackupBuffer;
	static int sActiveHandle;

	qwd128* m_iMemBuffer[2];
	qwd128* m_iBuffer[2];
	qwd128* m_iCurBuffer;
	qwd128* m_iNextCurBuffer;
	qwd128* m_iNextBuffer;
	unsigned int m_iCurSize;
	unsigned int m_bufferSize;

	TImmediateBuffer() : m_iCurBuffer(0), m_iNextCurBuffer(0), m_iNextBuffer(0), m_iCurSize(0) {}
	static void Init(qwd128* firstBuffer);
	static int AllocteAdditionalBuffer(unsigned int size);
	static void Swap();

	static qwd128* GetBuffer(unsigned int size)
	{
		if (sActiveBuffer->m_iCurSize + size + 16 >= sActiveBuffer->m_bufferSize)
		{
			if (sActiveHandle < 0)
			{
				if (!sBackupBuffer || sBackupBuffer == sActiveBuffer)
				{
					scePrintf("GetBuffer:Main %s Immediate Buffer Size Over Limit!\n", sActiveBuffer == sBackupBuffer ? "Backup Buffer" : "Main Buffer");
					PS2DebugBreak();
				}
				else
					sActiveBuffer = sBackupBuffer;
			}
			else
			{
				scePrintf("GetBuffer:Additional Immediate Buffer Size Over Limit!\n");
				PS2DebugBreak();
			}
		}
		return sActiveBuffer->m_iCurBuffer + sActiveBuffer->m_iCurSize;
	}

	static void IncreaseBuffer(unsigned int size, const char*)
	{
		sActiveBuffer->m_iCurSize += size;
		if (sActiveBuffer->m_iCurSize + 16 >= sActiveBuffer->m_bufferSize)
		{
			if (sActiveHandle < 0)
			{
				if (!sBackupBuffer || sBackupBuffer == sActiveBuffer)
				{
					scePrintf("GetBuffer:Main %s Immediate Buffer Size Over Limit!\n", sActiveBuffer == sBackupBuffer ? "Backup Buffer" : "Main Buffer");
					PS2DebugBreak();
				}
				else
					sActiveBuffer = sBackupBuffer;
			}
			else
			{
				scePrintf("GetBuffer:Additional Immediate Buffer Size Over Limit!\n");
				PS2DebugBreak();
			}
		}
	}
} __attribute__((aligned(16)));

#endif
