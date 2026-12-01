#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; the base is the one the destructor jumps to.
class tGetNumLoggedOnCharacters : public tAsyncDatabaseProcedure
{
public:
	virtual ~tGetNumLoggedOnCharacters();
};

}

using namespace nAsyncDatabaseProcedure;

// MATCH-ONLY: the original's body is empty; the bytes are only the vtable store and the jump to
// the base destructor, and both addresses score 100% exact with this definition.
// FUNCTION: STARFLEETOP 0x005637e1
// FUNCTION: STARFLEETOP 0x005637fd
tGetNumLoggedOnCharacters::~tGetNumLoggedOnCharacters()
{
}
