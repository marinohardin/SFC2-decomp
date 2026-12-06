#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; its members are unknown.
class tMoveCharacters : public tAsyncDatabaseProcedure
{
public:
	virtual ~tMoveCharacters();
};

// the original's body is empty; the bytes are the vtable store and the jump to the
// base destructor.
// FUNCTION: STARFLEETOP 0x00565bae
// FUNCTION: STARFLEETOP 0x00565bca
tMoveCharacters::~tMoveCharacters()
{
}

}
