//	tSupplyDockInfo.cpp
// Evidence:  class (RTTI name; original file unknown)

#include "unsorted/tSupplyDockInfo.h"
#include "Common/DataStore/DataStoreInput.h"

// FUNCTION: STARFLEETOP 0x005916f8
// HYPOTHESIS: slot 2 of the vtable, the stream-in member of a tStreamable.
void tSupplyDockInfo::fn_005916f8(nDataStore::tInput& input)
{
	fn_0055a236(fn_0055977b(fn_0055977b(fn_0053e8db(input, m_0c), m_1c), m_30), m_44);
}
