#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; its members are unknown.
class tScrapShips : public tAsyncDatabaseProcedure
{
public:
	virtual ~tScrapShips();
};

// the original's body is empty; the bytes are the vtable store and the jump to the
// base destructor.
// FUNCTION: STARFLEETOP 0x0056be5b
// FUNCTION: STARFLEETOP 0x0056be77
tScrapShips::~tScrapShips()
{
}

}
