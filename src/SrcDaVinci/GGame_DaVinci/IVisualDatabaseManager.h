#ifndef IVISUALDATABASEMANAGER_H
#define IVISUALDATABASEMANAGER_H

#include "INewGuiManager.h"
namespace localization { class TTextModified; }



















class TDaVinciDatabaseLink : public TRTTI
{
public:
	GUI_XML_NAME("Link")
	TIDString m_linkedCategoryName;
};






class TDaVinciDatabaseField : public TRTTI
{
public:
	GUI_XML_NAME("Field")
	TDaVinciDatabaseField();
	TDaVinciDatabaseField(const TDaVinciDatabaseField&);
	void XML_Serialize(TXMLPropertyFormatter& f);
	void GetLinkedCategoryNames(TArray<TIDString>& dLinkedNames) const;

	TArray<TDaVinciDatabaseLink> m_dLinks;
	TIDString m_textTag;
	TIDString m_fieldName;
	bool m_bStartUnlocked;
};








class TDaVinciDatabaseCategory : public TRTTI
{
public:
	GUI_XML_NAME("Category")
	TDaVinciDatabaseCategory();
	TDaVinciDatabaseCategory(const TDaVinciDatabaseCategory&);
	~TDaVinciDatabaseCategory();
	void XML_Serialize(TXMLPropertyFormatter& f);
	void GetLinkedCategoryNames(TArray<TIDString>& dLinkedNames) const;
	void GetAllUnlockedFieldText(localization::TTextModified& text) const;
	bool Unlocked() const;


	TString GetTextureFileName() const { return m_textureFileName; }

	TArray<TDaVinciDatabaseField> m_dFields;
	TString m_textureFileName;
	TIDString m_categoryTitle;
	TIDString m_categoryName;
	TIDString m_categoryTextTag;
	TIDString m_linkedTableName;
};

#endif // IVISUALDATABASEMANAGER_H
