//	tSupplyDockInfo.cpp
// Evidence:  class (RTTI name; original file unknown)

#include "unsorted/tSupplyDockInfo.h"
#include "Common/DataStore/DataStoreInput.h"

#include <vector>

class tShip;

namespace nDataStore
{
// HYPOTHESIS: the symbol table's name for 0x0053e950.
tInput& operator>>(tInput& input, std::vector<tShip>& value);
}

// FUNCTION: STARFLEETOP 0x005916f8
// HYPOTHESIS: slot 2 of the vtable, the stream-in member of a tStreamable.
void tSupplyDockInfo::fn_005916f8(nDataStore::tInput& input)
{
	fn_0055a236(fn_0055977b(fn_0055977b(fn_0053e8db(input, m_0c), m_1c), m_30), m_44);
}

// FUNCTION: STARFLEETOP 0x0059172e
// HYPOTHESIS: slot 3 of the vtable.
void tSupplyDockInfo::fn_0059172e(nDataStore::tInput& input)
{
	// HYPOTHESIS: the member at 0x0c is the vector itself; the class still declares it as bytes.
	fn_0055a297(fn_005597df(fn_005597df(nDataStore::operator>>(input, *(std::vector<tShip>*)m_0c), m_1c), m_30), m_44);
}
