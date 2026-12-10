#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tServCharacter.h"

namespace nStoredProcedureArguments
{

// HYPOTHESIS: RTTI names the class. tMoveRequest below holds one at +0x48 with its next member
// at +0x90; the members are not recovered. Declared here until it has a header of its own.
class tMetaMapMoveRequest : public nSwitch::tRequestWithResponse
{
public:
	virtual ~tMetaMapMoveRequest();
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	int8u field_18[0x30];
};

}

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the class is named by RTTI; the members are the ones its destructor destroys.
class tMoveRequest : public tAsyncDatabaseProcedure
{
public:
	virtual ~tMoveRequest();

	nStoredProcedureArguments::tMetaMapMoveRequest m_48;
	tServCharacter m_90;
};

// FUNCTION: STARFLEETOP 0x00566283
// FUNCTION: STARFLEETOP 0x0056629f
tMoveRequest::~tMoveRequest()
{
}

}
