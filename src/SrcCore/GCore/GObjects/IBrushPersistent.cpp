// Line table: IBrushPersistent.h, TProperty.h, ps2_vu0.h, GOTypes.h, InstanceManager.h





























































































































// UNWRITTEN: char* IBrushPersistent::GetScriptName() const { }













// UNWRITTEN: IBrushPersistent::IBrushPersistent()
// {

































































































// }
// UNWRITTEN: IBrushPersistent::~IBrushPersistent()
// {








// }


















// UNWRITTEN: unsigned char IBrushPersistent::Init()
// {
//   TCollisionParams_BSP collision;






























































































// }


// UNWRITTEN: unsigned int IBrushPersistent::GenerateCollisionClass()
// {
//   unsigned int value;






































// }

// UNWRITTEN: unsigned char IBrushPersistent::ModifiesPath(const unsigned char&, const TVector& v1, const TVector& v2)
// {
//   TCollision coll;



// }














// UNWRITTEN: void IBrushPersistent::ModifyPath(TPathNodeConnection& connection)
// {

// }

// UNWRITTEN: unsigned char IBrushPersistent::Moveable() const
// {

// }

// UNWRITTEN: unsigned char IBrushPersistent::ExportCollision() const
// {

// }

// UNWRITTEN: unsigned char IBrushPersistent::Cine_IsEventTypeSupported(int nType)
// {



// }

// UNWRITTEN: void IBrushPersistent::UnblockPortals()
// {










// }




// UNWRITTEN: unsigned char IBrushPersistent::QueryMeshStatus(int&, bool&) { }



















































// UNWRITTEN: unsigned char IBrushPersistent::Reaction_IsBreakable() const
// {

// }


// UNWRITTEN: void IBrushPersistent::Event_Die(TEventParams_Die& params)
// {

















// }
// UNWRITTEN: void IBrushPersistent::Mtx_SetRelative(const TMatrix4& relative, bool applyDeltaToChildren)
// {
//   TMatrix4 matrix_previous;
//   TMatrix4 matrix_current;
//   TRotation transform_rotation;
//   TVector transform_position;






































// }




// UNWRITTEN: void IBrushPersistent::Event_Touch(const TEventParams_Touch&) { }

// UNWRITTEN: void IBrushPersistent::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output)
// {
//   ICharacter* pChar;
//   ICharacter* pOwner;
//   ICharacter* pChar;
//   TVector delta;
//   unsigned char status;
//   ICharacter* pChar;
//   TGDamage damage;


















































































































// }
// UNWRITTEN: void IBrushPersistent::Tick(const TGTickParams& params)
// {


































































// }

// UNWRITTEN: void IBrushPersistent::Cine_Tick(float fElapsed)
// {




















// }

// UNWRITTEN: unsigned char IBrushPersistent::Cine_SetTime(float fTime)
// {
//   unsigned char bReturn;




// }























// UNWRITTEN: unsigned char IBrushPersistent::Render_Init(TRenderGameData* pData)
// {












// }







// UNWRITTEN: void IBrushPersistent::Render(const TGRenderParams& params)
// {
//   TVector center;
//   float alpha;



















































// }

// UNWRITTEN: void IBrushPersistent::Prop_Serialize()
// {





























































































// }

// UNWRITTEN: void IBrushPersistent::Ghost()
// {








// }

// UNWRITTEN: void IBrushPersistent::UnGhost()
// {








// }

// UNWRITTEN: void IBrushPersistent::Event_Delete()
// {




// }

// UNWRITTEN: void IBrushPersistent::Set_FadeOpacity(float opacity, TArray<IObject*>* pdLinkedObjects)
// {












// }

// UNWRITTEN: void IBrushPersistent::SerializeProperties(TArchive& aArchive)
// {






// }





// UNWRITTEN: unsigned char IBrushPersistent::Sleep_AttemptToSleep()
// {

// }

// UNWRITTEN: void IBrushPersistent::Mtx_SetWorld(const TMatrix4& input)
// {



// }

// UNWRITTEN: unsigned char IBrushPersistent::StaticMeshesCastShadows()
// {

// }














































































































































































// UNWRITTEN: void IBrushPersistent::Trigger()
// {
//   TGDamage aGDamage;
//   TGDamage damage;





























// }

// UNWRITTEN: void IBrushPersistent::Event_TakeDamage(TEventParams_TakeDamage& params)
// {





























// }






























// UNWRITTEN: TTextureMaterialType IBrushPersistent::GetTextureMaterialType(int nSubIndex)
// {

// }



// UNWRITTEN: void IBrushPersistent::Event_CineStart()
// {

// }



// UNWRITTEN: void IBrushPersistent::Event_CineEnd()
// {

// }




// UNWRITTEN: char* IInvisibleBrush::GetScriptName() const { }

// UNWRITTEN: IInvisibleBrush::IInvisibleBrush()
// {





// }
// UNWRITTEN: IInvisibleBrush::~IInvisibleBrush()
// {
// }
// UNWRITTEN: unsigned char IInvisibleBrush::Init()
// {





// }
// UNWRITTEN: void IInvisibleBrush::Prop_Serialize()
// {




// }






// UNWRITTEN: char* ICameraBlocker::GetScriptName() const { }

// UNWRITTEN: ICameraBlocker::ICameraBlocker()
// {




// }
// UNWRITTEN: ICameraBlocker::~ICameraBlocker()
// {
// }
// UNWRITTEN: unsigned char ICameraBlocker::Init()
// {




// }

// UNWRITTEN: void ICameraBlocker::Prop_Serialize()
// {







// }
