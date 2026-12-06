#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; its members are unknown.
class tAddNotifier : public tAsyncDatabaseProcedure
{
public:
	virtual ~tAddNotifier();
};

// the original's body is empty; the bytes are the vtable store and the jump to the
// base destructor.
// FUNCTION: STARFLEETOP 0x00572b95
// FUNCTION: STARFLEETOP 0x00572bb1
tAddNotifier::~tAddNotifier()
{
}

}
