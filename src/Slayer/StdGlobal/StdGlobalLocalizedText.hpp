#ifndef STDGLOBALLOCALIZEDTEXT_HPP
#define STDGLOBALLOCALIZEDTEXT_HPP

#include "StdString.h"

namespace localization
{
	class TText
	{
	public:
		TText(unsigned char* value);
		TString ASCIIString() const;
		TText() : m_Value(0) {}
		int Length() const
		{
			if (!m_Value)
				return 0;
			return (m_Value[0] << 8) | m_Value[1];
		}
		bool IsEmpty() const { return !Length(); }
		const unsigned char* UnicodeString() const
		{
			return m_Value ? m_Value + 2 : reinterpret_cast<const unsigned char*>("");
		}

		virtual void Clear() { m_Value = 0; }

	protected:
		unsigned char* m_Value;
	};

	class TTextModified : public TText
	{
	public:
		~TTextModified();
		virtual void Clear();
		void ReplaceCharacterWithString(char, const TString&);
		void ReplaceCharacterWithString(char, const char*);
		void AppendText(const TText&);
		void AppendText(const char*);
		void Trim(int lastChar);

	private:
		void SetValue(const unsigned char* source, int length);
	};
}

#endif
