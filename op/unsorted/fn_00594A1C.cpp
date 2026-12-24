// Unit:      unsorted/fn_00594A1C.cpp
// Functions: 0x00594a1c to 0x00594a1c, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterPosition.h"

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

// Unclaimed: this is 0x00594a1c, which the symbol table lists as a tMemberCallback constructor.
nAsyncCharacterProcedures::tGetCharacterPosition::tGetCharacterPosition()
{
	fn_00718f10( 0x10, new tMemberCallback<tGetCharacterPosition,const nDataStore::tBuffer*>( this, fn_00594b3b ) );
	fn_00718f10( 0x11, new tMemberCallback<tGetCharacterPosition,const nDataStore::tBuffer*>( this, fn_00594c11 ) );
	fn_00719050();
}
