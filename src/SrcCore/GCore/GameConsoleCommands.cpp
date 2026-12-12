#include "GameConsoleCommands.h"


















































// bool TConsoleCommandSetBind::Execute(const TArray<TString>& dArgs) // NONMATCHING: needs TEInterface::lpConsole and pInput in EGInterface.h
// {
// 	INPUT_STREAM is;
// 	INPUT_DEVICE id;
// 	COMMAND cmd;
// 	INPUT_OBJECT object;
// 	unsigned char bDevID;
// 	unsigned char bBinding;


// 	if (dArgs.Length() < 6)
// 	{
// 		return false;
// 	}

// 	is = (INPUT_STREAM)AToI(*dArgs[1]);

// 	if (is < 0 || is >= INPUT_STREAM_COUNT)
// 	{
// 		IStandard->base.pIF->lpConsole->printf(TString("Invalid input stream ID %d", is));
// 		return false;
// 	}

// 	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToCommand(&cmd, *dArgs[2]))
// 	{

// 		IStandard->base.pIF->lpConsole->printf(TString("Invalid command ID %d", cmd));
// 		return false;
// 	}

// 	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToInputDevice(&id, *dArgs[3]))
// 	{

// 		id = (INPUT_DEVICE)AToI(*dArgs[3]);

// 		if (id < 0 || id >= INPUT_DEVICE_COUNT)
// 		{
// 			IStandard->base.pIF->lpConsole->printf(TString("Invalid input device %d", id));
// 			return false;
// 		}
// 	}

// 	if (!g_pGInterface->pInput->GetPortCount(id))
// 	{
// 		IStandard->base.pIF->lpConsole->printf(TString("No devices of type %d available", id));
// 		return false;
// 	}







// 	bDevID = StrICmp(*dArgs[4], "ANY") ? (unsigned char)AToI(*dArgs[4]) : 254;


// 	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToBindTarget(&bBinding, &object, id, *dArgs[5]))
// 	{

// 		IStandard->base.pIF->lpConsole->printf(TString("Invalid bind target %s", *dArgs[5]));
// 		return false;
// 	}

// 	float rMinRange = -1.0f;
// 	float rMaxRange = 1.0f;
// 	float rScaler = 1.0f;

// 	if (dArgs.Length() > 6)
// 	{
// 		rMinRange = AToF(*dArgs[6]);

// 		if (dArgs.Length() > 7)
// 		{
// 			rMaxRange = AToF(*dArgs[7]);

// 			if (dArgs.Length() > 8)
// 			{
// 				rScaler = AToF(*dArgs[8]);
// 			}
// 		}
// 	}


// 	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->SetBinding(is, cmd, id, bDevID, object, bBinding, rMinRange, rMaxRange, rScaler, false);


// 	return true;
// }

// bool TConsoleCommandAddBind::Execute(const TArray<TString>& dArgs) // NONMATCHING: needs TEInterface::lpConsole and pInput in EGInterface.h
// {
// 	INPUT_STREAM is;
// 	INPUT_DEVICE id;
// 	COMMAND cmd;
// 	unsigned char bDevID;
// 	INPUT_OBJECT object;
// 	unsigned char bBinding;


// 	if (dArgs.Length() < 6)
// 	{
// 		return false;
// 	}

// 	is = (INPUT_STREAM)AToI(*dArgs[1]);

// 	if (is < 0 || is >= INPUT_STREAM_COUNT)
// 	{
// 		IStandard->base.pIF->lpConsole->printf(TString("Invalid input stream ID %d", is));
// 		return false;
// 	}

// 	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToCommand(&cmd, *dArgs[2]))
// 	{

// 		IStandard->base.pIF->lpConsole->printf(TString("Invalid command ID %d", cmd));
// 		return false;
// 	}

// 	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToInputDevice(&id, *dArgs[3]))
// 	{

// 		id = (INPUT_DEVICE)AToI(*dArgs[3]);

// 		if (id < 0 || id >= INPUT_DEVICE_COUNT)
// 		{
// 			IStandard->base.pIF->lpConsole->printf(TString("Invalid input device %d", id));
// 			return false;
// 		}
// 	}

// 	if (!g_pGInterface->pInput->GetPortCount(id))
// 	{
// 		IStandard->base.pIF->lpConsole->printf(TString("No devices of type %d available", id));
// 		return false;
// 	}







// 	bDevID = StrICmp(*dArgs[4], "ANY") ? (unsigned char)AToI(*dArgs[4]) : 254;


// 	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToBindTarget(&bBinding, &object, id, *dArgs[5]))
// 	{

// 		IStandard->base.pIF->lpConsole->printf(TString("Invalid bind target %s", *dArgs[5]));
// 		return false;
// 	}

// 	float rMinRange = -1.0f;
// 	float rMaxRange = 1.0f;
// 	float rScaler = 1.0f;

// 	if (dArgs.Length() > 6)
// 	{
// 		rMinRange = AToF(*dArgs[6]);

// 		if (dArgs.Length() > 7)
// 		{
// 			rMaxRange = AToF(*dArgs[7]);

// 			if (dArgs.Length() > 8)
// 			{
// 				rScaler = AToF(*dArgs[8]);
// 			}
// 		}
// 	}


// 	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->AddBinding(is, cmd, id, bDevID, object, bBinding, rMinRange, rMaxRange, rScaler);


// 	return true;
// }


// bool TConsoleCommandSetConfig::Execute(const TArray<TString>& dArgs) // NONMATCHING: needs TEInterface::lpConsole in EGInterface.h
// {
// 	if (dArgs.Length() < 5)
// 		return false;

// 	int deviceUID = AToI(*dArgs[1]);
// 	int configID = AToI(*dArgs[2]);

// 	COMMAND cmd;
// 	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToCommand(&cmd, *dArgs[3]))
// 	{
// 		IStandard->base.pIF->lpConsole->printf(TString("[TConsoleCommandSetConfig] Invalid command ID %d", cmd));
// 		return false;
// 	}

// 	INPUT_DEVICE device;
// 	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToInputDevice(&device, *dArgs[4]))
// 	{
// 		device = (INPUT_DEVICE)AToI(*dArgs[4]);
// 		if (device < 0 || device >= INPUT_DEVICE_COUNT)
// 		{
// 			IStandard->base.pIF->lpConsole->printf(TString("[TConsoleCommandSetConfig] Invalid input device %d", device));
// 			return false;
// 		}
// 	}

// 	unsigned char binding;
// 	INPUT_OBJECT inputObject;
// 	if (!static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StringToBindTarget(&binding, &inputObject, device, *dArgs[5]))
// 	{
// 		IStandard->base.pIF->lpConsole->printf(TString("Invalid bind target %s", *dArgs[5]));
// 		return false;
// 	}

// 	float minRange = -1.0f;
// 	float maxRange = 1.0f;
// 	float scalar = 1.0f;

// 	if (dArgs.Length() > 6)
// 	{
// 		minRange = AToF(*dArgs[6]);
// 		if (dArgs.Length() > 7)
// 		{
// 			maxRange = AToF(*dArgs[7]);
// 			if (dArgs.Length() > 8)
// 			{
// 				scalar = AToF(*dArgs[8]);
// 			}
// 		}
// 	}

// 	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->SetConfigBinding(deviceUID, configID, cmd, device, inputObject, binding, minRange, maxRange, scalar);

// 	return true;
// }

// bool TConsoleCommandQuit::Execute(const TArray<TString>&) // NONMATCHING: needs TEInterface::pEngine in EGInterface.h
// {
// 	g_pGInterface->pEngine->Sys_Quit();
// 	return true;
// }
