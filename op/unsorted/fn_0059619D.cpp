// Unit:      unsorted/fn_0059619D.cpp
// Functions: 0x0059619d to 0x0059619d, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncCharacterProcedures__tGetFleetData.h"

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
// FUNCTION: STARFLEETOP 0x00596191 _$E17
fn_004bd431_Object g_00596191_object;

// FUNCTION: STARFLEETOP 0x0059619d
nAsyncCharacterProcedures::tGetFleetData::tGetFleetData()
{
	fn_00718f10( 0xf, new tMemberCallback<tGetFleetData,const nDataStore::tBuffer*>( this, fn_005962bc ) );
	fn_00718f10( 0x10, new tMemberCallback<tGetFleetData,const nDataStore::tBuffer*>( this, fn_00596392 ) );
	fn_00719050();
}
