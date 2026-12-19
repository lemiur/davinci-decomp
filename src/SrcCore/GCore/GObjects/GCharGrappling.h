#ifndef GCHARGRAPPLING_H
#define GCHARGRAPPLING_H

class ICharacter;

class TGrappleManager
{
public:
	ICharacter* GetPartner(int index);
	void Break();

	bool m_enabled;
	// Members from m_allowTargetFacing through m_partners are not declared yet.
};

#endif
