#ifndef STDPACK_H
#define STDPACK_H

// The pack is a serialized header followed by a sorted directory.
// Names and file data use offsets from the beginning of the pack.
class TPackFile
{
	struct TPackHeader
	{
		unsigned int m_version;
		unsigned int m_count;
		char m_ext[4];
	};

	struct TFileHeader
	{
		unsigned int m_nameIndex;
		unsigned int m_offset;
		unsigned int m_size;
	};

	TPackHeader* GetHeader() { return reinterpret_cast<TPackHeader*>(this); }
	TFileHeader* GetFileHeader(unsigned int index)
	{
		return reinterpret_cast<TFileHeader*>(GetHeader() + 1) + index;
	}
	int GetIndex(const char* fileName);

public:
	const char* GetName(unsigned int index)
	{
		return reinterpret_cast<const char*>(this) + GetFileHeader(index)->m_nameIndex;
	}
	void* GetData(unsigned int index)
	{
		return reinterpret_cast<unsigned char*>(this) + GetFileHeader(index)->m_offset;
	}
	void* GetData(const char* fileName);
	static void Verify();
};

#endif
