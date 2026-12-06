#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; its members are unknown.
class tUpdateShips : public tAsyncDatabaseProcedure
{
public:
	virtual ~tUpdateShips();
};

// the original's body is empty; the bytes are the vtable store and the jump to the
// base destructor.
// FUNCTION: STARFLEETOP 0x0056a747
// FUNCTION: STARFLEETOP 0x0056a763
tUpdateShips::~tUpdateShips()
{
}

}
