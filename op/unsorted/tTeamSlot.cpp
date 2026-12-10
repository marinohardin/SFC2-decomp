#include "unsorted/tTeamSlot.h"

#include <vector>

// HYPOTHESIS: field_0x2c is a std::vector of tIDs (0x0053d691 is its destructor); the header
// still types it as the container record TeamSlot.cpp calls, so it is destroyed here by hand.
// The original stores no vtable pointer in the destructor, as if the compiler had generated it.
// FUNCTION: STARFLEETOP 0x0053e063
// FUNCTION: STARFLEETOP 0x0053d944
tTeamSlot::~tTeamSlot()
{
	typedef std::vector< nDatabase::tID > iIDList;
	((iIDList*)&field_0x2c)->~iIDList();
}
