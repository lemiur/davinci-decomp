#include "TBoneBumpLibrary.h"
#include "TXMLPropertyTextStream.h"

// Retail instantiates this from the library's XML serializer, which is not reconstructed yet; until then the
// instance is named explicitly.
template void TXMLPropertyTextStreamReader::XML_ElementList<TBumpCollection>(TXMLPropertyFormatter& f, const char* name, TArray<TBumpCollection>& list, int max);
