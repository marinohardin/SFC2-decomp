//	unsorted/fn_0059655F.cpp
// Unit:      unsorted/fn_0059655F.cpp
// Functions: 0x0059655f to 0x0059661f, 2 in op/UNITS.tsv

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetAllLoggedOnAICharactersForUpdate__tGetAllLoggedOnAICharactersForUpdateResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Switch/Switch.h"

namespace nAsyncCharacterProcedures { class tGetLoggedOnAICharactersAnyForUpdate; }

// HYPOTHESIS: the callback belongs to tGetLoggedOnAICharactersAnyForUpdate (RTTI name): it
// follows that class's destructor, as 0x005954b7 follows tGetCharacters. Defined by its
// qualified name: other namespaces declare a class of the same name.
class nAsyncCharacterProcedures::tGetLoggedOnAICharactersAnyForUpdate : public nSwitch::tAsyncProcedure
	{
	public:
		void fn_0059661f( const nDataStore::tBuffer* pBuffer );

	protected:
		// HYPOTHESIS: a tGetAllLoggedOnAICharactersForUpdate, from the response the callback
		// reads; that class declares no stream functions yet, so no member of it can be.
		int8u field_44[4];
	};

// FUNCTION: STARFLEETOP 0x0059661f
void nAsyncCharacterProcedures::tGetLoggedOnAICharactersAnyForUpdate::fn_0059661f( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetAllLoggedOnAICharactersForUpdate::tGetAllLoggedOnAICharactersForUpdateResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;

	fn_00719050();
	nSwitch::tRequestWithResponse* request = (nSwitch::tRequestWithResponse*)field_44;
	field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), &response );
}
