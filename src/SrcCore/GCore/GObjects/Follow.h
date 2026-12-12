#ifndef FOLLOW_H
#define FOLLOW_H

#include "Controller.h"















































































class TAIFollowControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAIFollowControllerInfo>
{
public:
	PROPERTY_RTTI(TAIFollowControllerInfo, TAIBaseControllerInfo)
	TAIFollowControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);

	ICharacter* m_pFollow;
	int m_playerCommand;
	float m_hideDelay;
	float m_offsetFollowDelay;
};

enum EPlayerCommand {};
class TAIFollow : public TAIController
{
public:
	TAIFollow(TAI* pAI, TAIBaseControllerInfo* pInfo);

	int m_followID;
	float m_stalkFollowTime;
	int m_playerCommand;
	EPlayerCommand m_latentPlayerCommand;
	int m_playerCommandObjectID;
	int m_latentPlayerCommandObjectID;
	TVector m_playerCommandPosition;
	TVector m_latentPlayerCommandPosition;
	bool m_bPlayFailPathDialog;
	bool m_bLatentCommand;
	int m_playerCommandDialogThread;
	float m_followIdleTimer;
	float m_offsetStandIdleTimer;
	IObject* m_pMyHidePoint;
	TVector m_followPositionCache;
	bool m_bEvaluatedEnvironment;
	float m_hideDelay;
	float m_offsetFollowDelay;
	bool m_bEvaluatedOffset;
	TVector m_standOffset;
	bool m_standOffsetValid;
	TVector m_standOffsetPositionCache;
};

#endif
