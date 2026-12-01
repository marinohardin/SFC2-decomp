#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; the base is the one the destructor jumps to.
class tGetNearbyLoggedOnCharacters : public tAsyncDatabaseProcedure
{
public:
	virtual ~tGetNearbyLoggedOnCharacters();
};

}

using namespace nAsyncDatabaseProcedure;

// MATCH-ONLY: the original's body is empty; the bytes are only the vtable store and the jump to
// the base destructor, and both addresses score 100% exact with this definition.
// FUNCTION: STARFLEETOP 0x0056330e
// FUNCTION: STARFLEETOP 0x0056332a
tGetNearbyLoggedOnCharacters::~tGetNearbyLoggedOnCharacters()
{
}
