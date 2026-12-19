#include "ps2main.h"

// Each character script's Force function; calling them links the scripts into the game.
void ForceRobert();
void ForceSophie();
void ForceLouvre_Patrol();
void ForceCop_Patrol();
void ForceMonk();
void ForceTeabing();
void ForceSilas();
void ForceDog();
void ForceBritish_Police_SWAT();
void ForceHeavy_Merc();
void ForceLight_Merc();
void ForceBasicCharacter();




void HackCharacters(bool pass)
{

	if (pass) ForceRobert();
	if (pass) ForceSophie();
	if (pass) ForceLouvre_Patrol();
	if (pass) ForceCop_Patrol();
	if (pass) ForceMonk();
	if (pass) ForceTeabing();
	if (pass) ForceSilas();
	if (pass) ForceDog();
	if (pass) ForceBritish_Police_SWAT();
	if (pass) ForceHeavy_Merc();
	if (pass) ForceLight_Merc();
	if (pass) ForceBasicCharacter();

}
