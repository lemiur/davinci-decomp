#ifndef STDHIERARCHY_H
#define STDHIERARCHY_H

template<class T>
class THierarchy
{
public:
	T* pParent;
	T* pChild;
	T* pSibling;

	THierarchy()
	{
		pSibling = 0;
		pChild = 0;
		pParent = 0;
	}

















	void AddChild(T* data)
	{
		T* pScan = pChild;

		if (pScan)
		{

			while (pScan->pSibling)
				pScan = pScan->pSibling;

			pScan->pSibling = data;
		}
		else
			pChild = data;


		data->pParent = (T*)this;
	}
};

#endif
