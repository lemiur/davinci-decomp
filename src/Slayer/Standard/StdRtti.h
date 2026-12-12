#ifndef STDRTTI_H
#define STDRTTI_H

// The engine's own run-time type information. In this build a type is identified by the address of its
// GetRTTI function (TTypeInfoPrim::m_nID).
class TTypeInfoPrim
{
public:
	TTypeInfoPrim();
	TTypeInfoPrim(unsigned int nID);
	TTypeInfoPrim(const TTypeInfoPrim& aTypeInfo);

	unsigned int m_nID;
	bool operator==(const TTypeInfoPrim& aTypeInfo) const;
	bool operator!=(const TTypeInfoPrim& aTypeInfo) const;
};




































































































































































































































#define ROOT_RTTI(Type) \
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim((unsigned int)GetRTTI); } \
	virtual TTypeInfoPrim GetTypeInfo() const { return GetRTTI(); } \
	virtual bool IsTypeOf(TTypeInfoPrim typeInfo) const { return GetRTTI() == typeInfo; } \
	virtual TTypeInfoPrim GetParentTypeInfo() const { return TTypeInfoPrim(); } \
	virtual const char* GetTypeName() { return #Type; }




// The four virtual slots are recorded in the TRTTI table.

class TRTTI
{
public:


	ROOT_RTTI(TRTTI)






};

// A checked downcast: null unless pData is a T.
template <class T>
inline T* rtti_cast(TRTTI* pData)
{
	return (pData && pData->IsTypeOf(T::GetRTTI())) ? static_cast<T*>(pData) : 0;
}

#endif
