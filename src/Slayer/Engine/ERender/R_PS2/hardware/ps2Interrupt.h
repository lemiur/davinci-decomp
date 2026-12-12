#ifndef PS2INTERRUPT_H
#define PS2INTERRUPT_H

namespace TThreadManager
{
	void InitMainThread();
}

class TPS2Interrupt
{
public:
	static int EnableInterrupt(unsigned int cause, int (*handler)(int));
	static void DisableInterrupt(unsigned int cause, int id);
};

#endif
