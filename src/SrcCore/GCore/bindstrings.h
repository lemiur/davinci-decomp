#ifndef BINDSTRINGS_H
#define BINDSTRINGS_H

extern const char* g_rgpszInputDevices[];
const char** GetInpuDevicesStringArray();
int GetSizeOfInpuDevicesStringArray();

extern const char* g_rgpszCommands[];
const char** GetInpuCommandsStringArray();
int GetSizeOfInpuCommandsStringArray();

extern const char* g_rgpszBindAxes[];
const char** GetBindAxesStringArray();
int GetSizeOfBindAxesStringArray();

extern const char* g_rgpszBindButtons[];
const char** GetBindButtonsStringArray();
int GetSizeOfBindButtonsStringArray();

extern const char* g_rgpszBindPov[];
const char** GetBindPovStringArray();
int GetSizeOfBindPovStringArray();

extern const char* g_rgpszBindKeys[];
const char** GetBindKeysStringArray();
int GetSizeOfBindKeysStringArray();

#endif
