#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: RTTI names the class; only the destructor is declared so far.
class tGetPoliticalTensionMatrix : public tAsyncDatabaseProcedure
{
public:
	virtual ~tGetPoliticalTensionMatrix();
};

}

using namespace nAsyncDatabaseProcedure;

// The original's body is empty: the bytes are the vtable store and the jump to the base
// destructor.
// FUNCTION: STARFLEETOP 0x005656f5
// FUNCTION: STARFLEETOP 0x00565711
tGetPoliticalTensionMatrix::~tGetPoliticalTensionMatrix()
{
}
