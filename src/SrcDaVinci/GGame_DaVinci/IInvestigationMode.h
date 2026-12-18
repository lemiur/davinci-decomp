#ifndef IINVESTIGATIONMODE_H
#define IINVESTIGATIONMODE_H
#include "IEntity.h"
#include "StdString.h"
#include "StdDynArray.h"
#include "StdMathVector.h"

// The debug info places IInvestigationMode in IInvestigationMode.cpp; this
// header is created here because the puzzle units reach the class from it.
class TCamComInvestigationMode;
class TButtonPrompt;
class TNewScreenItem;
class TTextScreenItem;
class IPuzzleHint;
class IInvestigationPoint;
class ICameraControl;
class TCamComBlending;
class IDynamicProjector;

class IInvestigationMode : public IEntity
{
public:
	PROPERTY_RTTI(IInvestigationMode, IEntity)
	TVector m_lastCameraFocalPoint; // +0x1e0
	TVector m_lastCameraPosition; // +0x1f0
	TCamComInvestigationMode* m_cameraComponent; // +0x200
	TButtonPrompt* m_examineScreenItem; // +0x204
	TNewScreenItem* m_takeScreenItem; // +0x208
	TTextScreenItem* m_hoverTextItem; // +0x20c
	TNewScreenItem* m_exitScreenItem; // +0x210
	TNewScreenItem* m_backScreenItem; // +0x214
	TNewScreenItem* m_resetScreenItem; // +0x218
	TButtonPrompt* m_panScreenItem; // +0x21c
	IPuzzleHint* m_pPuzzleHint; // +0x220
	unsigned char m_isCameraStationary; // +0x224
	unsigned char m_overrideHUD; // +0x225
	unsigned char m_overrideSolve; // +0x226
	unsigned char m_active; // +0x227
	unsigned char m_hidePlayer; // +0x228
	unsigned char m_disableCameraBlend; // +0x229
	unsigned char m_selfUntrigger; // +0x22a
	unsigned char m_isBlurring; // +0x22b
	float m_panWidth; // +0x22c
	float m_panHeight; // +0x230
	float m_distanceToObject; // +0x234
	float m_cameraAcceleration; // +0x238
	float m_maxCameraSpeed; // +0x23c
	float m_cameraSmoothTime; // +0x240
	float m_defaultCameraBlendTime; // +0x244
	float m_inputDelay; // +0x248
	TIDString m_panTextTag; // +0x24c
	IObject* m_triggerWhenComplete; // +0x250
	IObject* m_triggerWhenExited; // +0x254
	IObject* m_triggerOnReset; // +0x258
	IInvestigationPoint* m_pointBeingExamined; // +0x25c
	ICameraControl* m_camera; // +0x260
	IInvestigationMode* m_child; // +0x264
	IInvestigationMode* m_parent; // +0x268
	IInvestigationPoint* m_parentPoint; // +0x26c
	TCamComBlending* m_blender; // +0x270
	IDynamicProjector* m_projector; // +0x274
	TArray<int> m_pointsOfInterest; // +0x278 DWARF: element type not recorded
	TVector m_startOffset; // +0x290
	unsigned char m_returnedFromCutscene; // +0x2a0
	unsigned char m_denyTrigger; // +0x2a1
	virtual void PostRender(const TGRenderParams& params);
	virtual bool SerializeSaveGame(TArchive& archive);
	virtual bool Init();
	virtual void Prop_Serialize(); virtual void UnTrigger(); virtual void InitInLevel(); virtual void Trigger();
	void Solve();
	IInvestigationMode();
};
// Partial declaration reconstructed for IFleurDeLysPuzzle::Trigger; the complete recorded class also has its camera-component base layout.
class TCamComInvestigationMode
{
public:
	void SetFocalPoint(float x, float y, float z);
	void SetPos(float x, float y, float z);
};

#endif // IINVESTIGATIONMODE_H
