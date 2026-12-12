#ifndef STDSTRINGMANAGE_H
#define STDSTRINGMANAGE_H

#include <stddef.h>

namespace StringsManager
{
	struct TStrHashNode
	{
		TStrHashNode(const char* value, int length);
		TStrHashNode* m_Next;
		unsigned short m_RefCount;
		unsigned short m_Length;
		char m_Value[1];
		bool IsRegistered() const { return m_RefCount != 0; }
		void AddRef() { ++m_RefCount; }
		static unsigned int ComputeRawMemorySize(int length);
		int GetUseCount() const { return -1; } // QUIRK: tracking is disabled but the report still collects a count per node.
		// The public string points into the variable-length node.
		static TStrHashNode* FromString(char* str)
		{
			return reinterpret_cast<TStrHashNode*>(str - offsetof(TStrHashNode, m_Value));
		}
	};

	void CreateStrHashNode(TStrHashNode** p, const char* str, int length);
	void DestroyStrHashNode(TStrHashNode** p);
	void QueryStringAllocs(int& output, bool clear);
	char* RegisterString(const char* str);
	void AddStringRef(char* str);
	void UnregisterString(char* str);
	void ClearStringUseCounts();
	void LogStrings();
}

#endif
