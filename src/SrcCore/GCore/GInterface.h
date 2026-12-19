#ifndef GINTERFACE_H
#define GINTERFACE_H

class TEInterface;
extern TEInterface* g_pGInterface;

// The game's engine interface, set once at startup.
void Interface_SetGameInterface(TEInterface* pInterface);











inline TEInterface* Interface_GetGameInterface() { return g_pGInterface; }

#endif
