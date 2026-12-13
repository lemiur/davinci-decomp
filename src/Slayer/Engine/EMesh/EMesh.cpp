// EMesh.cpp -- shared mesh-layer helpers.




















// Transition modes for a bone-animation swap: a mode outside this set is a
// plain transition (2), and a swap between two blendable modes needs none (0).























void EMBoneAnim_DetermineTransitionModes(unsigned char oldFlags, unsigned char newFlags, unsigned int& transModeOut, unsigned int& rotModeOut)
{
	if ((newFlags == 1 || newFlags == 10 || newFlags == 6) && (oldFlags == 1 || oldFlags == 10 || oldFlags == 6))
	{
		// both animations carry a blend mode: no transition

		transModeOut = 0;
		rotModeOut = 0;
		return;
	}


	transModeOut = 2;
	rotModeOut = 0;

}
