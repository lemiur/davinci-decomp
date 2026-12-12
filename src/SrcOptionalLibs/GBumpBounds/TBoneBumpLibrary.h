#ifndef TBONEBUMPLIBRARY_H
#define TBONEBUMPLIBRARY_H

#include "StdDynArray.h"
#include "StdIDString.h"
#include "StdMathVector.h"

class TXMLPropertyFormatter;

class TOffset
{
public:
	TOffset() : offset(0.0f, 0.0f, 0.0f), mode(0) {}
	void XML_Serialize(TXMLPropertyFormatter& f);

	TVector offset;
	int mode;
};

class TBumpSphere
{
public:
	TBumpSphere() : mode(1), pushBackStrength(1.0f) { ID = 0; }
	void XML_Serialize(TXMLPropertyFormatter& f);

	int ID;
	float radius;
	TIDString boneName;
	int mode;
	float pushBackStrength;
	TOffset offset;
};

class TBumpCollection
{
public:
	void XML_Serialize(TXMLPropertyFormatter& f);

	int m_modetype;
	TArray<TBumpSphere> m_dSpheres;
};

class TBoneBumpLibrary
{
public:
	void XML_Serialize(TXMLPropertyFormatter& f);

	TArray<TBumpCollection> m_dBumps;
};

#endif
