#include "ps2_immediatebuffer.h"

TImmediateBuffer TImmediateBuffer::sMainBuffer;
TImmediateBuffer* TImmediateBuffer::sAdditionalBuffer[MaxAdditionalBuffers];
TImmediateBuffer* TImmediateBuffer::sActiveBuffer = &sMainBuffer;
TImmediateBuffer* TImmediateBuffer::sBackupBuffer;
int TImmediateBuffer::sActiveHandle = -1;



















void TImmediateBuffer::Init(qwd128* firstBuffer)
{
	sActiveBuffer = &sMainBuffer;

	if (firstBuffer) sActiveBuffer->m_iMemBuffer[0] = firstBuffer;
	else
		sActiveBuffer->m_iMemBuffer[0] = new qwd128[MainBufferSize];
	sActiveBuffer->m_iBuffer[0] = sActiveBuffer->m_iMemBuffer[0];
	sActiveBuffer->m_iMemBuffer[1] = new qwd128[MainBufferSize];
	sActiveBuffer->m_iBuffer[1] = sActiveBuffer->m_iMemBuffer[1];
	sActiveBuffer->m_iCurBuffer = sActiveBuffer->m_iBuffer[0];
	sActiveBuffer->m_iNextBuffer = sActiveBuffer->m_iBuffer[1];
	sActiveBuffer->m_iNextCurBuffer = 0;

	sActiveBuffer->m_iCurSize = 0;
	sActiveBuffer->m_bufferSize = MainBufferSize;







	sActiveHandle = -1;

	for (unsigned int i = 0; i < MaxAdditionalBuffers; ++i)
	{
		sAdditionalBuffer[i] = 0;
	}

	sBackupBuffer = 0;
}






















































int TImmediateBuffer::AllocteAdditionalBuffer(unsigned int size)
{
	unsigned int i;

	for (i = 0; i < MaxAdditionalBuffers; ++i)
	{
		if (!sAdditionalBuffer[i]) break;
	}

	if (i != MaxAdditionalBuffers)
	{
		TImmediateBuffer* buffer = new TImmediateBuffer;

		buffer->m_iMemBuffer[0] = new qwd128[size];
		buffer->m_iBuffer[0] = buffer->m_iMemBuffer[0];
		buffer->m_iMemBuffer[1] = new qwd128[size];
		buffer->m_iBuffer[1] = buffer->m_iMemBuffer[1];
		buffer->m_iCurBuffer = buffer->m_iBuffer[0];
		buffer->m_iNextBuffer = buffer->m_iBuffer[1];
		buffer->m_iNextCurBuffer = 0;

		buffer->m_iCurSize = 0;
		buffer->m_bufferSize = size;

		sAdditionalBuffer[i] = buffer;

		return i;
	}

	return -1;
}



void TImmediateBuffer::Swap() // NONMATCHING: buffer and tempBuffer registers exchanged
{
	for (unsigned int i = 0; i <= MaxAdditionalBuffers; ++i)
	{
		TImmediateBuffer* buffer;


		buffer = i == 0 ? &sMainBuffer : sAdditionalBuffer[i - 1];

		if (!buffer)
			continue;
		qwd128* tempBuffer = buffer->m_iCurBuffer;

		if (buffer->m_iNextCurBuffer)
		{
			tempBuffer = buffer->m_iNextCurBuffer;
			buffer->m_iNextCurBuffer = 0;
		}

		buffer->m_iCurBuffer = buffer->m_iNextBuffer;
		buffer->m_iNextBuffer = tempBuffer;

		buffer->m_iCurSize = 0;








	}

	if (sBackupBuffer)
	{
		qwd128* tempBuffer = sBackupBuffer->m_iCurBuffer;

		if (sBackupBuffer->m_iNextCurBuffer)
		{
			tempBuffer = sBackupBuffer->m_iNextCurBuffer;
			sBackupBuffer->m_iNextCurBuffer = 0;
		}

		sBackupBuffer->m_iCurBuffer = sBackupBuffer->m_iNextBuffer;
		sBackupBuffer->m_iNextBuffer = tempBuffer;

		sBackupBuffer->m_iCurSize = 0;
	}





	sActiveBuffer = &sMainBuffer;
	sActiveHandle = -1;
}
