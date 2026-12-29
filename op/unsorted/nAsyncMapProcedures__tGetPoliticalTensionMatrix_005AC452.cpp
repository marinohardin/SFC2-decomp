// Unit:      unsorted/nAsyncMapProcedures__tGetPoliticalTensionMatrix_005AC452.cpp
// Functions: 0x005ac452 to 0x005ac452, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tGetPoliticalTensionMatrix.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005ac452
nAsyncMapProcedures::tGetPoliticalTensionMatrix::tGetPoliticalTensionMatrix( void* relay ) :
	field_44( relay )
{
	fn_00718f10( 19, new tMemberCallback<tGetPoliticalTensionMatrix,const nDataStore::tBuffer*>( this, fn_005ac4e1 ) );
	fn_00719050();
}
