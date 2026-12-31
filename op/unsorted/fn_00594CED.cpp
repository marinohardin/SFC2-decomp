// Unit:      unsorted/fn_00594CED.cpp
// Functions: 0x00594ced to 0x00594ced, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterPrestige.h"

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
// FUNCTION: STARFLEETOP 0x00594ce1 _$E17
fn_004bd431_Object g_00594ce1_object;

// FUNCTION: STARFLEETOP 0x00594ced
nAsyncCharacterProcedures::tGetCharacterPrestige::tGetCharacterPrestige()
{
	fn_00718f10( 0x12, new tMemberCallback<tGetCharacterPrestige,const nDataStore::tBuffer*>( this, fn_00594e0c ) );
	fn_00718f10( 0x13, new tMemberCallback<tGetCharacterPrestige,const nDataStore::tBuffer*>( this, fn_00594ee2 ) );
	fn_00719050();
}
