#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; its members are unknown.
class tUpdateCharacters : public tAsyncDatabaseProcedure
{
public:
	virtual ~tUpdateCharacters();
};

// MATCH-ONLY: the original's body is empty; the bytes are the vtable store and the jump to the
// base destructor, and this definition scores 100% exact.
// FUNCTION: STARFLEETOP 0x00564cc1
// FUNCTION: STARFLEETOP 0x00564cdd
tUpdateCharacters::~tUpdateCharacters()
{
}

}
