#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; only the destructor is known here.
class tGetLoggedOnAICharactersAnyForUpdate : public tAsyncDatabaseProcedure
{
public:
	virtual ~tGetLoggedOnAICharactersAnyForUpdate();
};

}

using namespace nAsyncDatabaseProcedure;

// MATCH-ONLY: the original's body is empty; the bytes are only the vtable store and the jump to
// the base destructor, and both addresses score 100% exact with this definition.
// FUNCTION: STARFLEETOP 0x00562dbd
// FUNCTION: STARFLEETOP 0x00562dd9
tGetLoggedOnAICharactersAnyForUpdate::~tGetLoggedOnAICharactersAnyForUpdate()
{
}
