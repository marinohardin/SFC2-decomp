#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; its members are unknown.
class tGetShips : public tAsyncDatabaseProcedure
{
public:
	virtual ~tGetShips();
};

// the original's body is empty; the bytes are the vtable store and the jump to the
// base destructor.
// FUNCTION: STARFLEETOP 0x00567d20
// FUNCTION: STARFLEETOP 0x00567d3c
tGetShips::~tGetShips()
{
}

}
