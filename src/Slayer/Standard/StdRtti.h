#ifndef STDRTTI_H
#define STDRTTI_H

// The engine's own run-time type information. In this build a type is identified by the address of its
// GetRTTI function (TTypeInfoPrim::m_nID).
class TTypeInfoPrim
{
public:
	TTypeInfoPrim();
	TTypeInfoPrim(unsigned int nID);
	TTypeInfoPrim(const TTypeInfoPrim& other);

	unsigned int m_nID;
};
















































































































































































































































// IsTypeOf's slot (+0xc) is checked against the bytes; the order of the others follows the engine's later
// version.
class TRTTI
{
public:




	virtual TTypeInfoPrim GetTypeInfo() const;
	virtual bool IsTypeOf(TTypeInfoPrim typeInfo) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	virtual const char* GetTypeName();
	virtual ~TRTTI();
};

// A checked downcast: null unless pData is a T.
template <class T>
inline T* rtti_cast(TRTTI* pData)
{
	return (pData && pData->IsTypeOf(T::GetRTTI())) ? static_cast<T*>(pData) : 0;
}

#endif
