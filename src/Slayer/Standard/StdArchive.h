#ifndef STDARCHIVE_H
#define STDARCHIVE_H

class TString;

// CodeWarrior puts the vtable pointer where the first virtual function is declared, so the data members
// come first: the debug info records them at +0x0..+0xc and the class at 0x14 bytes.
class TArchive
{
public:
	unsigned int version;
	unsigned int minRequiredVersion;
	bool m_bArchiveDefaults;
	TString* errorMessage;




























	virtual ~TArchive() {}
	virtual bool SeekPosition(int offset) = 0; // the other virtual functions are not reconstructed yet
};

#endif
