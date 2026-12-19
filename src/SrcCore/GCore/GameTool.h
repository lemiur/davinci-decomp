#ifndef GAMETOOL_H
#define GAMETOOL_H

#include "StdString.h"

// TGameTool -- Handles a tool mode named on the command line.
class TGameTool
{
public:
	static bool Execute(const TString& mode, const TString& params);
};

#endif
