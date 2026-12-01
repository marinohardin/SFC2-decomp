#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; the base is the one the destructor jumps to.
class tGetLoggedOnCharacters : public tAsyncDatabaseProcedure
{
public:
	virtual ~tGetLoggedOnCharacters();
};

}

using namespace nAsyncDatabaseProcedure;

// MATCH-ONLY: the original's body is empty; the bytes are only the vtable store and the jump to
// the base destructor, and both addresses score 100% exact with this definition.
// FUNCTION: STARFLEETOP 0x00563159
// FUNCTION: STARFLEETOP 0x00563175
tGetLoggedOnCharacters::~tGetLoggedOnCharacters()
{
}
