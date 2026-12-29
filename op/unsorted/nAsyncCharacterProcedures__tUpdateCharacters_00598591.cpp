// Unit:      unsorted/nAsyncCharacterProcedures__tUpdateCharacters_00598591.cpp
// Functions: 0x00598591 to 0x005986fe, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseObjectUpdate.h"
#include <vector>
#include "unsorted/nAsyncCharacterProcedures__tUpdateCharacters.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tAddressMgr.h"

// MATCH-ONLY: the original calls _Construct for this element (0x0054d5ad) out of line.
namespace std { template<> void _Construct( nDatabase::tDatabaseObjectUpdate* _P, const nDatabase::tDatabaseObjectUpdate& _V ); }

// Specialized below; declared here so that its first use calls it.
template<> std::vector< nDatabase::tDatabaseObjectUpdate >& std::vector< nDatabase::tDatabaseObjectUpdate >::operator=( const std::vector< nDatabase::tDatabaseObjectUpdate >& _X );

// The callback for the request: reads it and sends its updates on to the address the procedure
// holds.
// MATCH-ONLY: the casts reach two folded getters under the names the symbol table has:
// tAsyncProcedure::fn_00719490 is tThreadPool::GetThreadCount there, and the requests' updates
// (their +0x18, 0x0055e877) are tGetCharactersRequest's.
// FUNCTION: STARFLEETOP 0x00598591
void nAsyncCharacterProcedures::tUpdateCharacters::fn_00598591( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_50;
	fn_00719050();

	nStoredProcedureArguments::tUpdateCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0xb ) );
	(std::vector< nDatabase::tDatabaseObjectUpdate >&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() = (const std::vector< nDatabase::tDatabaseObjectUpdate >&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_50 ).fn_0055e877();
	field_1c->fn_00714020( field_4c.Get(), 0x18, &request );
}

// The callback for the answer: sends the response on to the request's reply address.
// FUNCTION: STARFLEETOP 0x00598650
void nAsyncCharacterProcedures::tUpdateCharacters::fn_00598650( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;

	fn_00719050();
	nSwitch::tRequestWithResponse* request = &field_50;
	field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), &response );
}

// The library's vector::operator= for database object updates.
// HYPOTHESIS: the element type, from its 0x38 bytes.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005986fe
template<> std::vector< nDatabase::tDatabaseObjectUpdate >& std::vector< nDatabase::tDatabaseObjectUpdate >::operator=( const std::vector< nDatabase::tDatabaseObjectUpdate >& _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		iterator _S = std::copy( _X.begin(), _X.end(), _First );
		_Destroy( _S, _Last );
		_Last = _First + _X.size();
	}
	else if( _X.size() <= capacity() )
	{
		const_iterator _S = _X.begin() + size();
		std::copy( _X.begin(), _S, _First );
		_Ucopy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void*)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_005986fe_use( std::vector< nDatabase::tDatabaseObjectUpdate >& v, const std::vector< nDatabase::tDatabaseObjectUpdate >& other )
{
	v = other;
}
