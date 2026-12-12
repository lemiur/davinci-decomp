#include "TBoneBumpLibrary.h"
#include "TXMLPropertyTextStream.h"

// The library XML serializer normally instantiates the collection reader.
// The sphere reader needs the binary serializer's array calls to recover the original inlining.
template void TXMLPropertyTextStreamReader::XML_ElementList<TBumpCollection>(TXMLPropertyFormatter& f, const char* name, TArray<TBumpCollection>& list, int max);






// UNWRITTEN: void TOffset::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter in TXMLPropertyFormatter.h
// {


// }








// UNWRITTEN: void TBumpSphere::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter in TXMLPropertyFormatter.h
// {






// }

// UNWRITTEN: void TBumpCollection::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter in TXMLPropertyFormatter.h
// {







// }

// UNWRITTEN: void TBoneBumpLibrary::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter in TXMLPropertyFormatter.h
// {

// }
