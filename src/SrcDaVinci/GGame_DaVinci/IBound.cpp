#include "IBound.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacterDaVinci.h"
#include "CharScriptImplement.h"
#include "GCharGrappling.h"












































IMPLEMENT_INSTANCE(IBound, "IEntity")





IBound::IBound()
{
	m_CreateCollision = true;

	m_BoundRadius = 16.0f;
	m_BoundWidth = 64.0f;
	m_BoundHeight = 64.0f;
	m_BoundDepth = 64.0f;

	m_BoundType = 2;

	m_bCollideWithObjects = false;

	managerFlags = 0xC0;




}





















void IBound::Prop_Serialize()
{
	IObject::Prop_Serialize();

	__s_IBoundScriptDef.Prop_AddFlt("Bound Radius", m_BoundRadius, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;
	__s_IBoundScriptDef.Prop_AddFlt("Bound Width", m_BoundWidth, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;
	__s_IBoundScriptDef.Prop_AddFlt("Bound Height", m_BoundHeight, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;
	__s_IBoundScriptDef.Prop_AddFlt("Bound Depth", m_BoundDepth, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;

	TArray<const char*> BoundsType;
	BoundsType.Add("Sphere");
	BoundsType.Add("Cylinder");
	BoundsType.Add("Box");

	__s_IBoundScriptDef.Prop_AddDrp("Bounds Type", (unsigned int&)m_BoundType, 0, BoundsType)->nSlayEdPropType = 2;

	__s_IBoundScriptDef.Prop_AddBool("Create Collision", m_CreateCollision, 0);
}





bool IBound::Init()
{
	if (!IObject::Init())
		return false;

	CreateCollision();

	return true;
}





void IBound::CreateCollision()
{
	if (!m_CreateCollision)
	{
		SetManagerFlags(managerFlags & ~0x40);
		return;
	}

	TGO::Collision_SetParams(this, 2, 0);

	switch (m_BoundType)
	{
	case 1:
	{
		TCollisionParams_Cylinder Params(m_BoundRadius, m_BoundHeight, TVector(0.0f, 0.0f, 0.0f), 0, 8);
		TGO::Collision_Create(this, Params);
		break;
	}
	case 0:
	{
		TCollisionParams_Sphere Params(m_BoundRadius, 0, 8);
		TGO::Collision_Create(this, Params);
		break;
	}
	case 2:
	{
		TCollisionParams_OBB Params(TVector::ZERO, 0, 8);
		Params.GeneratePoints(m_BoundDepth, m_BoundWidth, m_BoundHeight);
		TGO::Collision_Create(this, Params);
	}
	}
}







void IBound::Event_Touch(const TEventParams_Touch&) { }







void IBound::Event_UnTouch(const TEventParams_UnTouch&) { }


































































void IBound::Render_Debug(const TGRenderParams&, const TDebugDrawOptions&) { }


bool IBound::InBound(TVector& point)
{
	float HalfWidth = 0.5f * m_BoundWidth;
	float HalfLength = 0.5f * m_BoundDepth;
	TMatrix4& BoundMatrix = Mtx_GetWorld();
	TVector delta;
	TPlane PlaneX, PlaneY, PlaneZ;
	PlaneX.Set(BoundMatrix.rx, BoundMatrix.rl);
	PlaneY.Set(BoundMatrix.ry, BoundMatrix.rl);
	PlaneZ.Set(BoundMatrix.rz, BoundMatrix.rl);
	float Distance;

	// m_BoundType: 0 sphere, 1 cylinder, 2 box (the Bounds Type choices)
	switch (m_BoundType)
	{
	case 0:
	default:
		delta = point - BoundMatrix.rl;
		return delta.LengthSquared() <= m_BoundRadius * m_BoundRadius;

	case 1:
		delta = point - BoundMatrix.rl;
		if (point.y < BoundMatrix.rl.y || point.y > BoundMatrix.rl.y + m_BoundHeight)
			return false;

		return delta.LengthHorizSquared() <= m_BoundRadius * m_BoundRadius;

	case 2:

		Distance = PlaneX * point;
		if (MAbs(Distance) >= HalfLength)
			return false;

		Distance = PlaneY * point;
		if (Distance >= m_BoundHeight || Distance <= 0.0f)
			return false;

		Distance = PlaneZ * point;
		if (MAbs(Distance) >= HalfWidth)
			return false;
	}
	return true;

}











































































































































































TVector IBound::GetRandomPointInBound()
{
	TMatrix4& mat = Mtx_GetWorld();
	TVector output;
	TVector2 circle;


	switch (m_BoundType)
	{
	default:
		// sphere

		output = TGO::RandInUnitSphere();
		output *= m_BoundRadius;
		output = mat.rl + output;

		break;

	case 1:
		// cylinder
		output = mat.rl;
		output.y += TGO::Rand(m_BoundHeight);
		circle = TGO::RandInUnitCircle();
		circle *= m_BoundRadius;
		output.x += circle.x;
		output.y += circle.y; // BUG: the circle's second axis lands on y, the height axis, not z

		break;

	case 2:
		// box
		output = mat.rl;
		output += mat.rx * (TGO::Rand(m_BoundDepth) - 0.5f * m_BoundDepth);
		output += mat.rz * (TGO::Rand(m_BoundWidth) - 0.5f * m_BoundWidth);
		output += mat.ry * TGO::Rand(m_BoundHeight);
	}



	return output;
}

TVector IBound::GetBottom() { return Mtx_GetPosition(); }
TVector IBound::GetCenter() { return Mtx_GetPosition() + Mtx_GetWorld().ry * (0.5f * m_BoundHeight); }
TVector IBound::GetTop() { return Mtx_GetPosition() + Mtx_GetWorld().ry * m_BoundHeight; }
TVector IBound::GetLeft() { return Mtx_GetPosition() + Mtx_GetWorld().rx * (0.5f * -m_BoundDepth) + Mtx_GetWorld().ry * (0.5f * m_BoundHeight); }
TVector IBound::GetRight() { return Mtx_GetPosition() + Mtx_GetWorld().rx * (0.5f * m_BoundDepth) + Mtx_GetWorld().ry * (0.5f * m_BoundHeight); }
TVector IBound::GetFront() { return Mtx_GetPosition() + Mtx_GetWorld().ry * (0.5f * m_BoundHeight) + Mtx_GetWorld().rz * (0.5f * m_BoundWidth); }
TVector IBound::GetBack() { return Mtx_GetPosition() + Mtx_GetWorld().ry * (0.5f * m_BoundHeight) + Mtx_GetWorld().rz * (0.5f * -m_BoundWidth); }



IMPLEMENT_INSTANCE(IStairBound, "IBound")




















void IStairBound::Event_Touch(const TEventParams_Touch& params)
{
	ICharacterDaVinci* pChar = rtti_cast<ICharacterDaVinci>(params.m_pObject);

	if (pChar)
	{
		if (pChar->pScriptData->m_grappleManager && pChar->pScriptData->m_grappleManager->m_enabled)
		{
			pChar->pScriptData->m_grappleManager->Break(); // a character stepping onto the stairs lets go
		}
	}

}





void IStairBound::Event_UnTouch(const TEventParams_UnTouch& params)
{
	ICharacterDaVinci* pChar = rtti_cast<ICharacterDaVinci>(params.m_pObject);

	if (pChar)
	{
		if (pChar->pScriptData->m_grappleManager && pChar->pScriptData->m_grappleManager->m_enabled)
		{
			pChar->ExecuteScript("UnTouchingStairs", 0.0f);
		}
	}
}


IMPLEMENT_INSTANCE(IBrushStairCollision, "IInvisibleBrush")
IBrushStairCollision::IBrushStairCollision()
{
	m_stairAngle = 0.0f;
	m_stairDownDirection.Set(0.0f, 0.0f, 0.0f);
	m_blockCamera = false;
	m_bBlockAIVision = false;
	m_blockChunks = false;
	m_blockPathNodes = false;
	m_bBlockProjectiles = false;
}

unsigned int IBrushStairCollision::GenerateCollisionClass()
{
	unsigned int value = IInvisibleBrush::GenerateCollisionClass();

	return value | 0x20000000; // the stairs' own class
}

void IBrushStairCollision::Prop_Serialize()
{
	IInvisibleBrush::Prop_Serialize();
	__s_IBrushStairCollisionScriptDef.Prop_AddFlt("Stair Down Angle", m_stairAngle, 0, 0.0f, 360.0f)->nSlayEdPropType = 2;
}

bool IBrushStairCollision::Init()
{
	if (!IInvisibleBrush::Init())
		return false;

	m_stairDownDirection.Set(-MSin(0.0174532924f * m_stairAngle), 0.0f, MCos(0.0174532924f * m_stairAngle)); // degrees to radians

	return true;
}








void IBrushStairCollision::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }
