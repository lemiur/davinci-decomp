#ifndef PS2GLOBALVSYNC_H
#define PS2GLOBALVSYNC_H

class PS2VSyncMgr
{
public:
	typedef int (*Callback)();
	static volatile int s_vsyncCount; // volatile: decremented by the vertical blank handler.
	static void Init();
	static int SetCallback(Callback pCbk);
	static void RemoveCallback(int idx);
	static void RemoveAllCallbacks();
	static void EnableCallback(int idx);

private:
	enum { MAX_CALLBACKS = 5 };
	static int Update(int);
	static Callback m_callbacks[MAX_CALLBACKS];
	static bool m_enableCall[];
	static unsigned char m_numCallbacks;
	static volatile bool m_lockout; // volatile: shared with the vertical blank handler.
};

#endif
