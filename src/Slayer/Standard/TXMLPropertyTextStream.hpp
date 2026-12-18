#ifndef TXMLPROPERTYTEXTSTREAM_HPP
#define TXMLPROPERTYTEXTSTREAM_HPP





inline const TXMLPropNodeLink* TXMLPropertyTextStream::FindChild(const char* name, const char* selectAttrValue, const char* selectAttrName) const
{
	for (const TXMLPropNodeLink* pWalk = m_pCurrent->m_pChild; pWalk; pWalk = pWalk->m_pSibling)
		if (pWalk->MeetsCriteria(name, selectAttrValue, selectAttrName))
			return pWalk;
	return 0;
}

















inline void XML_DeserializationDelegate(bool& output, const TString& input)
{
	output = StrICmp(input.GetBufPtr(), "true") == 0 ? true : StrICmp(input.GetBufPtr(), "1") == 0;
}
inline void XML_DeserializationDelegate(int& output, const TString& input) { output = input.ToInt(); }
inline void XML_DeserializationDelegate(unsigned int& output, const TString& input) { output = input.ToInt(); }
inline void XML_DeserializationDelegate(short& output, const TString& input) { output = input.ToInt(); }
inline void XML_DeserializationDelegate(unsigned short& output, const TString& input) { output = input.ToInt(); }
inline void XML_DeserializationDelegate(unsigned char& output, const TString& input) { output = input.ToInt(); }
inline void XML_DeserializationDelegate(TIDString& output, const TString& input) { output = TIDString(input); }













































// Not declared inline: each unit that uses an instance keeps its own local copy of it.
template <class T> void TXMLPropertyTextStreamReader::XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, int max)
{
	if (const TXMLPropNodeLink* pNode = FindChild(name, 0, 0))
	{
		const TXMLPropNodeLink* pParent = m_pCurrent;

		do
		{
			m_pCurrent = pNode;

			T data;
			data.XML_Serialize(f);
			list.Add(data);

			m_pCurrent = pParent;

		} while ((pNode = pNode->GetSibling(name)) != 0 && 0 < max);
	}
}

#endif
