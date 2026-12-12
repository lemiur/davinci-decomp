// IOP startup, module loading and heap access.
#include "ps2TTY_Text.h"
#include <sifrpc.h>
#include <sifdev.h>
#include <libcdvd.h>
#include <stdio.h>

const unsigned int IOP_MEMORY_SIZE = 2 * 1024 * 1024;
unsigned int gIopTotalMemory = IOP_MEMORY_SIZE;
int multiStreamIopModulesID = -1;












































































bool IOPErrorHandler(int err, const char* module)
{
	char* errorCode;
	int errcode = err;

	if (err < -9999)
		errcode = -err;

	switch (errcode)
	{
	case 0x10000:
		errorCode = "BIND MISS";
		break;
	case 0x10001:
		errorCode = "CALL MISS";
		break;
	case 0x10002:
		errorCode = "TYPE MISS";
		break;
	case 0x10003:
		errorCode = "LOAD MISS";
		break;
	case 0x10004:
		errorCode = "VERSION MISS";
		break;
	case -100:
		errorCode = "Called from exception handler / interrupt handler";
		break;
	case -200:
		errorCode = "Resident library required by loaded module does not exist";
		break;
	case -201:
		errorCode = "Object file format is invalid";
		break;
	case -203:
		errorCode = "Specified file not found";
		break;
	case -204:
		errorCode = "Error occurred while reading file";
		break;
	case -400:
		errorCode = "Insufficient memory";
		break;
	default:
		errorCode = "UNKNOWN";
	}


	TTY_DebugText("Can't load module %s\nError code %d, '%s'\n", module, err, errorCode);
	return false;
}








static inline int LoadModule(const char* module)
{
	char path[256];
	sprintf(path, "%s%s%s", "cdrom0:\\", module, ";1");
	sceSifInitRpc(0);
	int id;
	while ((id = sceSifLoadModule(path, 0, 0)) < 0)
		IOPErrorHandler(id, module);
	return id;
}

















bool IOPLoadModules()
{

	if (!sceSifGetSreg(0))
	{




		sceSifInitRpc(0);
	}

	if (LoadModule("MODULES\\SIO2MAN.IRX") < 0)
		return false;
	if (LoadModule("MODULES\\MCMAN.IRX") < 0)
		return false;
	if (LoadModule("MODULES\\MCSERV.IRX") < 0)
		return false;
	if (LoadModule("MODULES\\PADMAN.IRX") < 0)
		return false;







	if (LoadModule("MODULES\\LIBSD.IRX") < 0)
		return false;

	multiStreamIopModulesID = LoadModule("MODULES\\STREAM.IRX");

	if (multiStreamIopModulesID < 0)
		return false;
	if (LoadModule("MODULES\\SDRDRV.IRX") < 0)
		return false;
	if (LoadModule("MODULES\\CDVDSTM.IRX") < 0)
		return false;








	return true;
}





























































































































































































static inline void RebootIOP()
{
	sceSifInitRpc(0);
	sceCdInit(SCECdINIT);
	sceCdMmode(SCECdDVD);
	while (!sceSifRebootIop("cdrom0:\\IOPRP310.IMG;1"))
		;
	while (!sceSifSyncIop())
		;
	sceSifInitRpc(0);
	sceCdInit(SCECdINIT);
	sceCdMmode(SCECdDVD);
	sceSifInitIopHeap();
	sceSifLoadFileReset();
	sceFsReset();
}















int IOP_Setup()
{

	RebootIOP();




	return 1;
}


void IopMemory_Init()
{
	gIopTotalMemory = IOP_MEMORY_SIZE;
}







void* IopMemory_Alloc(unsigned int nBytes)
{
	return sceSifAllocIopHeap(nBytes);
}


void IopMemory_Release(void* pointer)
{
	if (pointer)
	{
		sceSifFreeIopHeap(pointer);
	}
}
