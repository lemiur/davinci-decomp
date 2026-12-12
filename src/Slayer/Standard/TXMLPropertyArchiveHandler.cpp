#include "TXMLPropertyArchiveHandler.h"
#include "TSaxNode.h"
#include "TXMLAttribute.h"
// flags: -inline deferred
// Calls to later definitions in this unit are inlined.

static int g_nodeCount;













TXMLPropertyArchiveHandler::TXMLPropertyArchiveHandler()
	: m_fatalError(false), m_pRoot(0)
{

}



TXMLPropertyArchiveHandler::~TXMLPropertyArchiveHandler()
{
	Cleanup();
}



void TXMLPropertyArchiveHandler::Cleanup()
{
	delete m_pRoot;
	m_pRoot = 0;
}



bool TXMLPropertyArchiveHandler::Event_StartDocument()
{
	m_nodeStack.Clear();

	m_pRoot = new TXMLPropNodeLink("Root");
	m_nodeStack.Add(m_pRoot);
	m_fatalError = false;
	g_nodeCount = 0;
	return true;
}



bool TXMLPropertyArchiveHandler::Event_EndDocument()
{
	return !m_fatalError;
}



bool TXMLPropertyArchiveHandler::Event_StartElement(const TSaxNode& node)
{
	TXMLPropNodeLink* pNode = new TXMLPropNodeLink(node.m_pData->m_qualifiedName);
	m_nodeStack.Back()->AddChild(pNode);
	m_nodeStack.Add(pNode);

	for (int i = 0, n = node.m_pAttributes->Length(); i < n; ++i)
	{
		const TXMLAttribute* pAttr = node.m_pAttributes->GetAttribute(i);
		pNode->AddAttr(new TXMLPropAttrLink(pAttr->m_qualifiedName, pAttr->m_value));
	}

	++g_nodeCount;

	return !m_fatalError;
}



bool TXMLPropertyArchiveHandler::Event_EndElement(const TString&)
{
	m_nodeStack.Pop();

	return !m_fatalError;
}



bool TXMLPropertyArchiveHandler::Event_StringLiteral(const TString& stringLiteral)
{
	m_nodeStack.Back()->SetValue(new TXMLPropValueLink(stringLiteral));

	return !m_fatalError;
}



void TXMLPropertyArchiveHandler::Event_Error(ErrorCodes, const TString& errorString)
{
	TString trace("XML Serialization failed: '%s'\n\nLast File: '(%d)%s'\nNode stack trace: \n", *errorString, g_nodeCount, *m_debugLastFile);
	for (int i = m_nodeStack.Length() - 1; i >= 0; --i)
		trace.Append(TString("\t%s\n", *m_nodeStack[i]->GetName()));

	m_fatalError = true;
}
