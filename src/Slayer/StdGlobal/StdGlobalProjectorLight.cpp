#include "stdGlobalProjectorLight.h"
#include "GameAPIScene.h"

static float ProjectorTangent(float angle)
{
	float sine, cosine;
	Vu0SinCos(angle, &sine, &cosine);
	return sine / cosine;
}

static void SetClipPlane(TPlane& plane, const TVectorP& normal, float distance)
{
	plane.n = normal;
	plane.d = distance;
}



TProjectorLight::TProjectorLight(const TFileName& texture, TEResInterface* resourceManager)
	: m_bIsActive(false), m_bIsAttenuated(true), m_bIsShadowConsidered(true), m_dirtyFlags(7), m_nearDist(0), m_farDist(0),
	  m_clipNearDist(-1), m_clipFarDist(-1), m_type(Invalid), m_fallOff(0), m_aspectRatio(1), m_colour(1, 1, 1, 1), m_hTexture(0), m_index(-1)
{
	m_bIsBoundToSector = false;
	m_bIsStatic = false;
	m_sectorID = -255;



	m_hTexture = resourceManager->Lock(texture, 0, 0);








}

TProjectorLight::~TProjectorLight()
{

}


static void SetClipPlane(TPlane& plane, const TVector& a, const TVector& b, const TVector& c)
{
	plane.n = Cross(a - b, a - c);
	plane.n.Normalize();
	plane.d = Dot(plane.n, b);
}



void TProjectorLight::UpdateProjector(const TMatrix4& cameraMatrix) // NONMATCHING: needs Vu0Tangent and inline VU0 vector subtraction and LengthSquared
{
	if (m_dirtyFlags & 2)
	{
		float xScale;
		float yScale;
		float width = 0.5f * m_fallOff;

		switch (m_type)
		{
		case Spherical:
			m_aspectRatio = 1.0f;
		case Orthographic:



			xScale = width;

			m_localProjMatrix.rz = TVector(0, 0, 1);
			m_localProjMatrix.rl = TVector(0.5f, 0.5f, 0);

			break;

		case Perspective:
			xScale = ProjectorTangent(width);


			m_localProjMatrix.rz = TVector(0.5f, 0.5f, 1);
			m_localProjMatrix.rl = TVector(0, 0, 0);

			break;
		default:

			xScale = 1.0f;
			break;
		}


		yScale = xScale * m_aspectRatio;

		m_localProjMatrix.rx = TVector(0.5f / xScale, 0, 0);
		m_localProjMatrix.ry = TVector(0, -0.5f / yScale, 0);

		m_xScale = xScale;
		m_yScale = yScale;
	}


	if (m_dirtyFlags & 3)
		Matrix4Mul(&m_projectorMatrix, &m_viewMatrix, &m_localProjMatrix);



	m_disCamera = (m_worldToCameraMatrix.rl - cameraMatrix.rl).LengthSquared();


	if (m_dirtyFlags & 6)
	{
		BuildPlane();
	}


	m_dirtyFlags &= ~7;
}



void TProjectorLight::BuildPlane() // NONMATCHING: needs Vu0Tangent and inline plane construction in Standard math
{
	float nearDist = m_clipNearDist;
	float farDist = m_clipFarDist;

	switch (m_type)
	{
	case Orthographic:
	{

		float w = 0.5f * m_fallOff;
		float h = w * m_aspectRatio;


		SetClipPlane(m_clip.m_clipPlane[0], TVectorP(0, 0, 1), nearDist);
		SetClipPlane(m_clip.m_clipPlane[1], TVectorP(0, 0, -1), -farDist);


		SetClipPlane(m_clip.m_clipPlane[2], TVectorP(1, 0, 0), -w);
		SetClipPlane(m_clip.m_clipPlane[3], TVectorP(-1, 0, 0), -w);
		SetClipPlane(m_clip.m_clipPlane[4], TVectorP(0, -1, 0), -h);
		SetClipPlane(m_clip.m_clipPlane[5], TVectorP(0, 1, 0), -h);


		m_clip.m_fastClipPlane.Set(m_clip.m_clipPlane);


		break;

	}
	case Perspective:
	{
		TVector corner[4];
		TVector near_corner[4];


		float w = farDist * ProjectorTangent(0.5f * m_fallOff);
		float h = w * m_aspectRatio;



		SetClipPlane(m_clip.m_clipPlane[0], TVectorP(0, 0, 1), nearDist);
		SetClipPlane(m_clip.m_clipPlane[1], TVectorP(0, 0, -1), -farDist);



		corner[0].Set(-w, h, farDist);
		corner[1].Set(w, h, farDist);
		corner[2].Set(-w, -h, farDist);
		corner[3].Set(w, -h, farDist);

		float nw = nearDist * ProjectorTangent(0.5f * m_fallOff);
		float nh = w * m_aspectRatio; // QUIRK: near height uses the far width in f20 at 00248d14.

		near_corner[0].Set(-nw, nh, nearDist);
		near_corner[1].Set(nw, nh, nearDist);
		near_corner[2].Set(-nw, -nh, nearDist);
		near_corner[3].Set(nw, -nh, nearDist);

		SetClipPlane(m_clip.m_clipPlane[2], corner[2], near_corner[0], corner[0]);
		SetClipPlane(m_clip.m_clipPlane[3], corner[1], near_corner[1], corner[3]);
		SetClipPlane(m_clip.m_clipPlane[4], corner[0], near_corner[0], corner[1]);
		SetClipPlane(m_clip.m_clipPlane[5], corner[3], near_corner[2], corner[2]);


		m_clip.m_fastClipPlane.Set(m_clip.m_clipPlane);
		break;
	}
	}


}

void TProjectorLight::SetViewMatrix(const TVector& orig, const TVector& target) // NONMATCHING: needs VU0 Normalize, Cross and rigid matrix inverse in Standard math
{
	m_dirtyFlags |= 1;
	TMatrix4& viewMtx = m_viewMatrix;
	TVector x, y, z;
	z = target - orig;
	z.Normalize();

	if (MAbs(z.y) >= 0.99999f)
		y.Set(0, 0, 1);
	else
		y.Set(0, 1, 0);

	x = Cross(y, z);
	x.Normalize();
	y = Cross(z, x);

	m_worldToCameraMatrix.rx = x;
	m_worldToCameraMatrix.ry = y;
	m_worldToCameraMatrix.rz = z;
	m_worldToCameraMatrix.rl = orig;
	viewMtx = InvertCameraMatrix(m_worldToCameraMatrix);
}


void TProjectorLight::SetWorldMatrix(const TMatrix4& matrix) // NONMATCHING: needs VU0 Identity and rigid inverse in StdMathMatrix.h
{
	m_dirtyFlags |= 1;
	TMatrix4& viewMtx = m_viewMatrix;
	if (m_type != Spherical)
	{

		viewMtx = InvertCameraMatrix(matrix);

		m_worldToCameraMatrix = matrix;
	}
	else
	{

		viewMtx.Identity();
		viewMtx.rl = matrix.rl * -1.0f;

		m_worldToCameraMatrix.Identity();
		m_worldToCameraMatrix.rl = matrix.rl;
	}
}


bool TProjectorLight::IsProjected(TVector& center, float radius) // NONMATCHING: needs inline TVector addition and LengthSquared in StdMathVector.h
{
	TMatrix4& viewMatrix = m_viewMatrix;
	bool retVal;

	if (m_type != Spherical)
	{















		retVal = m_clip.m_fastClipPlane.TestSphere(viewMatrix, center, radius, false) != 1;
	}
	else
	{


		TVector vec = viewMatrix.rl + center;
		float testRadius = m_xScale + radius;
		float radiusSquared = testRadius * testRadius;
		float distSquared = vec.LengthSquared();

		retVal = distSquared < radiusSquared;
	}

	return retVal;
}
