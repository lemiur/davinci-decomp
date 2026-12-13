// Browser icon metadata and title character conversion.
#include "ps2MemoryCardUtil.h"
#include <string.h>

// Build the PS2 browser record and encode the title as Shift JIS.
class PS2IconSys
{
public:
	unsigned int m_Transparency;
	unsigned int m_BreakLoc;
	char m_szCopyIcon[64];
	char m_szDeleteIcon[64];
	char m_szListIcon[64];
	char m_szTitle[32];
	sceMcIconSys m_IconSysStruct;
	// PS2IconSys
	PS2IconSys()
	{
		memset(&m_IconSysStruct, 0, sizeof(m_IconSysStruct));
	}
	static unsigned short AsciiToSJIS(unsigned char ascii_code);
	void SetTitleString(TString title);
	bool Write(TMemCardFile* pFile);
	// SetAmbient
	void SetAmbient(float r, float g, float b)
	{
		m_IconSysStruct.Ambient[0] = r;
		m_IconSysStruct.Ambient[1] = g;
		m_IconSysStruct.Ambient[2] = b;
	}
};


// PS2IconSys::Write -- Encode the title and filenames before writing icon.sys.
inline bool PS2IconSys::Write(TMemCardFile* pFile)
{
	m_IconSysStruct.Head[0] = 'P';
	m_IconSysStruct.Head[1] = 'S';
	m_IconSysStruct.Head[2] = '2';
	m_IconSysStruct.Head[3] = 'D';
	m_IconSysStruct.Reserv1 = 0;
	m_IconSysStruct.Reserv2 = 0;

	unsigned short title[33];
	int i;
	int length = strlen(m_szTitle);
	const char* text = m_szTitle;
	for (i = 0; i < length; ++i)
	{
		unsigned short code = AsciiToSJIS(text[i]);
		title[i] = ((code >> 8) & 0xff) | ((code & 0xff) << 8);
	}
	title[i] = 0;
	memcpy(m_IconSysStruct.TitleName, title, sizeof(title));
	memcpy(m_IconSysStruct.FnameCopy, m_szCopyIcon, strlen(m_szCopyIcon));
	memcpy(m_IconSysStruct.FnameView, m_szListIcon, strlen(m_szListIcon));
	memcpy(m_IconSysStruct.FnameDel, m_szDeleteIcon, strlen(m_szDeleteIcon));
	return pFile->Write(reinterpret_cast<unsigned char*>(&m_IconSysStruct), sizeof(m_IconSysStruct), 0) != -1;
}





























































// SetupPS2Dir
bool SetupPS2Dir(TMemCardManager* pManager, unsigned int port, TString directoryName, TString, int)
{
	if (!pManager->IsOccupied(port))
		return false;

	TMemCard* pCard = pManager->GetCard(port);
	if (!pCard)
		return false;

	MemCardStatus status = pCard->ChangeDirectory(directoryName.pData);
	if (status != MemCardStatus::kSuccess)
		return false;


	TString dataFileName(directoryName);
	if (dataFileName.pData[0] == '/')
	{

		dataFileName.Remove(0, 1);
	}

	status = pCard->CreateFile(dataFileName.pData, TMemCard::ATTR_READ | TMemCard::ATTR_WRITE);
	if (status != MemCardStatus::kSuccess)
		return false;

	return true;
}
// PostSetupPS2Dir -- Write the icon image and its browser display settings.
bool PostSetupPS2Dir(TMemCardManager* pManager, unsigned int port, TString directoryName, TString iconTitle, int iconTitleBreak)
{
	if (!pManager->IsOccupied(port))
		return false;

	TMemCard* pCard = pManager->GetCard(port);
	if (!pCard)
		return false;

	MemCardStatus status = pCard->ChangeDirectory(directoryName.pData);
	if (status != MemCardStatus::kSuccess)
		return false;


	TString dataFileName(directoryName); // QUIRK: The stripped name is unused when writing the icons.
	if (dataFileName.pData[0] == '/')
	{

		dataFileName.Remove(0, 1);
	}





	int filesize = Icon_end - Icon_start;
	unsigned char* start = Icon_start;

	status = pCard->CreateFile("icon.ico", TMemCard::ATTR_READ | TMemCard::ATTR_WRITE);
	if (status != MemCardStatus::kSuccess)
		return false;

	TMemCardFile* pIconFile = pCard->OpenFile("icon.ico");
	if (!pIconFile)
		return false;

	int numWritten = pIconFile->Write(start, filesize, 0);
	if (numWritten != filesize)
	{
		pIconFile->Close();
		return false;
	}
	pIconFile->Close();


	PS2IconSys IconSys;



	IconSys.m_IconSysStruct.TransRate = 100;


	IconSys.SetTitleString(*iconTitle);


	IconSys.m_IconSysStruct.OffsLF = 2 * iconTitleBreak;


	strncpy(IconSys.m_szListIcon, "icon.ico", 64);


	strncpy(IconSys.m_szCopyIcon, "icon.ico", 64);


	strncpy(IconSys.m_szDeleteIcon, "icon.ico", 64);




	{
		int iv[4][4];
		iv[0][0] = 255;
		iv[0][1] = 0;
		iv[0][2] = 0;
		iv[0][3] = 0;


		iv[1][0] = 0;
		iv[1][1] = 255;
		iv[1][2] = 0;
		iv[1][3] = 0;


		iv[2][0] = 0;
		iv[2][1] = 0;
		iv[2][2] = 255;
		iv[2][3] = 0;


		iv[3][0] = 255;
		iv[3][1] = 255;
		iv[3][2] = 255;
		iv[3][3] = 0;

		memcpy(IconSys.m_IconSysStruct.BgColor, iv, sizeof(iv));
	}




	{
		float fv[3][4];
		fv[0][0] = 0.7f;
		fv[0][1] = 0.7f;
		fv[0][2] = 1.0f;
		fv[0][3] = 0.0f;


		fv[1][0] = 0.2f;
		fv[1][1] = 0.1f;
		fv[1][2] = 0.1f;
		fv[1][3] = 0.0f;


		fv[2][0] = 0.1f;
		fv[2][1] = 0.1f;
		fv[2][2] = 0.1f;
		fv[2][3] = 0.0f;

		memcpy(IconSys.m_IconSysStruct.LightColor, fv, sizeof(fv));
	}



	{
		float fv[3][4];
		fv[0][0] = 1.0f;
		fv[0][1] = 0.3f;
		fv[0][2] = -1.0f;
		fv[0][3] = 1.0f;

		fv[1][0] = -0.7f;
		fv[1][1] = 0.2f;
		fv[1][2] = 0.8f;
		fv[1][3] = 1.0f;

		fv[2][0] = 0.3f;
		fv[2][1] = -0.2f;
		fv[2][2] = 1.0f;
		fv[2][3] = 1.0f;

		memcpy(IconSys.m_IconSysStruct.LightDir, fv, sizeof(fv));
	}








	IconSys.SetAmbient(1.0f, 1.0f, 1.0f);



	status = pCard->CreateFile("icon.sys", TMemCard::ATTR_READ | TMemCard::ATTR_WRITE);
	if (status != MemCardStatus::kSuccess)
		return false;

	TMemCardFile* pFile = pCard->OpenFile("icon.sys");
	if (!pFile)
		return false;

	if (!IconSys.Write(pFile))
	{
		pFile->Close();
		return false;
	}

	pFile->Close();

	return true;
}



































































// PS2IconSys::SetTitleString -- Copy the title into the fixed-width icon field.
void PS2IconSys::SetTitleString(TString title)
{
	strncpy(m_szTitle, title.pData, sizeof(m_szTitle));
}











































































static unsigned short ascii_table[][2] =
{
	{0x824f, '0'},
	{0x8260, 'A'},
	{0x8281, 'a'}
};

static unsigned short ascii_special[][2] =
{
	{0x8140, ' '},
	{0x8149, '!'},
	{0x8168, '"'},
	{0x8194, '#'},
	{0x8190, '$'},
	{0x8193, '%'},
	{0x8195, '&'},
	{0x8166, '\''},
	{0x8169, '('},
	{0x816a, ')'},
	{0x8196, '*'},
	{0x817b, '+'},
	{0x8143, ','},
	{0x817c, '-'},
	{0x8144, '.'},
	{0x815e, '/'},
	{0x8146, ':'},
	{0x8147, ';'},
	{0x8171, '<'},
	{0x8181, '='},
	{0x8172, '>'},
	{0x8148, '?'},
	{0x8197, '@'},
	{0x816d, '['},
	{0x818f, '\\'},
	{0x816e, ']'},
	{0x814f, '^'},
	{0x8151, '_'},
	{0x8165, '`'},
	{0x816f, '{'},
	{0x8162, '|'},
	{0x8170, '}'},
	{0x8150, '~'}
};
















// PS2IconSys::AsciiToSJIS -- Use the symbol table for punctuation and ranges for letters and digits.
unsigned short PS2IconSys::AsciiToSJIS(unsigned char ascii_code)
{
	unsigned short sjis_code;
	unsigned char stmp;
	unsigned char stmp2 = 0;



	if (ascii_code >= ' ' && ascii_code <= '/')
		stmp2 = 1;

	else if (ascii_code >= '0' && ascii_code <= '9')
		stmp = 0;

	else if (ascii_code >= ':' && ascii_code <= '@')
		stmp2 = 11;

	else if (ascii_code >= 'A' && ascii_code <= 'Z')
		stmp = 1;

	else if (ascii_code >= '[' && ascii_code <= '`')
		stmp2 = 37;

	else if (ascii_code >= 'a' && ascii_code <= 'z')
		stmp = 2;

	else if (ascii_code >= '{' && ascii_code <= '~')
		stmp2 = 63;
	else

		return 0;

	if (stmp2)
		sjis_code = ascii_special[(ascii_code - ' ') - (stmp2 - 1)][0];
	else
		sjis_code = ascii_table[stmp][0] + ascii_code - ascii_table[stmp][1];

	return sjis_code;
}
