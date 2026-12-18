#ifndef SCENEMESHWORLD_H
#define SCENEMESHWORLD_H

#include "StdString.h"

class TMaterialManager_Creator;
class TMeshWorld;

// THeaderSLS and TMeshWorld_File: the debug info records them in TMaterialSplitter.cpp; SceneMeshWorld.cpp
// defines TMeshWorld_File's destructor and streams it.
class THeaderSLS
{
public:
	int fileVersion;
	int fileStage;
	TString name;
	int offsetToInstances;
};

class TMeshWorld_File
{
public:
	THeaderSLS header;
	TMaterialManager_Creator* pGeometryMaker;
	TMeshWorld* pWorld;
	TString readFailMessage;
	void* __pResourceManager_raw;
	int __resourceManager_length;

	~TMeshWorld_File();
};

#endif
