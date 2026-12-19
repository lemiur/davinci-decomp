#ifndef TTELEMETRY_H
#define TTELEMETRY_H

#include "StdMathMatrix.h"
#include "StdDynArray.h"
#include "SceneMeshModelInstance.h"

// TTelemetryElement -- One recorded value that telemetry replays onto the world.
class TTelemetryElement
{
public:  virtual ~TTelemetryElement() {}
	virtual void PreRender() = 0;
	virtual void Render() = 0;
};





























// TTelemetryTransform -- An object's recorded matrix.
class TTelemetryTransform : public TTelemetryElement
{
public:
	virtual void PreRender();



	virtual void Render() {}

	int m_Id;
	TMatrix4 m_m;
};

// TTelemetryCharMesh -- A character's recorded bone snapshots.
class TTelemetryCharMesh : public TTelemetryElement
{
public:
	TTelemetryCharMesh(int id);
	virtual void PreRender();

	virtual void Render() {}

	int m_Id;
	TVector m_renderOffset;
	TArray<TBoneSnapshot> m_bones;
};

// TTelemetry -- Records and replays telemetry; this build only keeps the shell.
class TTelemetry
{
public:
	~TTelemetry();
	void Add(TTelemetryElement* pElement);
	static void Init();
	static void Exit();
	static void TickAll();
	static void PreRenderAll();
	static void RenderAll();

	static int m_activeCount;
	static bool m_bConsoleActive;
	static bool m_bFreeCamera;

	bool m_bActive;
	bool* m_bAlwaysRender;
	bool m_b2D;
	int m_size;
	int m_index;
	float m_userIndex;
	TArray<TArray<TTelemetryElement*> > m_telemetryElements;
};

#endif
