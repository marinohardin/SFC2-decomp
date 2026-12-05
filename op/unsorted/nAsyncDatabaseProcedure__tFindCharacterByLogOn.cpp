#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; only the destructor is declared so far.
class tFindCharacterByLogOn : public tAsyncDatabaseProcedure
{
public:
	virtual ~tFindCharacterByLogOn();
};

}

using namespace nAsyncDatabaseProcedure;

// The original's body is empty: the bytes are the vtable store and the jump to the base
// destructor.
// FUNCTION: STARFLEETOP 0x00560f1f
// FUNCTION: STARFLEETOP 0x00560f3b
tFindCharacterByLogOn::~tFindCharacterByLogOn()
{
}
