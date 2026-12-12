#ifndef MESHPROPERTIES_H
#define MESHPROPERTIES_H

#include "TProperty.h"
class TEResInterface;
class TGEntityProperties;
class TTextReader;
class TString;
















































































































class TGPropertyReader : public TRTTI
{
public:
	PROPERTY_RTTI(TGPropertyReader, TRTTI)

	virtual void Init(TEResInterface*) {}
	virtual void Term(TEResInterface*) {}
	virtual bool LoadPropertiesTable(TEResInterface*, TString&) { return false; }
	virtual bool ReadPropertiesTable(const TString&, TGEntityProperties*) { return false; }

	static TString L_ReadString(TTextReader& reader, unsigned int& stringIndex);
};

#endif
