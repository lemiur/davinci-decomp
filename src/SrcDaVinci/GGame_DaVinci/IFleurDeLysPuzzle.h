#ifndef IFLEURDELYSPUZZLE_H
#define IFLEURDELYSPUZZLE_H
#include "IStatic.h"
#include "IInvestigationMode.h"
#include "Types_Instance.h"
#include "StdMathMatrix.h"
#include "StdDynArray.h"
#include "StdString.h"
enum PuzzleControllerDirection { PUZZLE_CONTROL_NULL = 0, PUZZLE_CONTROL_UP = 1, PUZZLE_CONTROL_DOWN = 2, PUZZLE_CONTROL_LEFT = 3, PUZZLE_CONTROL_RIGHT = 4 }; // the debug info places this enum in IFleurDeLysPuzzle.cpp; the class prototype needs it here
#include "GMMesh.h"
class IFleurDeLysDisc : public IStatic
{
public:
	PROPERTY_RTTI(IFleurDeLysDisc, IStatic) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void UnGhost();
	virtual void Tick(const TGTickParams& params);
	virtual void Render(const TGRenderParams& params);
	virtual void RotateZ(float angle);
	virtual void DisableGlow();
	void Reset(); // reconstructed name
	bool m_isSelected; // +0x3f0
	bool m_isRotating; // +0x3f1
	bool m_isSolved; // +0x3f2
	int m_solvePos; // +0x3f4
	int m_startPos; // +0x3f8
	int m_currentPos; // +0x3fc
	int m_nextPos; // +0x400
	float m_angle; // +0x404
	float m_rotTime; // +0x408
	float m_startAngle; // +0x40c
	float m_endAngle; // +0x410
	TMatrix4 m_startMatrix; // +0x420
	float m_totalRotTime; // +0x460
	float m_rotationAngle; // +0x464
	IObject* m_triggerWhenRotated; // +0x468
	IObject* m_pHandle; // +0x46c
	TMatrix4 m_handleMatrix; // +0x470
	IObject* m_activateTrigger; // +0x4b0
	TSound m_soundRotateDisc; // +0x4b4
	TSound m_soundUseDisc; // +0x514
	int m_lastPost; // +0x574
	IFleurDeLysDisc();
};
// reconstructed name: Reset
inline void IFleurDeLysDisc::Reset()
{
	m_startMatrix = Mtx_GetWorld();
	m_currentPos = m_startPos;
	if (m_pHandle) m_handleMatrix = m_pHandle->Mtx_GetWorld();
	if (m_startPos > 0) RotateZ(m_startPos * m_rotationAngle);
	TGMMesh::SetGlowParams(TRGB(1.0f, 0.0f, 1.0f));
	m_lastPost = (int)(360.0f / m_rotationAngle - 1.0f);
}
class IFleurDeLysPuzzle : public IInvestigationMode
{
public:
	PROPERTY_RTTI(IFleurDeLysPuzzle, IInvestigationMode) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void InitInLevel();
	PuzzleControllerDirection GetControllerDirection(TVector2 controller);
	void SelectDisc(int index)
	{
		for (int i = 0; i < m_discList.Length(); i++)
		{
			if (i == index)
				((IFleurDeLysDisc*)m_discList[i])->m_isSelected = true;
			else
				((IFleurDeLysDisc*)m_discList[i])->m_isSelected = false;
		}
	}
	TArray<int> m_discList; // +0x2b0 DWARF: element type not recorded; retail emits TArray<int>::~TArray and the script list API takes TArray<int>&, so elements cast to IFleurDeLysDisc*
	int m_currentDisc; // +0x2bc
	float m_selectionTime; // +0x2c0
	bool m_moveRight; // +0x2c4
	bool m_startCountdown; // +0x2c5
	float m_rotationAngle; // +0x2c8
	bool m_overrideCamera; // +0x2cc
	bool m_mouseDrag; // +0x2cd
	IFleurDeLysPuzzle();
};

#endif // IFLEURDELYSPUZZLE_H
