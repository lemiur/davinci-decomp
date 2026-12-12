#include "PS2_State.h"
#include "stdMemory.h"












TVariableStack::TVariableStack() : nEntry(0) { MemSet(value, 0, sizeof(value)); }

























































// UNWRITTEN: /* static */ unsigned char TIF_Render_Implement::State_Init()
// {








































// }

// UNWRITTEN: /* static */ unsigned char TIF_Render_Implement::State_Term()
// {







// }















































// UNWRITTEN: unsigned char TIF_Render_Implement::State_SetFogParams(const TRGBA& color, float nearDistance, float farDistance, float density)
// {








// }

// UNWRITTEN: unsigned char TIF_Render_Implement::State_PushVar(ERenderVariable pVar)
// {
//   TVariableStack& entry;





// }

// UNWRITTEN: unsigned char TIF_Render_Implement::State_PopVar(ERenderVariable pVar)
// {
//   TVariableStack& entry;
//   unsigned int value;










// }


// UNWRITTEN: unsigned char TIF_Render_Implement::State_GetVar(ERenderVariable pVar, unsigned int* pDst)
// {


// }

// UNWRITTEN: unsigned char TIF_Render_Implement::State_SetVar(ERenderVariable pVar, unsigned int pValue)
// {
//   TVariableStack& entry;







// }













// UNWRITTEN: unsigned char TIF_Render_Implement::State_SetGamma(float, float, bool) { }
