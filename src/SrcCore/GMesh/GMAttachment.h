#ifndef GMATTACHMENT_H
#define GMATTACHMENT_H

#include "StdMathQuat.h"
#include "StdIDString.h"

class TGMAttachment
{
public:
	TQuat m_offsetRot;
	TVector m_offsetPos;
	TMatrix4* m_pmBase;
	TIDString m_name;
	float m_fScale;
	TIDString m_bone;
	void* m_hAnim;
	short m_BoneIndex;
	bool m_bMayaTransform;
	bool m_bDelete;

	TGMAttachment(const TIDString& strName, const TMatrix4& mOffset, const TMatrix4* pmBase, bool bMayaTransform);
	TGMAttachment(const TIDString& strName, const TIDString& strBoneName, const TMatrix4& mOffset, const TMatrix4* pmBase, bool bMayaTransform);
	void SetupBone(void* hAnim, TIDString boneName);
	TMatrix4 GetWorld() const;
};

#endif
