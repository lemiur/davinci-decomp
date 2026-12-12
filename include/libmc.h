#ifndef PS2_LIBMC_H
#define PS2_LIBMC_H

// sceMcTblGetDir AttrFile bits
#define sceMcFileAttrReadable 0x0001
#define sceMcFileAttrWriteable 0x0002
#define sceMcFileAttrExecutable 0x0004
#define sceMcFileAttrDupProhibit 0x0008
#define sceMcFileAttrSubdir 0x0020
#define sceMcFileAttrClosed 0x0080
#define sceMcFileAttrPDAExec 0x0800
#define sceMcFileAttrPS1 0x1000

// On-card icon.sys record read by the console browser.
struct sceMcIconSys
{
	unsigned char Head[4];
	unsigned short Reserv1;
	unsigned short OffsLF;
	unsigned int Reserv2;
	unsigned int TransRate;
	int BgColor[4][4];
	float LightDir[3][4];
	float LightColor[3][4];
	float Ambient[4];
	unsigned char TitleName[68];
	unsigned char FnameView[64];
	unsigned char FnameCopy[64];
	unsigned char FnameDel[64];
	unsigned char Reserve3[512];
};

// Calendar fields used by the card directory, with the year stored last.
struct sceMcStDateTime
{
	unsigned char Resv2;
	unsigned char Sec;
	unsigned char Min;
	unsigned char Hour;
	unsigned char Day;
	unsigned char Month;
	unsigned short Year;
};

// One 64-byte directory entry per result from sceMcGetDir.
struct sceMcTblGetDir
{
	sceMcStDateTime _Create;
	sceMcStDateTime _Modify;
	unsigned int FileSizeByte;
	unsigned short AttrFile;
	unsigned short Reserve1;
	unsigned int Reserve2;
	unsigned int PdaAplNo;
	char EntryName[32];
} __attribute__((aligned(64)));

extern "C"
{
	int sceMcInit();
	int sceMcEnd();
	int sceMcSetFileInfo(int port, int slot, const char* name, const sceMcTblGetDir* info, unsigned int flags);
	int sceMcFormat(int port, int slot);
	int sceMcUnformat(int port, int slot);
	int sceMcGetInfo(int port, int slot, int* type, int* free, int* formatted);
	int sceMcSync(int mode, int* cmd, int* result);
	int sceMcGetDir(int port, int slot, const char* name, unsigned int mode, int maxent, sceMcTblGetDir* table);
	int sceMcOpen(int port, int slot, const char* name, int mode);
	int sceMcDelete(int port, int slot, const char* name);
	int sceMcRename(int port, int slot, const char* oldName, const char* newName);
	int sceMcChdir(int port, int slot, const char* name, char* current);
	int sceMcMkdir(int port, int slot, const char* name);
	int sceMcRead(int fd, void* buf, int size);
	int sceMcWrite(int fd, const void* buf, int size);
	int sceMcSeek(int fd, int offset, int origin);
	int sceMcFlush(int fd);
	int sceMcClose(int fd);
}

#endif
