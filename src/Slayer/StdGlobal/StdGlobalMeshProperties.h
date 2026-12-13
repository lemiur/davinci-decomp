#ifndef STDGLOBALMESHPROPERTIES_H
#define STDGLOBALMESHPROPERTIES_H

#include "StdDynArray.h"
#include "StdIDString.h"
#include "StdString.h"
#include "StdMathMatrix.h"
#include "StdMathQuat.h"

class TXMLPropertyFormatter;

class TMeshAttachmentInfo
{
public:
	struct TAttachment
	{
		TIDString m_name;
		TIDString m_boneName;
		TVector m_translation;
		TQuat m_rotation;
		TAttachment() : m_translation(0, 0, 0), m_rotation(true) {}
		void XML_Serialize(TXMLPropertyFormatter& f);
	};

	TArray<TAttachment> m_attachmentPoints;
	void XML_Serialize(TXMLPropertyFormatter& f);
};

class TMeshCapsuleInfo
{
public:
	struct TCapsule
	{
		TIDString m_name;
		TIDString m_boneName;
		float m_radius;
		float m_userData1;
		float m_userData2;
		TVector m_endPoint1;
		TVector m_endPoint2;
		TCapsule() : m_radius(0), m_userData1(0), m_userData2(0), m_endPoint1(0, 0, 0), m_endPoint2(0, 0, 0) {}
		void XML_Serialize(TXMLPropertyFormatter& f);
	};

	TArray<TCapsule> m_capsules;
	void XML_Serialize(TXMLPropertyFormatter& f);
};

class TMeshBoundInfo
{
public:
	enum TBoundType
	{
		MESHBOUND_Sphere,
		MESHBOUND_Cylinder,
		MESHBOUND_Box,
		MESHBOUND_Capsule
	};

	struct TBound
	{
		TIDString m_name;
		TString m_dstFile;
		virtual TBoundType GetType() const = 0;
		void XML_Serialize(TXMLPropertyFormatter& f);
	};



















	struct TSphere : public TBound
	{
		float m_radius;
		TVector m_offset;
		TSphere() : m_radius(0), m_offset(0, 0, 0) {}
		virtual TBoundType GetType() const { return MESHBOUND_Sphere; }
		void XML_Serialize(TXMLPropertyFormatter& f);
	};

	struct TCylinder : public TBound
	{
		float m_radius;
		float m_height;
		TVector m_offset;
		TQuat m_transform;
		TCylinder() : m_radius(0), m_height(0), m_offset(0, 0, 0), m_transform(true) {}
		virtual TBoundType GetType() const { return MESHBOUND_Cylinder; }
		void XML_Serialize(TXMLPropertyFormatter& f);
	};

	struct TBox : public TBound
	{
		TVector m_offset;
		TVector m_dims;
		TQuat m_transform;
		TBox() : m_offset(0, 0, 0), m_dims(0, 0, 0), m_transform(true) {}
		virtual TBoundType GetType() const { return MESHBOUND_Box; }
		void XML_Serialize(TXMLPropertyFormatter& f);
		void QueryBoundBoxPoints(TVector* dst, const TMatrix4* pAdditionalTransform) const;
		static void Transform(TVector* dst, const TVector* src, const TMatrix4& transform);
	};

	struct TCapsule : public TBound
	{
		float m_radius;
		TVector m_endPoint1;
		TVector m_endPoint2;
		virtual TBoundType GetType() const { return MESHBOUND_Capsule; }
		TCapsule() : m_radius(0), m_endPoint1(0, 0, 0), m_endPoint2(0, 0, 0) {}
		void XML_Serialize(TXMLPropertyFormatter& f);
	};

	TArray<TSphere> m_boundingSpheres;
	TArray<TCylinder> m_boundingCylinders;
	TArray<TBox> m_boundingBoxes;
	TArray<TCapsule> m_boundingCapsules;
	void XML_Serialize(TXMLPropertyFormatter& f);
};

#endif
