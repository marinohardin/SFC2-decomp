// Unit:      unsorted/fn_00568538.cpp
// Functions: 0x00568538 to 0x00568563, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// The class of 0x00568538 is declared in unsorted/fn_00568538_object.h.
#include "unsorted/fn_00568538_object.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBShipProc/AsyncDatabaseProcedure_KillShips.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005593e7_owner.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tNotifierAgent.h"

// MATCH-ONLY: the exe folds this getter with nException::tBaseException::GetFile (0x006fd600); the
// cast calls it under that name.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}
// Defined in unsorted/fn_0053E000.cpp (0x0053e0e7).
template<> std::vector< nDatabase::tID >& std::vector< nDatabase::tID >::operator=( const std::vector< nDatabase::tID >& _X );






// FUNCTION: STARFLEETOP 0x00568538
fn_00568538_object& fn_00568538_object::operator=( const fn_00568538_object& other )
{
	fField04 = other.fField04;
	fField08 = other.fField08;
	fField0c = other.fField0c;
	fField10 = other.fField10;
	return *this;
}

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the written characters: when the write succeeded, notifies of the
// character the ships belonged to and answers the request with the response 0x005682b2 kept.
// MATCH-ONLY: the linker folded the request's getter of the ID at +0x18 with 0x005593e7; the cast
// reaches the body under the name that address has.
// FUNCTION: STARFLEETOP 0x00568563
void tKillShips::fn_00568563( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse response( 0 );
	input >> response;

	fn_00719050();
	if( response.GetResult() == nSwitch::tResponse::kSuccess )
	{
		tNotifierAgent notifier;
		nSwitch::tRequestWithResponse& request = fRequest;
		notifier.fn_005cbbf9( ( (fn_005593e7_owner&)request ).fn_005593e7() );
		field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &m_80 );
	}
}

}
