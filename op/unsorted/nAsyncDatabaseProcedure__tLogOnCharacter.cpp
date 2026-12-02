#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; its members are unknown.
class tLogOnCharacter : public tAsyncDatabaseProcedure
{
public:
	virtual ~tLogOnCharacter();
};

// MATCH-ONLY: the original's body is empty (vtable store, jump to the base destructor); this definition scores 100% exact.
// FUNCTION: STARFLEETOP 0x0056432f
// FUNCTION: STARFLEETOP 0x0056434b
tLogOnCharacter::~tLogOnCharacter()
{
}

}
