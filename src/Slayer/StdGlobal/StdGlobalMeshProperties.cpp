#include "StdGlobalMeshProperties.h"
#include "TXMLPropertyTextStream.h"

// Emit the reader specializations until the formatter's XML_ElementList is available.
template void TXMLPropertyTextStreamReader::XML_ElementList<TMeshAttachmentInfo::TAttachment>(TXMLPropertyFormatter&, const char*, TArray<TMeshAttachmentInfo::TAttachment>&, int);
template void TXMLPropertyTextStreamReader::XML_ElementList<TMeshCapsuleInfo::TCapsule>(TXMLPropertyFormatter&, const char*, TArray<TMeshCapsuleInfo::TCapsule>&, int);
template void TXMLPropertyTextStreamReader::XML_ElementList<TMeshBoundInfo::TSphere>(TXMLPropertyFormatter&, const char*, TArray<TMeshBoundInfo::TSphere>&, int);
template void TXMLPropertyTextStreamReader::XML_ElementList<TMeshBoundInfo::TCylinder>(TXMLPropertyFormatter&, const char*, TArray<TMeshBoundInfo::TCylinder>&, int);
template void TXMLPropertyTextStreamReader::XML_ElementList<TMeshBoundInfo::TBox>(TXMLPropertyFormatter&, const char*, TArray<TMeshBoundInfo::TBox>&, int);
template void TXMLPropertyTextStreamReader::XML_ElementList<TMeshBoundInfo::TCapsule>(TXMLPropertyFormatter&, const char*, TArray<TMeshBoundInfo::TCapsule>&, int);








// void TMeshAttachmentInfo::TAttachment::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter.h
// {
// 	f.XML_Attr("name", m_name);
// 	f.XML_Attr("boneName", m_boneName);
// 	f.XML_Element("vector3", m_translation, "Translation", "id");
// 	f.XML_Element("quat", m_rotation, "Rotation", "id");
// }



// void TMeshAttachmentInfo::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter.h
// {
// 	f.XML_ElementList("Attachment", m_attachmentPoints, INT_MAX);
// }



// void TMeshCapsuleInfo::TCapsule::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter.h
// {
// 	f.XML_Attr("name", m_name);
// 	f.XML_Attr("boneName", m_boneName);
// 	f.XML_Attr("radius", m_radius);
// 	f.XML_Attr("opt1", m_userData1);
// 	f.XML_Attr("opt2", m_userData2);
// 	f.XML_Element("vector3", m_endPoint1, "EndPoint1", "id");
// 	f.XML_Element("vector3", m_endPoint2, "EndPoint2", "id");
// }



// void TMeshCapsuleInfo::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter.h
// {
// 	f.XML_ElementList("Capsule", m_capsules, INT_MAX);
// }



// void TMeshBoundInfo::TBound::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter.h
// {
// 	f.XML_Attr("Name", m_name);
// 	f.XML_Attr("File", m_dstFile);
// }



// void TMeshBoundInfo::TSphere::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter.h
// {
// 	TBound::XML_Serialize(f);
// 	f.XML_Attr("radius", m_radius);
// 	f.XML_Element("vector3", m_offset, "Offset", "id");
// }



// void TMeshBoundInfo::TCapsule::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter.h
// {
// 	TBound::XML_Serialize(f);
// 	f.XML_Attr("radius", m_radius);
// 	f.XML_Element("vector3", m_endPoint1, "EndPoint1", "id");
// 	f.XML_Element("vector3", m_endPoint2, "EndPoint2", "id");
// }



// void TMeshBoundInfo::TCylinder::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter.h
// {
// 	TBound::XML_Serialize(f);
// 	f.XML_Attr("radius", m_radius);
// 	f.XML_Attr("height", m_height);
// 	f.XML_Element("vector3", m_offset, "Offset", "id");
// 	f.XML_Element("quat", m_transform, "Transform", "id");
// }



// void TMeshBoundInfo::TBox::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter.h
// {
// 	TBound::XML_Serialize(f);
// 	f.XML_Element("vector3", m_offset, "Offset", "id");
// 	f.XML_Element("vector3", m_dims, "Dims", "id");
// 	f.XML_Element("quat", m_transform, "Transform", "id");
// }



// void TMeshBoundInfo::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter.h
// {
// 	f.XML_ElementList("Sphere", m_boundingSpheres, INT_MAX);
// 	f.XML_ElementList("Cylinder", m_boundingCylinders, INT_MAX);
// 	f.XML_ElementList("Box", m_boundingBoxes, INT_MAX);
// 	f.XML_ElementList("Capsule", m_boundingCapsules, INT_MAX);
// }



void TMeshBoundInfo::TBox::QueryBoundBoxPoints(TVector* dst, const TMatrix4* pAdditionalTransform) const // NONMATCHING: needs inline VU0 vector addition and transform list in Standard math
{
	TVector src[8];

	TVector minv(-m_dims.x * 0.5f, -m_dims.y * 0.5f, -m_dims.z * 0.5f);
	TVector maxv = minv + m_dims;

	src[0].Set(minv.x, minv.y, minv.z);
	src[1].Set(minv.x, minv.y, maxv.z);
	src[2].Set(minv.x, maxv.y, minv.z);
	src[3].Set(minv.x, maxv.y, maxv.z);
	src[4].Set(maxv.x, minv.y, minv.z);
	src[5].Set(maxv.x, minv.y, maxv.z);
	src[6].Set(maxv.x, maxv.y, minv.z);
	src[7].Set(maxv.x, maxv.y, maxv.z);

	TMatrix4 transform;
	m_transform.MakeMatrix(transform);
	transform.rl = m_offset;

	if (pAdditionalTransform)
	{
		TMatrix4 fullMatrix;
		Matrix4Mul(&fullMatrix, &transform, pAdditionalTransform);
		Transform(dst, src, fullMatrix);
	}
	else
		Transform(dst, src, transform);

}















































void TMeshBoundInfo::TBox::Transform(TVector* dst, const TVector* src, const TMatrix4& transform) // NONMATCHING: needs inline VU0 transform list in StdMathMatrix.h
{
	for (int i = 0; i < 8; ++i)
		Matrix4Transform(dst++, &transform, src++);
}
