// Unit:      unsorted/fn_005662EC.cpp
// Functions: 0x005662ec to 0x0056691f, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/Switch.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005596e9_owner.h"
#include "unsorted/fn_0056682f_owner.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x0056682f
int fn_0056682f_owner::fn_0056682f(int a1)
{
	return fn_00566837();
}

// HYPOTHESIS: ends the move: hands the character to the database when the flag is set, and
// answers the request with its identifier, its position and the character's string.
// MATCH-ONLY: the caller above returns this function's result, but the body sets none. The casts
// reach the request's getters and the character's under the names 0x0055e877, 0x005596e9 and
// 0x005433a7 have; the reference makes the calls on the request go through its vftable.
#pragma warning( disable : 4716 )
// FUNCTION: STARFLEETOP 0x00566837
int fn_0056682f_owner::fn_00566837()
{
	fn_00719050();
	if( m_8c )
		fpAsyncDatabase->vfunction58( &m_90 );

	nStoredProcedureArguments::tMetaMapMoveRequest::tMetaMapMoveResponse response(
		(const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)m_48 ).fn_0055e877(),
		*(const tHexPoint*)( (fn_005596e9_owner&)m_48 ).fn_005596e9(),
		m_1f0,
		( (fn_005430ad_owner&)m_90 ).fn_005433a7() );
	int32& result = m_88;
	if( result == 0 )
		result = 2;
	response.fn_00716310( result );
	nSwitch::tRequestWithResponse& request = m_48;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
#pragma warning( default : 4716 )

// The smart pointer's constructor from a pointer, kept out of line.
// MATCH-ONLY: the template is defined here because SmartPtr.h only declares it.
// FUNCTION: STARFLEETOP 0x0056691f
template <class tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( tnPtr* pObject ) :
	tConstSmartPtr<tnPtr>( pObject )
{
}

// MATCH-ONLY: never called; makes VC6 emit the constructor above.
#pragma inline_depth( 0 )
void fn_0056691f_use( nSwitch::tAddress* address )
{
	tSmartPtr<nSwitch::tAddress> pointer( address );
}
#pragma inline_depth()
