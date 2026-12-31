// Unit:      unsorted/fn_0059448C.cpp
// Functions: 0x0059448c to 0x0059448c, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterMedals.h"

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

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00594480 _$E17
fn_004bd431_Object g_00594480_object;

// FUNCTION: STARFLEETOP 0x0059448c
nAsyncCharacterProcedures::tGetCharacterMedals::tGetCharacterMedals()
{
	fn_00718f10( 0x15, new tMemberCallback<tGetCharacterMedals,const nDataStore::tBuffer*>( this, fn_005945ab ) );
	fn_00718f10( 0x16, new tMemberCallback<tGetCharacterMedals,const nDataStore::tBuffer*>( this, fn_00594681 ) );
	fn_00719050();
}
