#ifndef COLLISIONRENDER_H
#define COLLISIONRENDER_H

class TMatrix4;

// TCollisionRender -- Draws collision for debugging; empty in the release build.
class TCollisionRender
{
public:
	static void Render(const TMatrix4& matrix);
};

#endif
