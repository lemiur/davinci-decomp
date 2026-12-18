#ifndef EMRESOURCEHEADER_H
#define EMRESOURCEHEADER_H

#include "StdArchive.h"

// TEMResourceHeader -- The block that heads an engine resource file: the resource's name, the source it was
// built from, its build time and its format version.
class TEMResourceHeader
{
public:
	char name[32];
	char source[256];
	unsigned int timeAndDate;
	unsigned int version;







	virtual ~TEMResourceHeader() { }




















	virtual void Serialize(TArchive& archive)
	{
		archive.Serialize(name, sizeof(name));
		archive.Serialize(source, sizeof(source));
		archive << timeAndDate;
		archive << version;
	}
};

#endif
