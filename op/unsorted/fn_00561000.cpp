// Unit:      unsorted/fn_00561000.cpp
// Functions: 0x005610f5 to 0x00561106, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "Common/MemberCallback.h"
#include "unsorted/CryptoPP__GF2NP.h"
#include "unsorted/tServCharacter.h"

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_00561106_object.h"
// The class is in the header; empty lines keep the line numbers.
#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005610e9 _$E24
fn_004bd431_Object g_005610e9_object;






// MATCH-ONLY: the body the linker folded with this name asks a character fn_0054340c.
// FUNCTION: STARFLEETOP 0x005610f5
bool CryptoPP::GF2NP::IsUnit( const CryptoPP::PolynomialMod2& a ) const
{
	return !( (const tServCharacter*)&a )->fn_0054340c();
}

// FUNCTION: STARFLEETOP 0x00561106
fn_00561106_object::fn_00561106_object( nAsyncDatabaseProcedure::tAsyncDatabase* pDB ) : nAsyncDatabaseProcedure::tAsyncDatabaseProcedure( pDB )
{
	fn_00718f10( 0x13, new tMemberCallback<fn_00561106_object,const nDataStore::tBuffer*>( this, fn_00561192 ) );
	fn_00719050();
}
