#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; only the destructor is declared so far.
class tCreateCharacter : public tAsyncDatabaseProcedure
{
public:
	virtual ~tCreateCharacter();
};

}

using namespace nAsyncDatabaseProcedure;

// The original's body is empty: the bytes are the vtable store and the jump to the base
// destructor.
// FUNCTION: STARFLEETOP 0x005609c7
// FUNCTION: STARFLEETOP 0x005609e3
tCreateCharacter::~tCreateCharacter()
{
}
