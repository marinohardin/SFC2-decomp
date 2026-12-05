#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; its members are unknown.
class tGetShipsForUpdate : public tAsyncDatabaseProcedure
{
public:
	virtual ~tGetShipsForUpdate();
};

// the original's body is empty; the bytes are the vtable store and the jump to the
// base destructor.
// FUNCTION: STARFLEETOP 0x00567f30
// FUNCTION: STARFLEETOP 0x00567f4c
tGetShipsForUpdate::~tGetShipsForUpdate()
{
}

}
