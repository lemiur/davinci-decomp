#include "StdString.h"
#include "ReactionSystem.h"








bool TGenericTable::ReadDamage(TArray<const char*>& dList, short& damage, short& damageTicks, short& damageAttacker, short& damageAttackerTicks, TString& error)
{
	if (dList.Length() > 0)
	{
		const char* pReadString = dList[0];
		int nString = TOpCharArray::GetDelimited_Count(dList[0], ")(");
		if (nString > 0)
		{
			char buffer[256];
			TOpCharArray::GetDelimited_Value(buffer, pReadString, ")(", 256);

			if (TOpCharArray::IsInt(buffer) == false)
			{
				error = TString("Number expected for defender damage but instead got %s", buffer);
				return false;
			}

			damage = AToI(buffer);
			if (damage == 3) // QUIRK: sets the value it just tested for
				damage = 3;


			if (nString > 1)
			{
				TOpCharArray::GetDelimited_Value(buffer, pReadString, ")(", 256);
				if (TOpCharArray::IsInt(buffer) == false)
				{
					error = TString("Number expected for defender damage ticks but instead got %s", buffer);
					return false;
				}

				damageTicks = AToI(buffer);
			}
		}
	}

	if (dList.Length() > 1)
	{
		const char* pReadString = dList[1];
		int nString = TOpCharArray::GetDelimited_Count(pReadString, ")(");

		if (nString > 0)
		{
			char buffer[256];
			TOpCharArray::GetDelimited_Value(buffer, pReadString, ")(", 256);

			if (TOpCharArray::IsInt(buffer) == false)
			{
				error = TString("Number expected for attacker damage but instead got %s", buffer);
				return false;
			}

			damageAttacker = AToI(buffer);


			if (nString > 1)
			{
				TOpCharArray::GetDelimited_Value(buffer, pReadString, ")(", 256);
				if (TOpCharArray::IsInt(buffer) == false)
				{
					error = TString("Number expected for attacker damage ticks but instead got %s", buffer);
					return false;
				}

				damageAttackerTicks = AToI(buffer);
			}
		}
	}

	return true;
}
