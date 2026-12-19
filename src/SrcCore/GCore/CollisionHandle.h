#ifndef COLLISIONHANDLE_H
#define COLLISIONHANDLE_H

class ICharacter;
class TPRep;
class TCollisionHandler
{
public:
	static float m_time;
	static ICharacter* s_character;
	static void Profile(TPRep*, bool);
};

#endif
