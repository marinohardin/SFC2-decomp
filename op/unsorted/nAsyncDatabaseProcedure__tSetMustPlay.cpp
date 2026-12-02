#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; its members are unknown.
class tSetMustPlay : public tAsyncDatabaseProcedure
{
public:
	virtual ~tSetMustPlay();
};

// MATCH-ONLY: the original's body is empty (vtable store, jump to the base destructor); this definition scores 100% exact.
// FUNCTION: STARFLEETOP 0x00564849
// FUNCTION: STARFLEETOP 0x00564865
tSetMustPlay::~tSetMustPlay()
{
}

}
