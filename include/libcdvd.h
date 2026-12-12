#ifndef PS2_LIBCDVD_H
#define PS2_LIBCDVD_H

struct sceCdCLOCK
{
	unsigned char stat, second, minute, hour;
	unsigned char pad; // DWARF: byte 4 of sceCdCLOCK
	unsigned char day, month, year;
};

struct sceCdRMode
{
	unsigned char trycount;
	unsigned char spindlctrl;
	unsigned char datapattern;
	unsigned char pad; // SDK: fourth byte of sceCdRMode, copied with the three mode fields.
};

struct sceCdlFILE
{
	unsigned int lsn;
	unsigned int size;
	char name[16];
	unsigned char date[8];
	unsigned int flag;
};

enum { SCECdINIT = 0, SCECdDVD = 2, SCECdComplete = 2, SCECdSpinNom = 1, SCECdSecS2048 = 0 };

extern "C"
{
	int sceCdReadClock(sceCdCLOCK* clock);
	int sceCdInit(int mode);
	int sceCdMmode(int media);
	int sceCdDiskReady(int mode);
	int sceCdRead(unsigned int lsn, unsigned int sectors, void* data, sceCdRMode* mode);
	int sceCdSync(int mode);
	int sceCdGetError();
	int sceCdPause();
	int sceCdSearchFile(sceCdlFILE* file, const char* name);
}

#endif
