#include <vector>
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "Common/Database/DatabaseID.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; the only member the destructor shows is a vector of
// database ids, whose destructor it calls.
class tKillCharacters : public tAsyncDatabaseProcedure
{
public:
	virtual ~tKillCharacters();

protected:
	std::vector<nDatabase::tID> fIDs;
};

// MATCH-ONLY: the original's body is empty; the bytes are the vtable store, the inlined vector
// member destructor and the jump to the base destructor, and this definition scores 100% exact.
// FUNCTION: STARFLEETOP 0x00563a34
tKillCharacters::~tKillCharacters()
{
}

}
