#include "unsorted/tClientCharacter.h"
#include "unsorted/tAddItem.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tPreparedMissions.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00553e9c
void tGetCharactersRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	fn_0053d6fe( output, (const fn_0042b0fd_owner&)field_18 ) << field_28;
}

}

// MATCH-ONLY: the vector teardown written out; VC6 /O1 leaves std::vector's destructor out of
// line, so a vector member would compile to a jump to it.
// FUNCTION: STARFLEETOP 0x00553f6d
tAddItem::~tAddItem()
{
	tClientCharacter* last = field_08;
	for (tClientCharacter* item = field_04; item != last; ++item)
		item->~tClientCharacter();
	operator delete(field_04);
	field_04 = 0;
	field_08 = 0;
	field_0c = 0;
}
