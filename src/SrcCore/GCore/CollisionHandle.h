#ifndef COLLISIONHANDLE_H
#define COLLISIONHANDLE_H

class ICharacter;
class TCollisionHandler
{
public:
	static float m_time;
	static ICharacter* s_character;
	// Only the static collision context has been recovered.
};

#endif
