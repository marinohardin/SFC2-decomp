#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; its members are unknown.
class tKillOldCharacters : public tAsyncDatabaseProcedure
{
public:
	virtual ~tKillOldCharacters();
};

// MATCH-ONLY: the original's body is empty; the bytes are the vtable store and the jump to the
// base destructor, and this definition scores 100% exact.
// FUNCTION: STARFLEETOP 0x00563db8
// FUNCTION: STARFLEETOP 0x00563dd4
tKillOldCharacters::~tKillOldCharacters()
{
}

}
