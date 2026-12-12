#include "RenderInterface.h"
#include "StdMoviePS2.h"
#include "stdMemory.h"

TRendInfo rendInfo;
TRendState rendState;
const TIF_Standard_RenderToEngine* pEngineCallback;
TIF_Render_Implement* pRender;

// Pending the renderer base, constructor and state methods in StdMoviePS2.h.
TIF_Render_Implement* CreateHardwareRenderer();
TIF_Render* RenderInterface(TIF_Render_Implement*);
bool InitRendererState(TIF_Render_Implement*);
bool TermRendererState(TIF_Render_Implement*);





































TIF_Render* _R_PS2_InterfaceCreate(const TIF_Standard* pCallback, void*) // NONMATCHING: needs TIF_Render_Implement base, constructor and State_Init in StdMoviePS2.h
{
	pEngineCallback = static_cast<const TIF_Standard_RenderToEngine*>(pCallback);

	StdInterfaceAssign(pEngineCallback->base);

	MemSet(&rendInfo, 0, sizeof(rendInfo));
	MemSet(&rendState, 0, sizeof(rendState));



	pRender = CreateHardwareRenderer();

	if (!pRender)
		return 0;

	if (!InitRendererState(pRender))
		return 0;

	return RenderInterface(pRender);
}

bool _R_PS2_InterfaceDestroy(TIF_Standard*) // NONMATCHING: needs TIF_Render_Implement base and State_Term in StdMoviePS2.h
{
	if (!TermRendererState(pRender))
		return false;

	delete RenderInterface(pRender);
	pRender = 0;
	return true;
}
