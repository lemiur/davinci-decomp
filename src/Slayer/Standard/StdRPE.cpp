#include "StdRPE.h"
#include "StdFile.h"
#include "StdFileName.h"
#include "StdString.h"

// Stand in for the unreconstructed string sorting caller.
template class detail::TArrayImpl<TString>;














































































































































bool TResourcePack::ReadIndex(const TString& file, TArray<TIndexEntry>& dRes)
{
	TFileReadStream fp(TFileName(*file), -1);
	if (!fp.Open())
		return false;

	TIndexHeader header;
	fp.Read(&header, sizeof(header));

	dRes.SetLength(header.entryCount);
	fp.Read(dRes.Data(), dRes.Length() * sizeof(TIndexEntry));

	fp.Close();

	return true;
}
