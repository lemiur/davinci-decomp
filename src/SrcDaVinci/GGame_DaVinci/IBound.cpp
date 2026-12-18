#include "IBound.h"
#include "InstanceManager.h"
















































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





// UNWRITTEN: unsigned char IBound::Init()
// {






// }





// UNWRITTEN: void IBound::CreateCollision()
// {
//   TCollisionParams_Cylinder Params;
//   TCollisionParams_Sphere Params;
//   TCollisionParams_OBB Params;


























// }







// UNWRITTEN: void IBound::Event_Touch(const TEventParams_Touch&) { }







// UNWRITTEN: void IBound::Event_UnTouch(const TEventParams_UnTouch&) { }


































































// UNWRITTEN: void IBound::Render_Debug(const TGRenderParams&, const TDebugDrawOptions&) { }


// UNWRITTEN: unsigned char IBound::InBound(TVector& point)
// {
//   float HalfWidth;
//   float HalfLength;
//   TMatrix4& BoundMatrix;
//   TVector delta;
//   TPlane PlaneX;
//   TPlane PlaneY;
//   TPlane PlaneZ;
//   float Distance;

































// }











































































































































































// UNWRITTEN: TVector IBound::GetRandomPointInBound()
// {
//   TMatrix4& mat;
//   TVector output;
//   TVector2 circle;



































// }

// UNWRITTEN: TVector IBound::GetBottom() { }
// UNWRITTEN: TVector IBound::GetCenter() { }
// UNWRITTEN: TVector IBound::GetTop() { }
// UNWRITTEN: TVector IBound::GetLeft() { }
// UNWRITTEN: TVector IBound::GetRight() { }
// UNWRITTEN: TVector IBound::GetFront() { }
// UNWRITTEN: TVector IBound::GetBack() { }



// UNWRITTEN: char* IStairBound::GetScriptName() const { }




















// UNWRITTEN: void IStairBound::Event_Touch(const TEventParams_Touch& params)
// {










// }





// UNWRITTEN: void IStairBound::Event_UnTouch(const TEventParams_UnTouch& params)
// {









// }


// UNWRITTEN: char* IBrushStairCollision::GetScriptName() const { }
// UNWRITTEN: IBrushStairCollision::IBrushStairCollision()
// {







// }

// UNWRITTEN: unsigned int IBrushStairCollision::GenerateCollisionClass()
// {
//   unsigned int value;


// }

// UNWRITTEN: void IBrushStairCollision::Prop_Serialize()
// {


// }

// UNWRITTEN: unsigned char IBrushStairCollision::Init()
// {






// }








// UNWRITTEN: void IBrushStairCollision::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }
