#ifndef BINDSTRINGS_H
#define BINDSTRINGS_H

// Command and stream IDs are shared by the bindings, TCommandManager and TGO.
enum INPUT_STREAM { INPUT_STREAM_INVALID = -1, INPUT_STREAM_0, INPUT_STREAM_1, INPUT_STREAM_2, INPUT_STREAM_3, INPUT_STREAM_COUNT };
enum COMMAND { COMMAND_INVALID = -1, COMMAND_FORWARD, COMMAND_BACKWARD, COMMAND_LEFT, COMMAND_RIGHT, COMMAND_COUNT = 70 };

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
