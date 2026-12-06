#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; its members are unknown.
class tGetAllNotifies : public tAsyncDatabaseProcedure
{
public:
	virtual ~tGetAllNotifies();
};

// the original's body is empty; the bytes are the vtable store and the jump to the
// base destructor.
// FUNCTION: STARFLEETOP 0x00572e2f
// FUNCTION: STARFLEETOP 0x00572e4b
tGetAllNotifies::~tGetAllNotifies()
{
}

}
