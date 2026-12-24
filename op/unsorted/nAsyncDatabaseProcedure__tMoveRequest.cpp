#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tServCharacter.h"

#include "unsorted/nStoredProcedureArguments__tMetaMapMoveRequest.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; the members are the ones its destructor destroys.
class tMoveRequest : public tAsyncDatabaseProcedure
{
public:
	virtual ~tMoveRequest();

	nStoredProcedureArguments::tMetaMapMoveRequest m_48; char m_88[0x8];
	tServCharacter m_90;
};

// FUNCTION: STARFLEETOP 0x00566283
// FUNCTION: STARFLEETOP 0x0056629f
tMoveRequest::~tMoveRequest()
{
}

}
