// Unit:      unsorted/fn_0059474E.cpp
// Functions: 0x0059474e to 0x0059474e, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterOpenBidShipIDs.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// MATCH-ONLY: the original's smart pointer default constructors are inline (SmartPtr.h only
// declares them).
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

// Unclaimed: this is 0x0059474e, which the symbol table lists as a tMemberCallback constructor.
nAsyncCharacterProcedures::tGetCharacterOpenBidShipIDs::tGetCharacterOpenBidShipIDs()
{
	fn_00718f10( 0x13, new tMemberCallback<tGetCharacterOpenBidShipIDs,const nDataStore::tBuffer*>( this, fn_0059486d ) );
	fn_00718f10( 0x14, new tMemberCallback<tGetCharacterOpenBidShipIDs,const nDataStore::tBuffer*>( this, fn_00594943 ) );
	fn_00719050();
}
