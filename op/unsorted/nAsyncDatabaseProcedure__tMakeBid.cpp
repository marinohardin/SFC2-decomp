#include <vector>

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; the members are the ones its destructor destroys.
// The destructor shows only that the two smart pointers' objects have their tRefCount at +0xc;
// that they are addresses is a guess.
class tMakeBid : public tAsyncDatabaseProcedure
{
public:
	virtual ~tMakeBid();

	tSmartPtr<nSwitch::tAddress> m_48;
	tSmartPtr<nSwitch::tAddress> m_4c;
	std::vector<nDatabase::tID> m_50;
};

// FUNCTION: STARFLEETOP 0x0056b017
// FUNCTION: STARFLEETOP 0x0056b033
tMakeBid::~tMakeBid()
{
}

}
