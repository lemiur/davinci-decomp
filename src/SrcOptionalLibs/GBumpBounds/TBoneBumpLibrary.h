#ifndef TBONEBUMPLIBRARY_H
#define TBONEBUMPLIBRARY_H

#include "StdDynArray.h"
#include "StdIDString.h"
#include "StdMathVector.h"

class TXMLPropertyFormatter;

class TOffset
{
public:
	TVector offset;
	int mode;
};

class TBumpSphere
{
public:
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

#endif
