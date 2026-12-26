//	tSupplyDockInfo.cpp
// Evidence:  class (RTTI name; original file unknown)

#include "unsorted/tSupplyDockInfo.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tShip.h"
#include "unsorted/fn_00485d7f_tree.h"	// the destructors of the supply dock's maps (0x00485d47, 0x004859bc)

namespace nDataStore
{
// HYPOTHESIS: the symbol table's name for 0x0053e950.
tInput& operator>>(tInput& input, std::vector<tShip>& value);
}

// FUNCTION: STARFLEETOP 0x00591667
tSupplyDockInfo::tSupplyDockInfo()
{
}

// FUNCTION: STARFLEETOP 0x005916f8
// HYPOTHESIS: slot 2 of the vtable, the stream-in member of a tStreamable.
void tSupplyDockInfo::fn_005916f8(nDataStore::tInput& input)
{
	fn_0055a236(fn_0055977b(fn_0055977b(fn_0053e8db(input, &m_0c), &m_1c), &m_30), &m_44);
}

// FUNCTION: STARFLEETOP 0x0059172e
// HYPOTHESIS: slot 3 of the vtable.
void tSupplyDockInfo::fn_0059172e(nDataStore::tInput& input)
{
	fn_0055a297(fn_005597df(fn_005597df(nDataStore::operator>>(input, m_0c), &m_1c), &m_30), &m_44);
}
