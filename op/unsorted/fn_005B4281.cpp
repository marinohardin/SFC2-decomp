// Unit:      unsorted/fn_005B4281.cpp
// Functions: 0x005b4281 to 0x005b431c, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICharacterParameters.h"

#include "Common/Database/DatabaseID.h"
#include <algorithm>

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005b4275
void fn_005b4275()
{
	atexit( fn_004bd431 );
}

// The library's _Iter_swap (<algorithm>), called by the random_shuffle helper 0x005b4194.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x005b4281
template<> void _Iter_swap( tAICharacterParameters* _X, tAICharacterParameters* _Y, tAICharacterParameters* )
{
	tAICharacterParameters _Tmp = *_X;
	*_X = *_Y, *_Y = _Tmp;
}

// The same swap over tID, called by the random_shuffle helper 0x005b41fa.
// FUNCTION: STARFLEETOP 0x005b42cc
template<> void _Iter_swap( nDatabase::tID* _X, nDatabase::tID* _Y, nDatabase::tID* )
{
	nDatabase::tID _Tmp = *_X;
	*_X = *_Y, *_Y = _Tmp;
}
};

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tTurnBreak.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/tAddressMgr.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// HYPOTHESIS: 0x005d2cad is claimed on a class of its own; the object is the address manager.
// FUNCTION: STARFLEETOP 0x005b431c
nAsyncMapProcedures::tTurnBreak::tTurnBreak( tMapRelayS* relay, void* ctlr ) :
	field_44( relay ),
	field_48( ( (fn_005d2a41_Object*)tAddressMgr::Instance() )->fn_005d2cad() ),
	field_4c( tAddressMgr::Instance()->GetMapRelayAddress() ),
	field_b0( (fn_005bbbcb_Object*)ctlr )
{
	fn_00718f10( 1, new tMemberCallback<tTurnBreak,const nDataStore::tBuffer*>( this, fn_005b4520 ) );
	fn_00718f10( 2, new tMemberCallback<tTurnBreak,const nDataStore::tBuffer*>( this, fn_005b45d6 ) );
	fn_00718f10( 3, new tMemberCallback<tTurnBreak,const nDataStore::tBuffer*>( this, fn_005b4830 ) );
	fn_00718f10( 4, new tMemberCallback<tTurnBreak,const nDataStore::tBuffer*>( this, fn_005b4932 ) );
	fn_00718f10( 5, new tMemberCallback<tTurnBreak,const nDataStore::tBuffer*>( this, fn_005b49a3 ) );
	fn_00719050();
}
