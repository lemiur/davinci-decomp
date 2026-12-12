#ifndef PS2_STATE_H
#define PS2_STATE_H

class TVariableStack
{
public:
	unsigned int value[64];
	int nEntry;
	unsigned int current;

	TVariableStack();
};

#endif
