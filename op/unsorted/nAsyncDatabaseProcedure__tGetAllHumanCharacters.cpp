#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; only the destructor is declared so far.
class tGetAllHumanCharacters : public tAsyncDatabaseProcedure
{
public:
	virtual ~tGetAllHumanCharacters();
};

}

using namespace nAsyncDatabaseProcedure;

// The original's body is empty: the bytes are the vtable store and the jump to the base
// destructor.
// FUNCTION: STARFLEETOP 0x0056116b
// FUNCTION: STARFLEETOP 0x00561187
tGetAllHumanCharacters::~tGetAllHumanCharacters()
{
}
