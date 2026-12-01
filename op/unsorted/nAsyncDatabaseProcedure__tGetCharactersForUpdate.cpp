#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; only the virtual destructor is known from the bytes.
class tGetCharactersForUpdate : public tAsyncDatabaseProcedure
{
public:
	virtual ~tGetCharactersForUpdate();
};

}

using namespace nAsyncDatabaseProcedure;

// MATCH-ONLY: the original's body is empty; the bytes are only the vtable store and the jump to
// the base destructor, and both addresses score 100% exact with this definition.
// FUNCTION: STARFLEETOP 0x0056248e
// FUNCTION: STARFLEETOP 0x005624aa
tGetCharactersForUpdate::~tGetCharactersForUpdate()
{
}
