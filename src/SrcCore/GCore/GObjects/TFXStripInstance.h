#ifndef TFXSTRIPINSTANCE_H
#define TFXSTRIPINSTANCE_H

#include "TFXInstance.h"
#include "TFXStripTemplate.h"

class TGObjectBind;
class TStripBuildData;
class TPolyRenderer_Implement;
class TGMMesh;
class TGMAttachment;
class TAttachmentInfo;
class TIDString;











class TFXStripInstance : public TFXInstance
{
public:
	PROPERTY_RTTI(TFXStripInstance, TFXInstance)
	virtual ~TFXStripInstance();
	TFXStripInstance(TFXStripTemplate* pTemplate);
	virtual bool Init(TFXTemplate* pTemplate);
	virtual bool SetTemplate(TFXTemplate* pTemplate);
	virtual void Reset();
	virtual bool IsActive() const;
	virtual int Tick(float elapsed, IGroupEntity* pParent);
	virtual int Render(const TMatrix4& cameraPos, const TMatrix4&, float, const TGRenderParams& params);
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void RenderStrip(const TGRenderParams& params, const TVector& cameraPos);


	virtual bool GetBinding(int, TGObjectBind&) const { return false; }
	virtual bool GetBinding(int, TGObjectBind**) { return false; }
	virtual bool SetBinding(int, const TGObjectBind&) { return false; }




	virtual TFXType GetType() const { return FX_STRIP; }






	virtual bool GetEndFrameSegment(TStripSegment&) const { return false; }
	virtual bool RequiresFixedTick() const { return false; }

	virtual TString toString() const { return TString((const char*)0); }

	virtual void UpdateStrip(float elapsed);
	virtual void RenderStripDebug(const TGRenderParams&);
	virtual void TickTextureFrame(float elapsed);
	virtual void TickInterpolators(float elapsed);
	virtual bool CheckDeletion();
	bool m_persistent;
	TRGBA m_stripColor;
	float m_normalzedAge;
	TFXStripTemplate* m_props;
	bool m_active;
	bool m_cameraFacing;
	float m_alphaMul;
	float m_timeElapsed;
	float m_texFrameElapsed;
	int m_currentTextureFrame;
	TMatrix4* m_pOverrideMatrix;
	TPolyRenderer_Implement* m_draw;
	unsigned char unk68[0x14]; // m_segList, TCircularArray<TStripSegment> in StdList.h
	TStripFXInterpolator<float> m_fadeInSlider;
	TStripFXInterpolator<float> m_fadeOutSlider;
	TStripFXInterpolator<TRGBA> m_colorShifter;
	int m_totalSegsCreated;
	void RecordSegmentJoint(const TStripSegment& seg, const TStripBuildData& buildData);
	void InsertDegenerate(const TVector& start, const TVector& end);
	void PushNewSegment(const TStripSegment& seg);
};

// The strip subclasses share this binding type. No defining header is recorded.
class TGObjectBind
{
public:
	enum EBindType { BIND_NONE, BIND_POSITION };
	EBindType m_bindType;
	int m_objectID;
	TGMMesh* m_pMesh;
	short m_boneIndex;
	// gap (possible padding) +0xe..+0x10
	TVector m_offset;
	TGMAttachment* m_pAttachment;
	// gap (possible padding) +0x24..+0x30
	void SetOffset(const TVector& offset);
	EBindType GetType() const;
	bool GetBindPosition(TMatrix4& output) const;
	bool GetBindPosition(TVector& output) const;
	TGObjectBind& operator=(const TGObjectBind& copy);
	TGObjectBind(const TAttachmentInfo& scriptInfo);
	TGObjectBind(int objectID, const TIDString& attachmentName);
	TGObjectBind(int objectID, const TIDString& boneName, const TVector& boneOffset);
	TGObjectBind(int objectID, const TVector& offset);
	TGObjectBind(const TVector& position);
	TGObjectBind();
};

#endif
