#ifndef PS2_LIBDEV_H
#define PS2_LIBDEV_H

extern "C"
{
	void sceDevVif0Reset();
	void sceDevVif1Reset();
	void sceDevVu0Reset();
	void sceDevConsInit();
	int sceDevConsOpen(int x, int y, int columns, int rows);
	void sceDevConsAttribute(int id, int attribute);
	void sceDevConsLocate(int id, int x, int y);
	void sceDevConsPrintf(int id, const char* format, ...);
	void sceDevConsDraw(int id);
	void sceDevConsClear(int id);
}

#endif
