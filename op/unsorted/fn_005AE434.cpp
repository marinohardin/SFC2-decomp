// Unit:      unsorted/fn_005AE434.cpp
// Functions: 0x005ae434 to 0x005ae434, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/fn_005b776b_owner.h"
#include "unsorted/fn_005c4290_Holder.h"
#include "unsorted/nAsyncMapProcedures__tMoveAIs.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005ae428
void fn_005ae428()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005ae434
nAsyncMapProcedures::tMoveAIs::tMoveAIs( void* ctlr ) :
	field_54( (fn_005b776b_owner*)ctlr )
{
	field_80 = ( (fn_005c4290_Holder*)field_54->fn_005b776b() )->FUN_005c4290();
	fn_00718f10( 16, new tMemberCallback<tMoveAIs,const nDataStore::tBuffer*>( this, fn_005ae5ec ) );
	fn_00718f10( 17, new tMemberCallback<tMoveAIs,const nDataStore::tBuffer*>( this, fn_005ae6ac ) );
	fn_00718f10( 18, new tMemberCallback<tMoveAIs,const nDataStore::tBuffer*>( this, fn_005ae831 ) );
	fn_00718f10( 19, new tMemberCallback<tMoveAIs,const nDataStore::tBuffer*>( this, OnBattleProcessed ) );
	fn_00719050();
}
