#ifndef CONSOLEVARIABLES_H
#define CONSOLEVARIABLES_H
#include "EGlobalConsoleInterface.h"
#include "StdMathTrig.h"

class cvar
{
public:
	void (*OnChange)(void*);
	bool m_fPack;
	const char* m_description;

	cvar() : OnChange(0), m_fPack(false), m_description(0) {}
	virtual void getstring(TString* lpstrValue) const = 0;
	virtual void setstring(const TString& strValue) = 0;














	virtual const char* GetType() const { return "unknown"; }
};
#pragma cpp_extensions on
#include "StdColor.h"
#pragma cpp_extensions reset

template<class T> class cvar_type : public cvar
{
protected:
	T* m_lpLink;

public:
	cvar_type(T* link) : m_lpLink(link) {}



	virtual void setstring(const TString&)
	{
		if (g_lpConsole)
			g_lpConsole->OnVariableChange(this);

		if (OnChange)
			OnChange(m_lpLink);
	}
};

class cvfloat : public cvar_type<float>
{
public:
	float m_rMin;
	float m_rMax;
	cvfloat(float* link) : cvar_type<float>(link), m_rMin(-1.0e38f), m_rMax(1.0e38f) {}







	virtual void setstring(const TString& strValue) // NONMATCHING: needs the abs.s float helper in StdMathTrig.h
	{

		*m_lpLink = AToF(strValue.pData);


		float value = *m_lpLink;
		if (MAbs(value) > 1.0e12f)
		{
			IStandard->base.pAbort(TString("You have a vars.cfg console value of '%s', which is beyond reasonability!  It is likely corrupted, please delete.", strValue.pData).pData);
		}
		cvar_type<float>::setstring(strValue);
	}

	virtual void getstring(TString* lpstrValue) const
	{

		lpstrValue->Set("%f", *m_lpLink);
	}
	virtual const char* GetType() const { return "number"; }
};

class cvint : public cvar_type<int>
{
public:
	int m_iMin;
	int m_iMax;
	cvint(int* link) : cvar_type<int>(link), m_iMin(-2147483646), m_iMax(2147483647) {}







	virtual void setstring(const TString& strValue)
	{

		*m_lpLink = AToI(strValue.pData);
		cvar_type<int>::setstring(strValue);
	}


	virtual void getstring(TString* lpstrValue) const
	{
		lpstrValue->Set("%d", *m_lpLink);
	}
	virtual const char* GetType() const { return "number"; }
};

class cvbool : public cvar_type<bool>
{
public:
	cvbool(bool* link) : cvar_type<bool>(link) {}




	virtual void setstring(const TString& strValue)
	{


		if (!StrICmp(strValue.pData, "true"))
		{
			*m_lpLink = true;
		}
		else if (!StrICmp(strValue.pData, "false"))
		{
			*m_lpLink = false;
		}
		else
		{
			*m_lpLink = AToI(*strValue) > 0 ? 1 : 0;
		}
		cvar_type<bool>::setstring(strValue);
	}


	virtual void getstring(TString* lpstrValue) const
	{
		lpstrValue->Set("%s", *m_lpLink ? "true" : "false");
	}
	virtual const char* GetType() const { return "boolean"; }
};

class cvstring : public cvar_type<TString>
{
public:
	cvstring(TString* link) : cvar_type<TString>(link) {}




	virtual void setstring(const TString& strValue)
	{

		*m_lpLink = strValue;
		cvar_type<TString>::setstring(strValue);
	}

	virtual void getstring(TString* lpstrValue) const
	{

		*lpstrValue = *m_lpLink;
	}
	virtual const char* GetType() const { return "string"; }
};
class cvcolor : public cvar_type<TColor>
{
	static int Find(const char* text, const char* token)
	{
		const char* match = StrStr(text, token);
		return match ? match - text : -1;
	}
public:
	cvcolor(TColor* link) : cvar_type<TColor>(link) {}
	virtual void setstring(const TString& strValue) // NONMATCHING: dvc resolves the second comma to the third occurrence
	{
		char pszBuffer[4];



		int nCurrentPos = 0;


		while (*(*strValue + nCurrentPos) == ' ')
			++nCurrentPos;

		if (nCurrentPos < strValue.Length())
		{
			TString strSub = strValue.Mid(nCurrentPos, strValue.Length() - nCurrentPos);

			int pos = Find(*strSub, ",");
			if (pos > 0)
			{
				MemSet(pszBuffer, 0, sizeof(pszBuffer));
				MemCpy(pszBuffer, *strSub, pos);

				m_lpLink->r = ColorChannel((unsigned char)AToI(pszBuffer));

				nCurrentPos += pos + 1;


				strSub = strValue.Right(strValue.Length() - nCurrentPos);

				pos = Find(*strSub, ",");
				if (pos > 0)
				{
					MemSet(pszBuffer, 0, sizeof(pszBuffer));
					MemCpy(pszBuffer, *strSub, pos);
					m_lpLink->g = ColorChannel((unsigned char)AToI(pszBuffer));

					nCurrentPos += pos + 1;


					strSub = strValue.Right(strValue.Length() - nCurrentPos);

					pos = Find(*strSub, ",");
					if (pos > 0)
					{
						MemSet(pszBuffer, 0, sizeof(pszBuffer));
						MemCpy(pszBuffer, *strSub, pos);
						m_lpLink->b = ColorChannel((unsigned char)AToI(*strSub)); // QUIRK: blue uses the uncut substring despite the copy.

						nCurrentPos += pos + 1;

						strSub = strValue.Right(strValue.Length() - nCurrentPos);
						m_lpLink->a = ColorChannel((unsigned char)AToI(*strSub));
					}
					else

						m_lpLink->b = ColorChannel((unsigned char)AToI(*strSub));
				}

			}
		}

		cvar_type<TColor>::setstring(strValue);
	}
	static int ColorChannel(int value) { return value > 255 ? 255 : value; }
	virtual void getstring(TString* lpstrValue) const
	{

		if (lpstrValue)

			lpstrValue->Set("%d,%d,%d", m_lpLink->r, m_lpLink->g, m_lpLink->b);

	}
	virtual const char* GetType() const { return "color"; }
};

#endif
