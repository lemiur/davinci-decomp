#include "TMenuTypes.h"
#include "GO.h"
#include "TGCoreInterface.h"
#include "stdMemory.h"
// flags: -inline auto,deferred,level=8,bottomup
// TGUIFont's destructor inlines the base destructor but calls Deinit and GetCount at 004026fc and 00402704.
#include "StdAssert.h"
#include "StdFileName.h"
#include "StdTextReader.h"
#include "EGInterface.h"
#include "GameAPIScene.h"
#include "EGlobalInterfaceTexture.h"







void* TMenuProps::Prop_GetPropertyDataPtr() { return this; }



TArray<TProperty*>& TMenuProps::Prop_GetPropertyArray() { return GetPropertyArray(); }


TProperty* TMenuProps::Prop_FindProperty(const char* pszDesc)
{
	return FindProperty(pszDesc, false);
}


























































































































































class TFontResourceTrack
{
public:
	char m_name[64];
	int m_instanceCount;
	void* m_handle;
	TFontResourceTrack* m_pNext;
};

TFontResourceTrack* TGUIFont::s_pFontList = 0;






TGUIFont::TGUIFont()
{
	m_ID = 0;
	m_Name = "Unnamed";
	m_DataFile = "Interfc\\Fonts\\stdfont.txt";
	m_FontHandle = 0;
	m_RealFontRealHandle = 0;
	m_LoadMode = "";
	m_bUseCustomColor = false;
	m_Scale = 1.0f;
}

TGUIFont::TGUIFont(int ID, const char* name, const char* pFile, float scale)
{
	m_ID = ID;
	m_Name = TString(name);
	m_DataFile = TString(pFile);
	m_Color.Set(1.0f, 1.0f, 1.0f);
	m_FontHandle = 0;
	m_bUseCustomColor = false;
	m_Scale = scale;

	InitHandle();
}

TGUIFont::~TGUIFont()
{

	if (m_RealFontRealHandle)
	{
		TFontResourceTrack* pPrev = 0;
		TFontResourceTrack* pScan = s_pFontList;
		while (pScan)
		{
			if (!StrICmp(*m_DataFile, pScan->m_name))
			{

				if (--pScan->m_instanceCount == 0)
				{
					if (pPrev)
						pPrev->m_pNext = pScan->m_pNext;
					else
					{

						s_pFontList = pScan->m_pNext;
					}

					TGOFont::FontDestroy(m_RealFontRealHandle);
					delete pScan;
				}
				break;
			}
			pPrev = pScan;
			pScan = pScan->m_pNext;
		}
	}
}

void TGUIFont::Prop_Serialize()
{
	Prop_AddStr("Name", m_Name, 0);
	Prop_AddStr("File", m_DataFile, 0);
	Prop_AddClr("Color", m_Color, 0);

	TArray<TString> aNameList;
	TArray<int> aFlagList;
	TGCoreInterface::GetGCoreInterface()->GetGameModeNames(aNameList, aFlagList);
	TArray<const char*> aDropList;
	aDropList.Add("");
	for (int i = 0; i < aNameList.Length(); ++i)
		aDropList.Add(*aNameList[i]);
	Prop_AddDrpStr("Load mode", m_LoadMode, 0, aDropList);
}

void TGUIFont::InitHandle() // NONMATCHING: bytes match, missing row 342 on the second texture cache result
{
	bool found = false;
	for (TFontResourceTrack* pScan = s_pFontList; pScan; pScan = pScan->m_pNext)
	{
		if (!StrICmp(pScan->m_name, *m_DataFile))
		{
			found = true;
			pScan->m_instanceCount++;
			m_RealFontRealHandle = pScan->m_handle;
			break;
		}
	}

	if (!found)
	{



		TTextReaderParams textparams(" ", "", " ", "");
		textparams.bReturnDelimiters = textparams.bReturnSeparators = false;

		TString textFileName(m_DataFile);
		textFileName.Path_GetPath();
		textFileName.Append(m_Name);

		TTextReader* pReader = IStandard->base.pIF->pRes->TextFileLock(textFileName, 16, textparams, 0);



		if (m_DataFile.FindNext(m_Name, 0, false) == -1)
		{
			IStandard->base.pIF->pRes->Unlock(pReader);

			textFileName = m_DataFile;
			textFileName.Append(".txt");

			TFileName fileName(textFileName);
			pReader = new TTextReader(fileName, textparams);
		}

		if (!pReader)
		{
			m_DataFile = TString("%s\\Fonts\\stdfont.txt", "Interfc");
			pReader = IStandard->base.pIF->pRes->TextFileLock(m_DataFile, 16, textparams, 0);
		}





		int textureWidth;
		int textureHeight;
		TString textureFileName(m_Name);

		void* pTextureHandle = StdGetInterface()->base.pIF->pTexture->Cache(textureFileName, &textureWidth, &textureHeight, true, false, true);




		if (m_DataFile.FindNext(m_Name, 0, false) == -1)
		{
			StdGetInterface()->base.pIF->pTexture->Uncache(pTextureHandle);

			textureFileName = m_DataFile;

			pTextureHandle = StdGetInterface()->base.pIF->pTexture->Cache(textureFileName, &textureWidth, &textureHeight, true, true, true);
		}


		if (!pTextureHandle)
		{
			Abort(TString("Unable to lock FONT texture %s", *textureFileName));
			pTextureHandle = StdGetInterface()->base.pIF->pRes->Lock("stdfont", 0, 0);
		}



		TETexture* pTexture = static_cast<TETexture*>(pTextureHandle);
		m_RealFontRealHandle = TGOFont::FontCreateFromFile(pTexture, pReader, m_Scale);



		if (m_DataFile.FindNext(m_Name, 0, false) == -1)
		{
			delete pReader;
		}
		else
		{
			IStandard->base.pIF->pRes->Unlock(pReader);
		}
	}










	m_FontHandle = TGOFont::GetFontIDFromFileName(*m_DataFile);
	if (!m_FontHandle && !TGOFont::IsFontAvailableFromFileName(*m_DataFile))
	{


		m_FontHandle = TGOFont::RegisterFont(*m_DataFile, *m_Name, -1);

		m_FontHandle = TGOFont::GetFontIDFromFileName(*m_DataFile);
	}


}

























































































































void TGUIFont::Serialize(TArchive&) {}
