#ifndef IPATHNODESWITCH_H
#define IPATHNODESWITCH_H
#include "IPathNode.h"











class IPathNodeSwitch : public IPathNodeBase
{
public:
	ENTITY_RTTI(IPathNodeSwitch, IPathNodeBase)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IPathNodeSwitch();
	virtual bool Init();
	virtual void Trigger();
	virtual void ApplyPathModify();
	virtual void UpdateConnections();
	virtual bool SetConnection(int index, bool bConnect);
	virtual bool DoesConnectionAngleUp(int index);
	bool m_bConnected; // +0x1e0
	bool m_bWalk; // +0x1e1
	bool m_bJump; // +0x1e2
	bool m_bFloat; // +0x1e3
	bool m_bLadder; // +0x1e4
	bool m_bZipLine; // +0x1e5
	bool m_bCanVault; // +0x1e6
	bool m_bCanCrouch; // +0x1e7
	bool m_bCanBalanceBeam; // +0x1e8
	bool m_bCanSlipperySlopeUp; // +0x1e9
	bool m_bCanSlipperySlopeDown; // +0x1ea
	bool m_bCanSlipperySlope; // +0x1eb
	bool m_bCanWallPaths; // +0x1ec
	bool m_bCanPipe; // +0x1ed
	bool m_bBreakThrough; // +0x1ee
	bool m_bCanFenceHole; // +0x1ef
	bool m_bCanVineClimb; // +0x1f0
	bool m_bCanWhipSwing; // +0x1f1
	bool m_bCanRopeSwing; // +0x1f2
	bool m_bCanWallHug; // +0x1f3
	bool m_bCanWallJump; // +0x1f4
	bool m_bCanLedgeGrab; // +0x1f5
	bool m_bCanWallClimb; // +0x1f6
	bool m_bPrecludeStepUp; // +0x1f7
	bool m_bMonkeyBars; // +0x1f8
	unsigned int m_NavigationFlags; // +0x1fc
	unsigned int m_mode; // +0x200
	float m_stepHeightAtoB; // +0x204
	float m_dropHeightAtoB; // +0x208
	float m_stepHeightBtoA; // +0x20c
	float m_dropHeightBtoA; // +0x210
	int m_indexAToB; // +0x214
	int m_indexBToA; // +0x218
	IPathNode* m_pNodeA; // +0x21c
	IPathNode* m_pNodeB; // +0x220
	void SetConnectionFlags(unsigned int& ConnectionFlags);
	IPathNodeSwitch();
};

#endif
