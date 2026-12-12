#include "bindstrings.h"


const char* g_rgpszInputDevices[] =
{
	"KEYBOARD",
	"MOUSE",
	"CONTROLLER"
};

const char* g_rgpszCommands[] =
{
	"COMMAND_FORWARD",
	"COMMAND_BACKWARD",
	"COMMAND_LEFT",
	"COMMAND_RIGHT",
	"COMMAND_PUNCH",
	"COMMAND_KICK",
	"COMMAND_JUMP",
	"COMMAND_STALK",
	"COMMAND_BLOCK",
	"COMMAND_USE",
	"COMMAND_RELOAD",
	"COMMAND_INVENTORY",
	"COMMAND_INVENTORY_PREV",
	"COMMAND_INVENTORY_NEXT",
	"COMMAND_INVENTORY_USE",
	"COMMAND_INVENTORY_EXAMINE",
	"COMMAND_INVENTORY_SELECT",
	"COMMAND_INVENTORY_EXIT",
	"COMMAND_CAMERA",
	"COMMAND_CAMERA_X",
	"COMMAND_CAMERA_Y",
	"COMMAND_CAMERA_Z",
	"COMMAND_GAME_START",
	"COMMAND_GAME_BACK",
	"COMMAND_EXT_1",
	"COMMAND_EXT_2",
	"COMMAND_EXT_3",
	"COMMAND_EXT_4",
	"COMMAND_EXT_5",
	"COMMAND_EXT_6",
	"COMMAND_EXT_7",
	"COMMAND_EXT_8",
	"COMMAND_PEEK_LEFT",
	"COMMAND_PEEK_RIGHT",
	"COMMAND_ROLL",
	"COMMAND_CAMERA_LEFT",
	"COMMAND_CAMERA_RIGHT",
	"COMMAND_SHOWHUD",
	"COMMAND_UI_LEFT",
	"COMMAND_UI_RIGHT",
	"COMMAND_UI_UP",
	"COMMAND_UI_DOWN",
	"COMMAND_UI_SELECT",
	"COMMAND_UI_DELETE",
	"COMMAND_UI_START",
	"COMMAND_UI_BACK",
	"COMMAND_UI_TABNEXT",
	"COMMAND_UI_TABPREV",
	"COMMAND_UI_BLACK",
	"COMMAND_UI_WHITE",
	"COMMAND_UI_X",
	"COMMAND_UI_Y",
	"COMMAND_UI_LEFT_TRIGGER",
	"COMMAND_UI_RIGHT_TRIGGER",
	"COMMAND_UI_STICKDOWN",
	"COMMAND_WEAPON_PREV",
	"COMMAND_WEAPON_NEXT",
	"COMMAND_WEAPON_SELECT",
	"COMMAND_WEAPON_PACK",
	"COMMAND_TURNLEFT",
	"COMMAND_TURNRIGHT",
	"COMMAND_CLIMB_UP",
	"COMMAND_CLIMB_DOWN",
	"COMMAND_TOGGLEHELD",
	"COMMAND_CHANGEWEAPONMODE",
	"COMMAND_LEFT_THUMBSTICK_BUTTON",
	"COMMAND_RIGHT_THUMBSTICK_BUTTON",
	"COMMAND_SKIP_CUTSCENE",
	"COMMAND_TOGGLERUN",
	"COMMAND_CROUCH"
};

const char* g_rgpszBindAxes[] =
{
	"AXIS_X",
	"AXIS_Y",
	"AXIS_Z",
	"AXIS_RX",
	"AXIS_RY",
	"AXIS_RZ"
};

const char* g_rgpszBindButtons[] =
{
	"BUTTON_0",
	"BUTTON_1",
	"BUTTON_2",
	"BUTTON_3",
	"BUTTON_4",
	"BUTTON_5",
	"BUTTON_6",
	"BUTTON_7",
	"BUTTON_8",
	"BUTTON_9",
	"BUTTON_10",
	"BUTTON_11",
	"BUTTON_12",
	"BUTTON_13",
	"BUTTON_14",
	"BUTTON_15"
};

const char* g_rgpszBindPov[] =
{
	"POV_UP",
	"POV_DOWN",
	"POV_LEFT",
	"POV_RIGHT"
};

const char* g_rgpszBindKeys[] =
{
	0,
	"KEY_ESCAPE",
	"KEY_1",
	"KEY_2",
	"KEY_3",
	"KEY_4",
	"KEY_5",
	"KEY_6",
	"KEY_7",
	"KEY_8",
	"KEY_9",
	"KEY_0",
	"KEY_MINUS",
	"KEY_EQUALS",
	"KEY_BACK",
	"KEY_TAB",
	"KEY_Q",
	"KEY_W",
	"KEY_E",
	"KEY_R",
	"KEY_T",
	"KEY_Y",
	"KEY_U",
	"KEY_I",
	"KEY_O",
	"KEY_P",
	"KEY_LBRACKET",
	"KEY_RBRACKET",
	"KEY_RETURN",
	"KEY_LCONTROL",
	"KEY_A",
	"KEY_S",
	"KEY_D",
	"KEY_F",
	"KEY_G",
	"KEY_H",
	"KEY_J",
	"KEY_K",
	"KEY_L",
	"KEY_SEMICOLON",
	"KEY_APOSTROPHE",
	"KEY_GRAVE",
	"KEY_LSHIFT",
	"KEY_BACKSLASH",
	"KEY_Z",
	"KEY_X",
	"KEY_C",
	"KEY_V",
	"KEY_B",
	"KEY_N",
	"KEY_M",
	"KEY_COMMA",
	"KEY_PERIOD",
	"KEY_SLASH",
	"KEY_RSHIFT",
	"KEY_MULTIPLY",
	"KEY_LMENU",
	"KEY_SPACE",
	"KEY_CAPITAL",
	"KEY_F1",
	"KEY_F2",
	"KEY_F3",
	"KEY_F4",
	"KEY_F5",
	"KEY_F6",
	"KEY_F7",
	"KEY_F8",
	"KEY_F9",
	"KEY_F10",
	"KEY_NUMLOCK",
	"KEY_SCROLL",
	"KEY_NUMPAD7",
	"KEY_NUMPAD8",
	"KEY_NUMPAD9",
	"KEY_SUBTRACT",
	"KEY_NUMPAD4",
	"KEY_NUMPAD5",
	"KEY_NUMPAD6",
	"KEY_ADD",
	"KEY_NUMPAD1",
	"KEY_NUMPAD2",
	"KEY_NUMPAD3",
	"KEY_NUMPAD0",
	"KEY_DECIMAL",
	0,
	0,
	0,
	"KEY_F11",
	"KEY_F12",
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	"KEY_F13",
	"KEY_F14",
	"KEY_F15",
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	"KEY_KANA",
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	"KEY_CONVERT",
	0,
	"KEY_NOCONVERT",
	0,
	"KEY_YEN",
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	"KEY_NUMPADEQUALS",
	0,
	0,
	"KEY_PREVTRACK",
	"KEY_AT",
	"KEY_COLON",
	"KEY_UNDERLINE",
	"KEY_KANJI",
	"KEY_STOP",
	"KEY_AX",
	"KEY_UNLABELED",
	0,
	0,
	0,
	0,
	"KEY_NUMPADENTER",
	"KEY_RCONTROL",
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	"KEY_NUMPADCOMMA",
	0,
	"KEY_DIVIDE",
	0,
	"KEY_SYSRQ",
	"KEY_RMENU",
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	"KEY_HOME",
	"KEY_UP",
	"KEY_PRIOR",
	0,
	"KEY_LEFT",
	0,
	"KEY_RIGHT",
	0,
	"KEY_END",
	"KEY_DOWN",
	"KEY_NEXT",
	"KEY_INSERT",
	"KEY_DELETE",
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	"KEY_LWIN",
	"KEY_RWIN",
	"KEY_APPS"
};










const char** GetInpuDevicesStringArray()
{
	return g_rgpszInputDevices;
}


const char** GetInpuCommandsStringArray()
{
	return g_rgpszCommands;
}


const char** GetBindAxesStringArray()
{
	return g_rgpszBindAxes;
}


const char** GetBindButtonsStringArray()
{
	return g_rgpszBindButtons;
}

const char** GetBindPovStringArray()
{
	return g_rgpszBindPov;
}

const char** GetBindKeysStringArray()
{
	return g_rgpszBindKeys;
}





int GetSizeOfInpuDevicesStringArray() { return sizeof(g_rgpszInputDevices); }





int GetSizeOfInpuCommandsStringArray() { return sizeof(g_rgpszCommands); }





int GetSizeOfBindAxesStringArray() { return sizeof(g_rgpszBindAxes); }





int GetSizeOfBindButtonsStringArray() { return sizeof(g_rgpszBindButtons); }





int GetSizeOfBindPovStringArray() { return sizeof(g_rgpszBindPov); }





int GetSizeOfBindKeysStringArray() { return sizeof(g_rgpszBindKeys); }
